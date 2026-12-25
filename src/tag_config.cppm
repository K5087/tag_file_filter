export module tfs:config;

import godot;

using namespace godot;

class TagConfig {
public:
	static constexpr int DEFAULT_FILE_ICON_SIZE = 56;
	static constexpr int MIN_FILE_ICON_SIZE = 24;
	static constexpr int MAX_FILE_ICON_SIZE = 128;

	enum NewFileTagPolicy {
		ASK = 0,
		CREATE = 1,
		SKIP = 2,
	};

	struct Filters {
		PackedStringArray selected_tag_names;
		PackedStringArray enabled_tag_names;
		PackedStringArray selected_extensions;
		PackedStringArray enabled_extensions;
	};

	void load();
	void save() const;
	NewFileTagPolicy get_new_file_policy() const { return policy; }
	void set_new_file_policy(int p_policy);
	int get_file_icon_size() const { return file_icon_size; }
	void set_file_icon_size(int p_size) { file_icon_size = p_size; }
	Filters filters;

private:
	String path;
	Ref<ConfigFile> file;
	NewFileTagPolicy policy = ASK;
	int file_icon_size = DEFAULT_FILE_ICON_SIZE;
};
