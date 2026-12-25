module;
#include <algorithm>
#include <cstdint>
#include <godot_cpp/core/error_macros.hpp>
module tfs;
import :config;
import godot;

using namespace godot;

void TagConfig::load() {
	EditorInterface *editor = EditorInterface::get_singleton();
	if (!editor || !editor->get_editor_paths()) {
		ERR_PRINT("TagConfig: editor paths are not initialized.");
		return;
	}

	const String config_path = editor->get_editor_paths()->get_project_settings_dir().path_join("tag_file_filter.cfg");
	const bool migrate = !FileAccess::file_exists(config_path);
	file.instantiate();
	if (!migrate && file->load(config_path) != OK) {
		// Keep an unreadable configuration intact, including on dock shutdown.
		path = String();
		ERR_PRINT(String("TagConfig: could not load ") + config_path);
		return;
	}
	path = config_path;

	const auto read = [&](const String &p_section, const String &p_key, const Variant &p_default) {
		if (migrate) {
			return editor->get_editor_settings()->get_project_metadata("tfs", p_key, p_default);
		}
		return file->get_value(p_section, p_key, p_default);
	};
	const auto read_filter = [&](const String &p_key) -> PackedStringArray {
		const Variant value = read("filter", p_key, PackedStringArray());
		if (value.get_type() != Variant::PACKED_STRING_ARRAY) {
			return {};
		}
		return value;
	};

	const Variant value = read("scan", "new_file_tag_policy", int(ASK));
	const auto stored_policy = value.get_type() == Variant::INT ? std::int64_t(value) : std::int64_t(ASK);
	policy = stored_policy >= ASK && stored_policy <= SKIP ? NewFileTagPolicy(stored_policy) : ASK;
	filters.selected_tag_names = read_filter("selected_tag_names");
	filters.enabled_tag_names = read_filter("enabled_tag_names");
	filters.selected_extensions = read_filter("selected_extensions");
	filters.enabled_extensions = read_filter("enabled_extensions");
	const Variant icon_size = file->get_value("ui", "file_icon_size", DEFAULT_FILE_ICON_SIZE);
	if (icon_size.get_type() == Variant::INT) {
		file_icon_size = int(std::clamp<std::int64_t>(std::int64_t(icon_size), MIN_FILE_ICON_SIZE, MAX_FILE_ICON_SIZE));
	}
}

void TagConfig::save() const {
	if (path.is_empty()) {
		return;
	}
	file->set_value("scan", "new_file_tag_policy", int(policy));
	file->set_value("filter", "selected_tag_names", filters.selected_tag_names);
	file->set_value("filter", "enabled_tag_names", filters.enabled_tag_names);
	file->set_value("filter", "selected_extensions", filters.selected_extensions);
	file->set_value("filter", "enabled_extensions", filters.enabled_extensions);
	file->set_value("ui", "file_icon_size", file_icon_size);
	if (file->save(path) != OK) {
		ERR_PRINT(String("TagConfig: could not save ") + path);
	}
}

void TagConfig::set_new_file_policy(int p_policy) {
	if (p_policy < ASK || p_policy > SKIP) {
		return;
	}
	policy = NewFileTagPolicy(p_policy);
}
