module;
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <sqlite3.h>
#include <godot_cpp/core/error_macros.hpp>
module tfs;
import :database;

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

static bool _sqlite_finish_query(sqlite3_stmt *p_statement, int p_result) {
	if (p_result != SQLITE_DONE) {
		ERR_PRINT(String::utf8(sqlite3_errmsg(sqlite3_db_handle(p_statement))));
	}
	sqlite3_finalize(p_statement);
	return p_result == SQLITE_DONE;
}

static Color _default_tag_color(int p_priority) {
	double hue = std::fmod(double(p_priority) * 0.6180339887498948 + 0.018, 1.0);
	if (hue < 0.0) {
		hue += 1.0;
	}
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

static void _collect_uid_files(EditorFileSystemDirectory *p_directory, const godot::HashSet<int64_t> &p_tracked, TagFileScan &r_scan) {
	for (int i = 0; i < p_directory->get_file_count(); i++) {
		const String path = p_directory->get_file_path(i);
		const int64_t uid = ResourceLoader::get_singleton()->get_resource_uid(path);
		if (uid == ResourceUID::INVALID_ID) {
			continue;
		}
		TagFileSystemFile file;
		file.uid = uid;
		file.path = path;
		file.extension = path.get_extension().to_lower();
		if (p_tracked.has(uid)) {
			r_scan.existing_files.push_back(file);
		} else {
			r_scan.new_files.push_back(file);
		}
	}
	for (int i = 0; i < p_directory->get_subdir_count(); i++) {
		_collect_uid_files(p_directory->get_subdir(i), p_tracked, r_scan);
	}
}

TagFileSystem::TagFileSystem() {
	EditorInterface *editor = EditorInterface::get_singleton();
	ProjectSettings *project_settings = ProjectSettings::get_singleton();
	if (!editor || !editor->get_editor_paths() || !project_settings) {
		ERR_PRINT("TagFileSystem: editor paths are not initialized.");
		return;
	}
	String path = editor->get_editor_paths()->get_project_settings_dir().path_join("tag_file_filter.db");
	path = project_settings->globalize_path(path);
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
	if (db) {
		sqlite3_close(db);
	}
}

bool TagFileSystem::is_valid() const {
	return db != nullptr;
}

bool TagFileSystem::init() {
	if (!_sqlite_exec(db, "PRAGMA foreign_keys = ON;")) {
		return false;
	}
	const char sql[] = R"tfs_sql(
CREATE TABLE IF NOT EXISTS files (uid INTEGER PRIMARY KEY, path TEXT NOT NULL DEFAULT '', extension TEXT NOT NULL DEFAULT '');
CREATE INDEX IF NOT EXISTS idx_file_extension ON files(extension);
CREATE TABLE IF NOT EXISTS tags (id INTEGER PRIMARY KEY, name TEXT NOT NULL UNIQUE, priority INTEGER NOT NULL UNIQUE, color TEXT NOT NULL DEFAULT '#6ba5f5');
CREATE TABLE IF NOT EXISTS file_tags (file_uid INTEGER NOT NULL, tag_id INTEGER NOT NULL, PRIMARY KEY (file_uid, tag_id), FOREIGN KEY (tag_id) REFERENCES tags(id) ON DELETE CASCADE, FOREIGN KEY (file_uid) REFERENCES files(uid) ON DELETE CASCADE) WITHOUT ROWID;
CREATE INDEX IF NOT EXISTS idx_tag_files ON file_tags(tag_id, file_uid);
CREATE TEMP TABLE IF NOT EXISTS tfs_scan_seen (uid INTEGER PRIMARY KEY);
)tfs_sql";
	return _sqlite_exec(db, sql);
}
bool TagFileSystem::collect_project_files(TagFileScan &r_scan) const {
	if (!db) {
		return false;
	}
	EditorInterface *editor = EditorInterface::get_singleton();
	EditorFileSystem *filesystem = editor ? editor->get_resource_filesystem() : nullptr;
	if (!filesystem || filesystem->is_scanning() || !filesystem->get_filesystem()) {
		return false;
	}

	godot::HashSet<int64_t> tracked_uids;
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, "SELECT uid FROM files;", &statement)) {
		return false;
	}
	int result = SQLITE_OK;
	while ((result = sqlite3_step(statement)) == SQLITE_ROW) {
		tracked_uids.insert(sqlite3_column_int64(statement, 0));
	}
	if (!_sqlite_finish_query(statement, result)) {
		return false;
	}

	r_scan = {};
	_collect_uid_files(filesystem->get_filesystem(), tracked_uids, r_scan);
	return true;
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

static bool _auto_tag_new_files(sqlite3 *p_db, const godot::Vector<TagFileSystemFile> &p_files) {
	if (p_files.is_empty()) {
		return true;
	}
	int next_tag_priority = 0;
	if (!_get_next_tag_priority(p_db, next_tag_priority)) {
		return false;
	}

	godot::HashMap<String, int64_t> tag_ids;
	sqlite3_stmt *tag_list_statement = nullptr;
	if (!_sqlite_prepare(p_db, "SELECT id, name FROM tags;", &tag_list_statement)) {
		return false;
	}
	int result = SQLITE_OK;
	while ((result = sqlite3_step(tag_list_statement)) == SQLITE_ROW) {
		tag_ids.insert(_sqlite_column_text(tag_list_statement, 1), sqlite3_column_int64(tag_list_statement, 0));
	}
	if (!_sqlite_finish_query(tag_list_statement, result)) {
		return false;
	}

	sqlite3_stmt *tag_insert_statement = nullptr;
	sqlite3_stmt *file_tag_statement = nullptr;
	bool success = _sqlite_prepare(p_db, "INSERT INTO tags(name, priority, color) VALUES (?1, ?2, ?3);", &tag_insert_statement);
	if (success) {
		success = _sqlite_prepare(p_db, "INSERT OR IGNORE INTO file_tags(file_uid, tag_id) VALUES (?1, ?2);", &file_tag_statement);
	}
	for (const TagFileSystemFile &file : p_files) {
		if (!success) {
			break;
		}

		godot::Vector<String> directory_tags;
		String directory_path = file.path.get_base_dir();
		while (directory_path.begins_with("res://") && directory_path != "res://") {
			const String tag_name = directory_path.get_file().strip_edges();
			if (!tag_name.is_empty()) {
				directory_tags.push_back(tag_name);
			}
			directory_path = directory_path.get_base_dir();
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

bool TagFileSystem::synchronize_files(const TagFileScan &p_scan, bool p_include_new_files) {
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
	const auto sync_files = [&](const godot::Vector<TagFileSystemFile> &p_files) {
		for (const TagFileSystemFile &file : p_files) {
			sqlite3_bind_int64(seen_statement, 1, file.uid);
			if (sqlite3_step(seen_statement) != SQLITE_DONE) {
				ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
				return false;
			}
			sqlite3_reset(seen_statement);

			sqlite3_bind_int64(file_statement, 1, file.uid);
			_sqlite_bind_text(file_statement, 2, file.path);
			_sqlite_bind_text(file_statement, 3, file.extension);
			if (sqlite3_step(file_statement) != SQLITE_DONE) {
				ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
				return false;
			}
			sqlite3_reset(file_statement);
		}
		return true;
	};
	if (success) {
		success = sync_files(p_scan.existing_files);
	}
	if (success && p_include_new_files) {
		success = sync_files(p_scan.new_files);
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
	if (success && p_include_new_files) {
		success = _auto_tag_new_files(db, p_scan.new_files);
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

bool TagFileSystem::get_tags(godot::Vector<TagFileSystemTag> &r_tags) const {
	sqlite3_stmt *statement = nullptr;
	if (!db || !_sqlite_prepare(db, "SELECT id, name, priority, color FROM tags ORDER BY priority DESC;", &statement)) {
		return false;
	}
	godot::Vector<TagFileSystemTag> tags;
	int result;
	while ((result = sqlite3_step(statement)) == SQLITE_ROW) {
		TagFileSystemTag tag;
		tag.id = sqlite3_column_int64(statement, 0);
		tag.name = _sqlite_column_text(statement, 1);
		tag.priority = sqlite3_column_int(statement, 2);
		tag.color = Color::from_string(_sqlite_column_text(statement, 3), Color(0.42, 0.65, 0.95));
		tags.push_back(tag);
	}
	if (!_sqlite_finish_query(statement, result)) {
		return false;
	}
	r_tags = tags;
	return true;
}

bool TagFileSystem::get_extensions(godot::Vector<String> &r_extensions) const {
	sqlite3_stmt *statement = nullptr;
	if (!db || !_sqlite_prepare(db, "SELECT DISTINCT extension FROM files WHERE extension <> '' ORDER BY extension COLLATE NOCASE;", &statement)) {
		return false;
	}
	godot::Vector<String> extensions;
	int result;
	while ((result = sqlite3_step(statement)) == SQLITE_ROW) {
		extensions.push_back(_sqlite_column_text(statement, 0));
	}
	if (!_sqlite_finish_query(statement, result)) {
		return false;
	}
	r_extensions = extensions;
	return true;
}

static String _sql_placeholders(int p_count) {
	return String("?,").repeat(p_count - 1) + "?";
}

bool TagFileSystem::get_files(const String &p_search, const godot::Vector<int64_t> &p_tag_ids, const godot::Vector<String> &p_extensions, godot::Vector<TagFileSystemFile> &r_files) const {
	if (!db) {
		return false;
	}
	const String query = p_search.strip_edges();
	String sql = "SELECT f.uid, f.path FROM files f WHERE 1 = 1";
	if (!query.is_empty()) {
		sql += " AND instr(lower(f.path), lower(?)) > 0";
	}
	if (!p_tag_ids.is_empty()) {
		sql += " AND (SELECT COUNT(*) FROM file_tags ft WHERE ft.file_uid = f.uid AND ft.tag_id IN (";
		sql += _sql_placeholders(p_tag_ids.size());
		sql += ")) = ";
		sql += String::num_int64(p_tag_ids.size());
	}
	if (!p_extensions.is_empty()) {
		sql += " AND f.extension IN (" + _sql_placeholders(p_extensions.size()) + ")";
	}
	sql += " ORDER BY f.path COLLATE NOCASE;";
	const CharString sql_utf8 = sql.utf8();
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, sql_utf8.get_data(), &statement)) {
		return false;
	}
	int binding = 1;
	if (!query.is_empty()) {
		_sqlite_bind_text(statement, binding++, query);
	}
	for (int64_t tag_id : p_tag_ids) {
		sqlite3_bind_int64(statement, binding++, tag_id);
	}
	for (const String &extension : p_extensions) {
		_sqlite_bind_text(statement, binding++, extension.to_lower());
	}
	godot::Vector<TagFileSystemFile> files;
	int result;
	while ((result = sqlite3_step(statement)) == SQLITE_ROW) {
		TagFileSystemFile file;
		file.uid = sqlite3_column_int64(statement, 0);
		file.path = _sqlite_column_text(statement, 1);
		files.push_back(file);
	}
	if (!_sqlite_finish_query(statement, result)) {
		return false;
	}
	r_files = files;
	return true;
}

bool TagFileSystem::get_file_tag_ids(const godot::Vector<int64_t> &p_uids, godot::HashSet<int64_t> &r_tag_ids) const {
	r_tag_ids.clear();
	if (!db) {
		return false;
	}
	const int batch_size = sqlite3_limit(db, SQLITE_LIMIT_VARIABLE_NUMBER, -1);
	for (int offset = 0; offset < p_uids.size(); offset += batch_size) {
		const int count = std::min(batch_size, int(p_uids.size() - offset));
		const String sql = "SELECT DISTINCT tag_id FROM file_tags WHERE file_uid IN (" + _sql_placeholders(count) + ");";
		sqlite3_stmt *statement = nullptr;
		if (!_sqlite_prepare(db, sql.utf8().get_data(), &statement)) {
			return false;
		}
		for (int i = 0; i < count; i++) {
			sqlite3_bind_int64(statement, i + 1, p_uids[offset + i]);
		}
		int result = SQLITE_OK;
		while ((result = sqlite3_step(statement)) == SQLITE_ROW) {
			r_tag_ids.insert(sqlite3_column_int64(statement, 0));
		}
		if (!_sqlite_finish_query(statement, result)) {
			return false;
		}
	}
	return true;
}

int64_t TagFileSystem::add_tag(const String &p_tag) {
	if (!db) {
		return 0;
	}
	const String name = p_tag.strip_edges();
	if (name.is_empty()) {
		return 0;
	}
	int priority = 0;
	if (!_get_next_tag_priority(db, priority)) {
		return 0;
	}
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, "INSERT INTO tags(name, priority, color) VALUES (?1, ?2, ?3);", &statement)) {
		return 0;
	}
	_sqlite_bind_text(statement, 1, name);
	sqlite3_bind_int(statement, 2, priority);
	_sqlite_bind_text(statement, 3, _default_tag_color(priority).to_html(false));
	const bool success = sqlite3_step(statement) == SQLITE_DONE;
	if (!success) {
		ERR_PRINT(String::utf8(sqlite3_errmsg(db)));
	}
	sqlite3_finalize(statement);
	return success ? sqlite3_last_insert_rowid(db) : 0;
}

bool TagFileSystem::update_tag(int64_t p_tag_id, const String &p_name, const Color &p_color, int p_priority) {
	const String name = p_name.strip_edges();
	if (!db || name.is_empty()) {
		return false;
	}
	sqlite3_stmt *statement = nullptr;
	if (!_sqlite_prepare(db, "UPDATE tags SET name = ?1, color = ?2, priority = ?3 WHERE id = ?4;", &statement)) {
		return false;
	}
	_sqlite_bind_text(statement, 1, name);
	_sqlite_bind_text(statement, 2, p_color.to_html(false));
	sqlite3_bind_int(statement, 3, p_priority);
	sqlite3_bind_int64(statement, 4, p_tag_id);
	return _sqlite_finish_query(statement, sqlite3_step(statement)) && sqlite3_changes(db) == 1;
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

bool TagFileSystem::update_file_tags(const godot::Vector<int64_t> &p_uids, const godot::Vector<int64_t> &p_add_tag_ids, const godot::Vector<int64_t> &p_remove_tag_ids) {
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
	for (int64_t uid : p_uids) {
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
