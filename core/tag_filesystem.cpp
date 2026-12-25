#include "tag_filesystem.h"

#include "core/config/project_settings.h"
#include "core/math/math_funcs.h"
#include "core/templates/hash_map.h"
#include "editor/file_system/editor_file_system.h"
#include "editor/file_system/editor_paths.h"

static bool _sqlite_exec(sqlite3 *p_db, const char *p_sql) {
	char *error_message = nullptr;
	const int result = sqlite3_exec(p_db, p_sql, nullptr, nullptr, &error_message);
	if (result == SQLITE_OK) {
		return true;
	}
	ERR_PRINT(error_message ? String::utf8(error_message) : String::utf8(sqlite3_errmsg(p_db)));
	sqlite3_free(error_message);
	return false;
}

static bool _sqlite_prepare(sqlite3 *p_db, const char *p_sql, sqlite3_stmt **r_statement) {
	const int result = sqlite3_prepare_v2(p_db, p_sql, -1, r_statement, nullptr);
	if (result == SQLITE_OK) {
		return true;
	}
	ERR_PRINT(String::utf8(sqlite3_errmsg(p_db)));
	return false;
}

static void _sqlite_bind_text(sqlite3_stmt *p_statement, int p_index, const String &p_text) {
	const CharString utf8 = p_text.utf8();
	sqlite3_bind_text(p_statement, p_index, utf8.get_data(), utf8.length(), SQLITE_TRANSIENT);
}

static String _sqlite_column_text(sqlite3_stmt *p_statement, int p_column) {
	const char *value = reinterpret_cast<const char *>(sqlite3_column_text(p_statement, p_column));
	return value ? String::utf8(value) : String();
}

static Color _default_tag_color(int p_priority) {
	const double hue = Math::fposmod(double(p_priority) * 0.6180339887498948 + 0.018, 1.0);
	return Color::from_hsv(hue, 0.62, 0.90);
}

static bool _get_next_tag_priority(sqlite3 *p_db, int &r_priority) {
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(p_db, "SELECT COALESCE(MAX(priority) + 1, 0) FROM tags;", &statement)) {
		return false;
	}
	const int result = sqlite3_step(statement);
	if (result == SQLITE_ROW) {
		r_priority = sqlite3_column_int(statement, 0);
	} else {
		ERR_PRINT(String::utf8(sqlite3_errmsg(p_db)));
	}
	sqlite3_finalize(statement);
	return result == SQLITE_ROW;
}

static void _collect_uid_files(EditorFileSystemDirectory *p_directory, Vector<TagFileSystemFile> &r_files) {
	if (!p_directory) {
		return;
	}
	for (int i = 0; i < p_directory->get_file_count(); i++) {
		const ResourceUID::ID uid = p_directory->get_file_uid(i);
		if (uid == ResourceUID::INVALID_ID) {
			continue;
		}
		TagFileSystemFile file;
		file.uid = uid;
		file.path = p_directory->get_file_path(i);
		file.extension = file.path.get_extension().to_lower();
		r_files.push_back(file);
	}
	for (int i = 0; i < p_directory->get_subdir_count(); i++) {
		_collect_uid_files(p_directory->get_subdir(i), r_files);
	}
}

TagFileSystem::TagFileSystem() {
	if (!EditorPaths::get_singleton() || !ProjectSettings::get_singleton()) {
		ERR_PRINT("TagFileSystem: editor paths are not initialized.");
		return;
	}
	String path = EditorPaths::get_singleton()->get_project_settings_dir().path_join("tag_filesystem.db");
	path = ProjectSettings::get_singleton()->globalize_path(path);
	const CharString path_utf8 = path.utf8();
	const int open_result = sqlite3_open_v2(path_utf8.get_data(), &db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, nullptr);
	if (open_result != SQLITE_OK) {
		ERR_PRINT(db ? String::utf8(sqlite3_errmsg(db)) : "TagFileSystem: could not open database.");
		if (db) {
			sqlite3_close(db);
			db = nullptr;
		}
		return;
	}
	sqlite3_busy_timeout(db, 5000);
	if (!init()) {
		sqlite3_close(db);
		db = nullptr;
	}
}

TagFileSystem::~TagFileSystem() {
	sqlite3_close(db);
}

bool TagFileSystem::is_valid() const {
	return db != nullptr;
}

bool TagFileSystem::init() {
	if (!_sqlite_exec(db, "PRAGMA foreign_keys = ON;")) {
		return false;
	}
	const char sql[] = {
		#embed "sql/init.sql" suffix(, )
		0
	};
	if (!_sqlite_exec(db, sql)) {
		return false;
	}

	return true;
}

bool TagFileSystem::collect_project_files(Vector<TagFileSystemFile> &r_files) const {
	if (!db) {
		return false;
	}
	EditorFileSystem *filesystem = EditorFileSystem::get_singleton();
	if (!filesystem || filesystem->is_scanning() || !filesystem->get_filesystem()) {
		return false;
	}

	r_files.clear();
	_collect_uid_files(filesystem->get_filesystem(), r_files);
	return true;
}

bool TagFileSystem::get_untracked_files(const Vector<TagFileSystemFile> &p_files, Vector<TagFileSystemFile> &r_untracked_files) const {
	r_untracked_files.clear();
	if (!db) {
		return false;
	}

	HashMap<ResourceUID::ID, bool> tracked_uids;
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, "SELECT uid FROM files;", &statement)) {
		return false;
	}
	int result = SQLITE_OK;
	while ((result = sqlite3_step(statement)) == SQLITE_ROW) {
		tracked_uids.insert(sqlite3_column_int64(statement, 0), true);
	}
	sqlite3_finalize(statement);
	if (result != SQLITE_DONE) {
		ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
		return false;
	}

	for (const TagFileSystemFile &file : p_files) {
		if (!tracked_uids.has(file.uid)) {
			r_untracked_files.push_back(file);
		}
	}
	return true;
}

bool TagFileSystem::scan_create(const Vector<TagFileSystemFile> &p_files, bool p_include_new_files) {
	if (!db) {
		return false;
	}
	if (p_include_new_files) {
		return synchronize_files(p_files);
	}

	Vector<TagFileSystemFile> untracked_files;
	if (!get_untracked_files(p_files, untracked_files)) {
		return false;
	}
	HashMap<ResourceUID::ID, bool> untracked_uids;
	for (const TagFileSystemFile &file : untracked_files) {
		untracked_uids.insert(file.uid, true);
	}

	Vector<TagFileSystemFile> files_to_sync;
	for (const TagFileSystemFile &file : p_files) {
		if (!untracked_uids.has(file.uid)) {
			files_to_sync.push_back(file);
		}
	}
	return synchronize_files(files_to_sync);
}

bool TagFileSystem::clear_cache() {
	if (!db || !_sqlite_exec(db, "BEGIN IMMEDIATE;")) {
		return false;
	}
	const bool success = _sqlite_exec(db, "DELETE FROM file_tags; DELETE FROM files; DELETE FROM tags; DELETE FROM tfs_scan_seen;");
	if (success) {
		if (_sqlite_exec(db, "COMMIT;")) {
			return true;
		}
	}
	_sqlite_exec(db, "ROLLBACK;");
	return false;
}

static bool _auto_tag_untagged_files(sqlite3 *p_db) {
	Vector<TagFileSystemFile> untagged_files;
	sqlite3_stmt *untagged_statement = nullptr;
	if (!_sqlite_prepare(p_db, "SELECT f.uid, f.path FROM files f WHERE NOT EXISTS (SELECT 1 FROM file_tags ft WHERE ft.file_uid = f.uid);", &untagged_statement)) {
		return false;
	}
	int result = SQLITE_OK;
	while ((result = sqlite3_step(untagged_statement)) == SQLITE_ROW) {
		TagFileSystemFile file;
		file.uid = sqlite3_column_int64(untagged_statement, 0);
		file.path = _sqlite_column_text(untagged_statement, 1);
		untagged_files.push_back(file);
	}
	sqlite3_finalize(untagged_statement);
	if (result != SQLITE_DONE) {
		ERR_PRINT(String::utf8(sqlite3_errmsg(p_db)));
		return false;
	}
	if (untagged_files.is_empty()) {
		return true;
	}
	int next_tag_priority = 0;
	if (!_get_next_tag_priority(p_db, next_tag_priority)) {
		return false;
	}

	HashMap<String, int64_t> tag_ids;
	sqlite3_stmt *tag_list_statement = nullptr;
	if (!_sqlite_prepare(p_db, "SELECT id, name FROM tags;", &tag_list_statement)) {
		return false;
	}
	while ((result = sqlite3_step(tag_list_statement)) == SQLITE_ROW) {
		tag_ids.insert(_sqlite_column_text(tag_list_statement, 1), sqlite3_column_int64(tag_list_statement, 0));
	}
	sqlite3_finalize(tag_list_statement);
	if (result != SQLITE_DONE) {
		ERR_PRINT(String::utf8(sqlite3_errmsg(p_db)));
		return false;
	}

	sqlite3_stmt *tag_insert_statement = nullptr;
	sqlite3_stmt *file_tag_statement = nullptr;
	bool success = _sqlite_prepare(p_db, "INSERT INTO tags(name, priority, color) VALUES (?1, ?2, ?3);", &tag_insert_statement);
	if (success) {
		success = _sqlite_prepare(p_db, "INSERT OR IGNORE INTO file_tags(file_uid, tag_id) VALUES (?1, ?2);", &file_tag_statement);
	}
	for (const TagFileSystemFile &file : untagged_files) {
		if (!success) {
			break;
		}

		Vector<String> directory_tags;
		String directory_path = file.path.get_base_dir();
		while (directory_path.begins_with("res://") && directory_path != "res://") {
			const String tag_name = directory_path.get_file().strip_edges();
			if (!tag_name.is_empty()) {
				directory_tags.push_back(tag_name);
			}
			const String parent_path = directory_path.get_base_dir();
			if (parent_path == directory_path) {
				break;
			}
			directory_path = parent_path;
		}

		for (int i = directory_tags.size() - 1; success && i >= 0; i--) {
			const String &tag_name = directory_tags[i];
			int64_t tag_id = 0;
			if (tag_ids.has(tag_name)) {
				tag_id = tag_ids[tag_name];
			} else {
				_sqlite_bind_text(tag_insert_statement, 1, tag_name);
				sqlite3_bind_int(tag_insert_statement, 2, next_tag_priority);
				_sqlite_bind_text(tag_insert_statement, 3, _default_tag_color(next_tag_priority).to_html(false));
				if (sqlite3_step(tag_insert_statement) != SQLITE_DONE) {
					ERR_PRINT(String::utf8(sqlite3_errmsg(p_db)));
					success = false;
					break;
				}
				tag_id = sqlite3_last_insert_rowid(p_db);
				tag_ids.insert(tag_name, tag_id);
				next_tag_priority++;
				sqlite3_reset(tag_insert_statement);
				sqlite3_clear_bindings(tag_insert_statement);
			}

			sqlite3_bind_int64(file_tag_statement, 1, file.uid);
			sqlite3_bind_int64(file_tag_statement, 2, tag_id);
			if (sqlite3_step(file_tag_statement) != SQLITE_DONE) {
				ERR_PRINT(String::utf8(sqlite3_errmsg(p_db)));
				success = false;
				break;
			}
			sqlite3_reset(file_tag_statement);
			sqlite3_clear_bindings(file_tag_statement);
		}
	}
	if (tag_insert_statement) {
		sqlite3_finalize(tag_insert_statement);
	}
	if (file_tag_statement) {
		sqlite3_finalize(file_tag_statement);
	}
	return success;
}

bool TagFileSystem::synchronize_files(const Vector<TagFileSystemFile> &p_files) {
	if (!db || !_sqlite_exec(db, "BEGIN IMMEDIATE;")) {
		return false;
	}
	bool success = _sqlite_exec(db, "DELETE FROM tfs_scan_seen;");
	sqlite3_stmt *seen_statement = nullptr;
	sqlite3_stmt *file_statement = nullptr;
	if (success) {
		success = _sqlite_prepare(db, "INSERT OR IGNORE INTO tfs_scan_seen(uid) VALUES (?1);", &seen_statement);
	}
	if (success) {
		success = _sqlite_prepare(db, "INSERT INTO files(uid, path, extension) VALUES (?1, ?2, ?3) ON CONFLICT(uid) DO UPDATE SET path = excluded.path, extension = excluded.extension WHERE files.path <> excluded.path OR files.extension <> excluded.extension;", &file_statement);
	}
	for (int i = 0; success && i < p_files.size(); i++) {
		const TagFileSystemFile &file = p_files[i];
		sqlite3_bind_int64(seen_statement, 1, file.uid);
		if (sqlite3_step(seen_statement) != SQLITE_DONE) {
			success = false;
		}
		sqlite3_reset(seen_statement);
		sqlite3_clear_bindings(seen_statement);
		if (!success) {
			break;
		}

		sqlite3_bind_int64(file_statement, 1, file.uid);
		_sqlite_bind_text(file_statement, 2, file.path);
		_sqlite_bind_text(file_statement, 3, file.extension);
		if (sqlite3_step(file_statement) != SQLITE_DONE) {
			success = false;
		}
		sqlite3_reset(file_statement);
		sqlite3_clear_bindings(file_statement);
	}
	if (success) {
		success = _sqlite_exec(db, "DELETE FROM files WHERE uid NOT IN (SELECT uid FROM tfs_scan_seen);");
	}
	if (seen_statement) {
		sqlite3_finalize(seen_statement);
	}
	if (file_statement) {
		sqlite3_finalize(file_statement);
	}
	if (success) {
		success = _auto_tag_untagged_files(db);
	}
	if (success) {
		success = _sqlite_exec(db, "COMMIT;");
		if (!success) {
			_sqlite_exec(db, "ROLLBACK;");
		}
	} else {
		_sqlite_exec(db, "ROLLBACK;");
		ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
	}
	return success;
}

Vector<TagFileSystemTag> TagFileSystem::get_tags(const String &p_search) const {
	Vector<TagFileSystemTag> tags;
	if (!db) {
		return tags;
	}
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, "SELECT id, name, priority, color FROM tags WHERE (?1 = '' OR instr(lower(name), lower(?1)) > 0) ORDER BY priority, name COLLATE NOCASE;", &statement)) {
		return tags;
	}
	_sqlite_bind_text(statement, 1, p_search.strip_edges());
	while (sqlite3_step(statement) == SQLITE_ROW) {
		TagFileSystemTag tag;
		tag.id = sqlite3_column_int64(statement, 0);
		tag.name = _sqlite_column_text(statement, 1);
		tag.priority = sqlite3_column_int(statement, 2);
		tag.color = Color::from_string(_sqlite_column_text(statement, 3), Color(0.42, 0.65, 0.95));
		tags.push_back(tag);
	}
	sqlite3_finalize(statement);
	return tags;
}

Vector<String> TagFileSystem::get_extensions(const String &p_search) const {
	Vector<String> extensions;
	if (!db) {
		return extensions;
	}
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, "SELECT DISTINCT extension FROM files WHERE extension <> '' AND (?1 = '' OR instr(lower(extension), lower(?1)) > 0) ORDER BY extension COLLATE NOCASE;", &statement)) {
		return extensions;
	}
	_sqlite_bind_text(statement, 1, p_search.strip_edges());
	while (sqlite3_step(statement) == SQLITE_ROW) {
		extensions.push_back(_sqlite_column_text(statement, 0));
	}
	sqlite3_finalize(statement);
	return extensions;
}

Vector<TagFileSystemFile> TagFileSystem::get_files(const String &p_search, const Vector<int64_t> &p_tag_ids, const Vector<String> &p_extensions) const {
	Vector<TagFileSystemFile> files;
	if (!db) {
		return files;
	}
	String sql = "SELECT f.uid, f.path, f.extension FROM files f WHERE 1 = 1";
	if (!p_search.strip_edges().is_empty()) {
		sql += " AND instr(lower(f.path), lower(?)) > 0";
	}
	if (!p_tag_ids.is_empty()) {
		sql += " AND (SELECT COUNT(DISTINCT ft.tag_id) FROM file_tags ft WHERE ft.file_uid = f.uid AND ft.tag_id IN (";
		for (int i = 0; i < p_tag_ids.size(); i++) {
			if (i > 0) {
				sql += ",";
			}
			sql += "?";
		}
		sql += ")) = ";
		sql += itos(p_tag_ids.size());
	}
	if (!p_extensions.is_empty()) {
		sql += " AND lower(f.extension) IN (";
		for (int i = 0; i < p_extensions.size(); i++) {
			if (i > 0) {
				sql += ",";
			}
			sql += "?";
		}
		sql += ")";
	}
	sql += " ORDER BY f.path COLLATE NOCASE;";
	const CharString sql_utf8 = sql.utf8();
	sqlite3_stmt *statement = nullptr;
	if (sqlite3_prepare_v2(db, sql_utf8.get_data(), -1, &statement, nullptr) != SQLITE_OK) {
		ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
		return files;
	}
	int binding = 1;
	if (!p_search.strip_edges().is_empty()) {
		_sqlite_bind_text(statement, binding++, p_search.strip_edges());
	}
	for (int64_t tag_id : p_tag_ids) {
		sqlite3_bind_int64(statement, binding++, tag_id);
	}
	for (const String &extension : p_extensions) {
		_sqlite_bind_text(statement, binding++, extension.to_lower());
	}
	while (sqlite3_step(statement) == SQLITE_ROW) {
		TagFileSystemFile file;
		file.uid = sqlite3_column_int64(statement, 0);
		file.path = _sqlite_column_text(statement, 1);
		file.extension = _sqlite_column_text(statement, 2);
		files.push_back(file);
	}
	sqlite3_finalize(statement);
	return files;
}

Vector<int64_t> TagFileSystem::get_file_tag_ids(ResourceUID::ID p_uid) const {
	Vector<int64_t> tag_ids;
	if (!db) {
		return tag_ids;
	}
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, "SELECT ft.tag_id FROM file_tags ft INNER JOIN tags t ON t.id = ft.tag_id WHERE ft.file_uid = ?1 ORDER BY t.priority, t.name COLLATE NOCASE;", &statement)) {
		return tag_ids;
	}
	sqlite3_bind_int64(statement, 1, p_uid);
	while (sqlite3_step(statement) == SQLITE_ROW) {
		tag_ids.push_back(sqlite3_column_int64(statement, 0));
	}
	sqlite3_finalize(statement);
	return tag_ids;
}

bool TagFileSystem::add_tag(const String &p_tag) {
	if (!db) {
		return false;
	}
	const String name = p_tag.strip_edges();
	if (name.is_empty()) {
		return false;
	}
	int priority = 0;
	if (!_get_next_tag_priority(db, priority)) {
		return false;
	}
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, "INSERT INTO tags(name, priority, color) VALUES (?1, ?2, ?3);", &statement)) {
		return false;
	}
	_sqlite_bind_text(statement, 1, name);
	sqlite3_bind_int(statement, 2, priority);
	_sqlite_bind_text(statement, 3, _default_tag_color(priority).to_html(false));
	const bool success = sqlite3_step(statement) == SQLITE_DONE;
	if (!success) {
		ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
	}
	sqlite3_finalize(statement);
	return success;
}

bool TagFileSystem::update_tag(int64_t p_tag_id, const Color &p_color, int p_priority) {
	if (!db) {
		return false;
	}
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, "UPDATE tags SET color = ?1, priority = ?2 WHERE id = ?3;", &statement)) {
		return false;
	}
	_sqlite_bind_text(statement, 1, p_color.to_html(false));
	sqlite3_bind_int(statement, 2, p_priority);
	sqlite3_bind_int64(statement, 3, p_tag_id);
	const bool success = sqlite3_step(statement) == SQLITE_DONE;
	if (!success) {
		ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
	}
	sqlite3_finalize(statement);
	return success;
}

bool TagFileSystem::remove_tag(int64_t p_tag_id) {
	if (!db) {
		return false;
	}
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, "DELETE FROM tags WHERE id = ?1;", &statement)) {
		return false;
	}
	sqlite3_bind_int64(statement, 1, p_tag_id);
	const bool success = sqlite3_step(statement) == SQLITE_DONE;
	if (!success) {
		ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
	}
	sqlite3_finalize(statement);
	return success;
}

bool TagFileSystem::set_file_tag(ResourceUID::ID p_uid, int64_t p_tag_id, bool p_enabled) {
	if (!db) {
		return false;
	}
	sqlite3_stmt *statement = nullptr;
	const char *sql = p_enabled ? "INSERT OR IGNORE INTO file_tags(file_uid, tag_id) VALUES (?1, ?2);" : "DELETE FROM file_tags WHERE file_uid = ?1 AND tag_id = ?2;";
	if (!_sqlite_prepare(db, sql, &statement)) {
		return false;
	}
	sqlite3_bind_int64(statement, 1, p_uid);
	sqlite3_bind_int64(statement, 2, p_tag_id);
	const bool success = sqlite3_step(statement) == SQLITE_DONE;
	if (!success) {
		ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
	}
	sqlite3_finalize(statement);
	return success;
}

bool TagFileSystem::update_file_tags(const Vector<ResourceUID::ID> &p_uids, const Vector<int64_t> &p_add_tag_ids, const Vector<int64_t> &p_remove_tag_ids) {
	if (!db) {
		return false;
	}
	if (p_uids.is_empty() || (p_add_tag_ids.is_empty() && p_remove_tag_ids.is_empty())) {
		return true;
	}
	if (!_sqlite_exec(db, "BEGIN IMMEDIATE;")) {
		return false;
	}

	sqlite3_stmt *add_statement = nullptr;
	sqlite3_stmt *remove_statement = nullptr;
	bool success = p_add_tag_ids.is_empty() || _sqlite_prepare(db, "INSERT OR IGNORE INTO file_tags(file_uid, tag_id) VALUES (?1, ?2);", &add_statement);
	if (success && !p_remove_tag_ids.is_empty()) {
		success = _sqlite_prepare(db, "DELETE FROM file_tags WHERE file_uid = ?1 AND tag_id = ?2;", &remove_statement);
	}
	for (ResourceUID::ID uid : p_uids) {
		if (!success) {
			break;
		}
		for (int64_t tag_id : p_add_tag_ids) {
			sqlite3_bind_int64(add_statement, 1, uid);
			sqlite3_bind_int64(add_statement, 2, tag_id);
			if (sqlite3_step(add_statement) != SQLITE_DONE) {
				ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
				success = false;
			}
			sqlite3_reset(add_statement);
			sqlite3_clear_bindings(add_statement);
			if (!success) {
				break;
			}
		}
		for (int64_t tag_id : p_remove_tag_ids) {
			if (!success) {
				break;
			}
			sqlite3_bind_int64(remove_statement, 1, uid);
			sqlite3_bind_int64(remove_statement, 2, tag_id);
			if (sqlite3_step(remove_statement) != SQLITE_DONE) {
				ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
				success = false;
			}
			sqlite3_reset(remove_statement);
			sqlite3_clear_bindings(remove_statement);
		}
	}
	if (add_statement) {
		sqlite3_finalize(add_statement);
	}
	if (remove_statement) {
		sqlite3_finalize(remove_statement);
	}

	if (success) {
		success = _sqlite_exec(db, "COMMIT;");
		if (!success) {
			_sqlite_exec(db, "ROLLBACK;");
		}
	} else {
		_sqlite_exec(db, "ROLLBACK;");
	}
	return success;
}
