#pragma once

#include "core/io/resource_uid.h"
#include "core/math/color.h"
#include "core/templates/vector.h"
#include "editor/docks/editor_dock.h"

class AcceptDialog;
class Button;
class CheckBox;
class ColorPickerButton;
class ConfirmationDialog;
class HBoxContainer;
class HFlowContainer;
class HSplitContainer;
class InputEvent;
class ItemList;
class Label;
class LineEdit;
class OptionButton;
class ScrollContainer;
class SpinBox;
class TagFileSystem;
class Timer;
class TextureButton;
struct Vector2;

class TagFileSystemDock : public EditorDock {
	GDCLASS(TagFileSystemDock, EditorDock);

	enum NewFileTagPolicy {
		NEW_FILE_TAG_POLICY_ASK,
		NEW_FILE_TAG_POLICY_CREATE,
		NEW_FILE_TAG_POLICY_SKIP,
	};

	TagFileSystem *database = nullptr;

	LineEdit *search = nullptr;
	HSplitContainer *content_split = nullptr;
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
	Timer *filesystem_ready_timer = nullptr;

	Vector<int64_t> selected_tag_ids;
	Vector<int64_t> enabled_tag_ids;
	Vector<String> selected_extensions;
	Vector<String> enabled_extensions;
	Vector<String> file_paths;
	Vector<ResourceUID::ID> file_tag_target_uids;
	Vector<int64_t> existing_file_tag_ids;
	Vector<int64_t> pending_add_tag_ids;
	Vector<int64_t> pending_remove_tag_ids;
	String pending_tag_name;
	int64_t editing_tag_id = 0;
	int64_t deleting_tag_id = 0;
	bool scan_requested = false;
	bool scan_started = false;
	NewFileTagPolicy new_file_tag_policy = NEW_FILE_TAG_POLICY_ASK;
	int pending_new_file_count = 0;

	void _refresh_view();
	void _update_branch_icons();
	void _save_persistent_state();
	void _restore_filter_state();
	void _refresh_when_filesystem_ready();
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
	void _search_changed(const String &p_text);
	void _search_submitted(const String &p_text);
	void _create_tag_confirmed();
	void _tag_branch_toggled(bool p_expanded);
	void _extension_branch_toggled(bool p_expanded);
	void _active_tag_pressed(int64_t p_tag_id);
	void _active_tag_gui_input(const Ref<InputEvent> &p_event, int64_t p_tag_id);
	void _active_tags_bulk_pressed();
	void _active_tags_bulk_gui_input(const Ref<InputEvent> &p_event);
	void _active_extension_pressed(const String &p_extension);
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
	void _save_tag_settings();
	void _tag_color_changed(const Color &p_color);
	void _tag_settings_custom_action(const String &p_action);
	void _delete_tag_confirmed();
	void _delete_tag_canceled();
	void _restore_tag_settings();
	void _open_tag_settings(int64_t p_tag_id);

protected:
	void _notification(int p_what);

public:
	TagFileSystemDock();
	~TagFileSystemDock();
};
