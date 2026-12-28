module;
#include <cstdint>
export module tfs:database;

import sqlite;
import godot;

using namespace godot;

struct TagFileSystemTag {
	std::int64_t id = 0;
	String name;
	Color color = Color(0.42, 0.65, 0.95);
	int priority = 0;
};

struct TagFileSystemFile {
	std::int64_t uid = -1;
	String path;
	String extension;
};

struct TagFileScan {
	Vector<TagFileSystemFile> existing_files;
	Vector<TagFileSystemFile> new_files;
};

class TagFileSystem {
	sqlite3 *db = nullptr;

	bool init();

public:
	TagFileSystem();
	~TagFileSystem();

	bool is_valid() const;
	bool collect_project_files(TagFileScan &r_scan) const;
	bool synchronize_files(const TagFileScan &p_scan, bool p_include_new_files);
	bool clear_cache();

	bool get_tags(Vector<TagFileSystemTag> &r_tags) const;
	bool get_extensions(Vector<String> &r_extensions) const;
	bool get_files(const String &p_search, const Vector<std::int64_t> &p_tag_ids, const Vector<String> &p_extensions, Vector<TagFileSystemFile> &r_files) const;
	bool get_file_tag_ids(const Vector<std::int64_t> &p_uids, HashSet<std::int64_t> &r_tag_ids) const;

	std::int64_t add_tag(const String &p_tag);
	bool update_tag(std::int64_t p_tag_id, const String &p_name, const Color &p_color, int p_priority);
	bool remove_tag(std::int64_t p_tag_id);
	bool update_file_tags(const Vector<std::int64_t> &p_uids, const Vector<std::int64_t> &p_add_tag_ids, const Vector<std::int64_t> &p_remove_tag_ids);
};
