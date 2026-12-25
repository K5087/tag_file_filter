#pragma once

#include "core/io/resource_uid.h"
#include "core/math/color.h"
#include "core/templates/vector.h"
#include "modules/tfs/vendor/sqlite/sqlite3.h"

struct TagFileSystemTag {
	int64_t id = 0;
	String name;
	Color color = Color(0.42, 0.65, 0.95);
	int priority = 0;
};

struct TagFileSystemFile {
	ResourceUID::ID uid = ResourceUID::INVALID_ID;
	String path;
	String extension;
};

class TagFileSystem {
	sqlite3 *db = nullptr;

	bool init();
	bool synchronize_files(const Vector<TagFileSystemFile> &p_files);

public:
	TagFileSystem();
	~TagFileSystem();

	bool is_valid() const;
	bool collect_project_files(Vector<TagFileSystemFile> &r_files) const;
	bool get_untracked_files(const Vector<TagFileSystemFile> &p_files, Vector<TagFileSystemFile> &r_untracked_files) const;
	bool scan_create(const Vector<TagFileSystemFile> &p_files, bool p_include_new_files);
	bool clear_cache();

	Vector<TagFileSystemTag> get_tags(const String &p_search = String()) const;
	Vector<String> get_extensions(const String &p_search = String()) const;
	Vector<TagFileSystemFile> get_files(const String &p_search, const Vector<int64_t> &p_tag_ids, const Vector<String> &p_extensions) const;
	Vector<int64_t> get_file_tag_ids(ResourceUID::ID p_uid) const;

	bool add_tag(const String &p_tag);
	bool update_tag(int64_t p_tag_id, const Color &p_color, int p_priority);
	bool remove_tag(int64_t p_tag_id);
	bool set_file_tag(ResourceUID::ID p_uid, int64_t p_tag_id, bool p_enabled);
	bool update_file_tags(const Vector<ResourceUID::ID> &p_uids, const Vector<int64_t> &p_add_tag_ids, const Vector<int64_t> &p_remove_tag_ids);
};
