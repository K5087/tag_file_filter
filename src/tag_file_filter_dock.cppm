module;
#include <cstdint>
#include <godot_cpp/classes/wrapped.hpp>
export module tfs:dock;

import :config;
import :database;
import godot;

using namespace godot;

export class TagFileFilterDock : public EditorDock {
	GDCLASS(TagFileFilterDock, EditorDock);

	TagConfig config;
	TagFileSystem *database = nullptr;

	LineEdit *search = nullptr;
	HSplitContainer *content_split = nullptr;
	ItemList *file_size_preview = nullptr;
	HBoxContainer *active_tags = nullptr;
	TextureButton *active_tags_bulk_button = nullptr;
	HBoxContainer *active_extensions = nullptr;
	TextureButton *active_extensions_bulk_button = nullptr;
	ItemList *files = nullptr;
	HFlowContainer *tag_library = nullptr;
	HFlowContainer *extension_library = nullptr;
	ItemList *assigned_tag_list = nullptr;
	ItemList *available_tag_list = nullptr;
	Button *tag_branch_button = nullptr;
	Button *extension_branch_button = nullptr;
	ScrollContainer *tag_library_scroll = nullptr;
	ScrollContainer *extension_library_scroll = nullptr;
	Label *status = nullptr;
	LineEdit *available_tag_search = nullptr;

	AcceptDialog *tag_settings_dialog = nullptr;
	AcceptDialog *settings_dialog = nullptr;
	ColorPickerButton *tag_color = nullptr;
	Button *tag_preview = nullptr;
	LineEdit *tag_name_edit = nullptr;
	Label *tag_settings_error = nullptr;
	SpinBox *tag_priority = nullptr;
	AcceptDialog *tag_delete_dialog = nullptr;
	ConfirmationDialog *tag_create_dialog = nullptr;
	ConfirmationDialog *file_tag_dialog = nullptr;
	ConfirmationDialog *clear_cache_dialog = nullptr;
	ConfirmationDialog *new_file_dialog = nullptr;
	Label *new_file_prompt_label = nullptr;
	OptionButton *new_file_policy_option = nullptr;
	CheckBox *remember_new_file_policy = nullptr;
	Timer *scan_poll_timer = nullptr;
	Timer *search_debounce_timer = nullptr;

	Vector<TagFileSystemTag> tags;
	Vector<std::int64_t> selected_tag_ids;
	Vector<std::int64_t> enabled_tag_ids;
	Vector<String> selected_extensions;
	Vector<String> enabled_extensions;
	Vector<String> file_paths;
	Vector<std::int64_t> file_tag_target_uids;
	HashSet<std::int64_t> existing_file_tag_ids;
	Vector<std::int64_t> pending_add_tag_ids;
	Vector<std::int64_t> pending_remove_tag_ids;
	String pending_tag_name;
	std::int64_t editing_tag_id = 0;
	std::int64_t deleting_tag_id = 0;
	bool scan_requested = false;
	bool scan_started = false;
	bool filters_restored = false;
	TagFileScan pending_scan;

	bool _refresh_view();
	void _refresh_active_tags();
	void _refresh_active_extensions();
	bool _refresh_tag_library();
	bool _refresh_extension_library();
	bool _refresh_files();
	void _refresh_file_icons(bool p_sources_changed);
	void _file_list_gui_input(const Ref<InputEvent> &p_event);
	void _update_file_size_preview(int p_size);
	void _center_file_size_preview();
	void _apply_default_bottom_height();
	void _update_filter_theme();
	void _capture_filter_state();
	void _restore_filter_state();
	void _scan_pressed();
	void _scan_poll();
	void _finish_scan(bool p_include_new_files);
	void _settings_pressed();
	void _new_file_policy_selected(int p_index);
	void _clear_cache_requested();
	void _clear_cache_confirmed();
	void _new_files_create_confirmed();
	void _new_files_skip_confirmed();
	void _apply_new_file_decision(bool p_include_new_files);
	bool _search_changed(const String &p_text);
	void _search_submitted(const String &p_text);
	void _create_tag_confirmed();
	void _tag_branch_toggled(bool p_expanded);
	void _extension_branch_toggled(bool p_expanded);
	void _active_tag_pressed(int64_t p_tag_id, Button *p_chip, const Color &p_color);
	void _active_tag_gui_input(const Ref<InputEvent> &p_event, int64_t p_tag_id);
	void _active_tags_bulk_pressed();
	void _active_tags_bulk_gui_input(const Ref<InputEvent> &p_event);
	void _active_extension_pressed(const String &p_extension, Button *p_chip);
	void _active_extension_gui_input(const Ref<InputEvent> &p_event, const String &p_extension);
	void _active_extensions_bulk_pressed();
	void _active_extensions_bulk_gui_input(const Ref<InputEvent> &p_event);
	void _library_tag_pressed(int64_t p_tag_id);
	void _library_extension_pressed(const String &p_extension);
	void _tag_chip_gui_input(const Ref<InputEvent> &p_event, int64_t p_tag_id);
	void _file_activated(int p_index);
	void _file_item_clicked(int p_index, const Vector2 &p_position, int p_button);
	void _open_file_tag_dialog();
	void _refresh_file_tag_lists(const String &p_search);
	void _available_tag_clicked(int p_index, const Vector2 &p_position, int p_button);
	void _assigned_tag_clicked(int p_index, const Vector2 &p_position, int p_button);
	void _apply_file_tag_changes();
	void _tag_preview_gui_input(const Ref<InputEvent> &p_event);
	void _tag_name_gui_input(const Ref<InputEvent> &p_event);
	bool _finish_tag_rename();
	void _save_tag_settings();
	void _tag_color_changed(const Color &p_color);
	void _tag_settings_custom_action(const String &p_action);
	void _delete_tag_confirmed();
	void _delete_tag_canceled();
	void _restore_tag_settings();
	void _open_tag_settings(int64_t p_tag_id);

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	static constexpr const char *TRANSLATION_DOMAIN = "tag_file_filter";

	void _input(const Ref<InputEvent> &p_event) override;
	TagFileFilterDock();
	~TagFileFilterDock();
	void _save_layout_to_config(const Ref<ConfigFile> &p_config, const String &p_section) const override;
	void _load_layout_from_config(const Ref<ConfigFile> &p_config, const String &p_section) override;
};
