#include "tag_filesystem_dock.h"

#include "../core/tag_filesystem.h"

#include "core/input/input_event.h"
#include "core/io/resource_uid.h"
#include "core/math/math_funcs.h"
#include "core/math/vector2i.h"
#include "core/object/callable_mp.h"
#include "core/string/ustring.h"
#include "core/templates/vector.h"
#include "editor/docks/filesystem_dock.h"
#include "editor/file_system/editor_file_system.h"
#include "editor/settings/editor_settings.h"
#include "scene/gui/box_container.h"
#include "scene/gui/button.h"
#include "scene/gui/check_box.h"
#include "scene/gui/color_picker.h"
#include "scene/gui/dialogs.h"
#include "scene/gui/flow_container.h"
#include "scene/gui/item_list.h"
#include "scene/gui/label.h"
#include "scene/gui/line_edit.h"
#include "scene/gui/option_button.h"
#include "scene/gui/scroll_container.h"
#include "scene/gui/separator.h"
#include "scene/gui/spin_box.h"
#include "scene/gui/split_container.h"
#include "scene/gui/texture_button.h"
#include "scene/main/timer.h"
#include "scene/resources/style_box_flat.h"

static constexpr int TFS_ACTION_ICON_SIZE = 30;
static constexpr int TFS_ACTION_ICON_RIGHT_PADDING = 5;

static void _clear_chip_container(Container *p_container) {
	while (p_container->get_child_count() > 0) {
		Node *child = p_container->get_child(0);
		p_container->remove_child(child);
		child->queue_free();
	}
}

static Ref<StyleBoxFlat> _make_chip_style(const Color &p_color) {
	Ref<StyleBoxFlat> style;
	style.instantiate();
	style->set_bg_color(p_color);
	style->set_border_color(p_color.darkened(0.2));
	style->set_border_width_all(1);
	style->set_corner_radius_all(12);
	style->set_content_margin_individual(10, 4, 10, 4);
	return style;
}

static void _set_tag_chip_color(Button *p_button, const Color &p_color) {
	const Color text_color = p_color.get_luminance() > 0.58 ? Color(0.08, 0.09, 0.11) : Color(0.96, 0.97, 1.0);
	p_button->add_theme_color_override("font_color", text_color);
	p_button->add_theme_color_override("font_hover_color", text_color);
	p_button->add_theme_color_override("font_pressed_color", text_color);
	p_button->add_theme_color_override("font_hover_pressed_color", text_color);
	p_button->add_theme_style_override("normal", _make_chip_style(p_color));
	const Ref<StyleBoxFlat> hover_style = _make_chip_style(p_color.lightened(0.12));
	p_button->add_theme_style_override("hover", hover_style);
	p_button->add_theme_style_override("hover_pressed", hover_style);
	p_button->add_theme_style_override("hover_mirrored", hover_style);
	p_button->add_theme_style_override("hover_pressed_mirrored", hover_style);
	p_button->add_theme_style_override("pressed", _make_chip_style(p_color.darkened(0.12)));
	p_button->add_theme_style_override("focus", _make_chip_style(p_color));
}

static Button *_make_tag_chip(const String &p_text, const Color &p_color) {
	Button *button = memnew(Button);
	button->set_text(p_text);
	button->set_focus_mode(Control::FOCUS_NONE);
	button->set_custom_minimum_size(Size2(68, 30));
	_set_tag_chip_color(button, p_color);
	return button;
}

static TextureButton *_make_tag_action_button() {
	TextureButton *button = memnew(TextureButton);
	button->set_focus_mode(Control::FOCUS_NONE);
	button->set_custom_minimum_size(Size2(TFS_ACTION_ICON_SIZE, TFS_ACTION_ICON_SIZE));
	button->set_v_size_flags(Control::SIZE_SHRINK_CENTER);
	button->set_ignore_texture_size(true);
	button->set_stretch_mode(TextureButton::STRETCH_SCALE);
	return button;
}

static void _add_tag_action_right_padding(HBoxContainer *p_row) {
	Control *right_padding = memnew(Control);
	right_padding->set_custom_minimum_size(Size2(TFS_ACTION_ICON_RIGHT_PADDING, 0));
	p_row->add_child(right_padding);
}

static Button *_make_branch_button(const String &p_text) {
	Button *button = memnew(Button);
	button->set_text(p_text);
	button->set_text_alignment(HORIZONTAL_ALIGNMENT_LEFT);
	button->set_icon_alignment(HORIZONTAL_ALIGNMENT_LEFT);
	button->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	button->set_custom_minimum_size(Size2(0, 28));
	button->set_flat(true);
	button->set_focus_mode(Control::FOCUS_NONE);
	button->set_toggle_mode(true);
	button->set_pressed(true);
	return button;
}

static void _set_branch_button_expanded(Button *p_button, bool p_expanded) {
	p_button->set_button_icon(p_button->get_theme_icon(p_expanded ? SNAME("arrow") : SNAME("arrow_collapsed"), SNAME("Tree")));
}

static Ref<Texture2D> _get_file_tile_icon(Control *p_owner, const String &p_path) {
	EditorFileSystem *filesystem = EditorFileSystem::get_singleton();
	int file_index = -1;
	EditorFileSystemDirectory *directory = filesystem ? filesystem->find_file(p_path, &file_index) : nullptr;
	if (directory) {
		const StringName file_type = directory->get_file_type(file_index);
		if (!file_type.is_empty() && p_owner->has_theme_icon(file_type, SNAME("EditorIcons"))) {
			return p_owner->get_editor_theme_icon(file_type);
		}
	}
	return p_owner->get_editor_theme_icon(SNAME("File"));
}

TagFileSystemDock::TagFileSystemDock() {
	set_title(TTR("Tag File System"));
	set_available_layouts(EditorDock::DOCK_LAYOUT_ALL);
	set_default_slot(EditorDock::DOCK_SLOT_BOTTOM);
	database = memnew(TagFileSystem);

	VBoxContainer *root = memnew(VBoxContainer);
	root->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	add_child(root);

	HBoxContainer *toolbar = memnew(HBoxContainer);
	root->add_child(toolbar);
	Button *scan_button = memnew(Button);
	scan_button->set_text(TTR("Scan UIDs"));
	scan_button->connect("pressed", callable_mp(this, &TagFileSystemDock::_scan_pressed));
	toolbar->add_child(scan_button);
	search = memnew(LineEdit);
	search->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	search->set_placeholder(TTR("Search files or enter a tag"));
	search->connect("text_changed", callable_mp(this, &TagFileSystemDock::_search_changed));
	search->connect("text_submitted", callable_mp(this, &TagFileSystemDock::_search_submitted));
	toolbar->add_child(search);
	Button *settings_button = memnew(Button);
	settings_button->set_text(TTR("Settings"));
	settings_button->connect("pressed", callable_mp(this, &TagFileSystemDock::_settings_pressed));
	toolbar->add_child(settings_button);

	content_split = memnew(HSplitContainer);
	content_split->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	root->add_child(content_split);

	VBoxContainer *main_column = memnew(VBoxContainer);
	main_column->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	content_split->add_child(main_column);

	HBoxContainer *active_tags_row = memnew(HBoxContainer);
	active_tags_row->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	active_tags_row->set_custom_minimum_size(Size2(0, 38));
	main_column->add_child(active_tags_row);
	ScrollContainer *active_tags_scroll = memnew(ScrollContainer);
	active_tags_scroll->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	active_tags_scroll->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_AUTO);
	active_tags_scroll->set_vertical_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
	active_tags_row->add_child(active_tags_scroll);
	active_tags = memnew(HBoxContainer);
	active_tags->add_theme_constant_override("separation", 6);
	active_tags_scroll->add_child(active_tags);
	active_tags_bulk_button = _make_tag_action_button();
	active_tags_bulk_button->set_tooltip_text(TTR("Left-click to clear all enabled tag filters, or select all when none are enabled. Right-click to move all active tags back to the tag library."));
	active_tags_bulk_button->connect("pressed", callable_mp(this, &TagFileSystemDock::_active_tags_bulk_pressed));
	active_tags_bulk_button->connect("gui_input", callable_mp(this, &TagFileSystemDock::_active_tags_bulk_gui_input));
	active_tags_row->add_child(active_tags_bulk_button);
	_add_tag_action_right_padding(active_tags_row);
	main_column->add_child(memnew(HSeparator));

	files = memnew(ItemList);
	files->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	files->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	files->add_theme_constant_override("h_separation", 8);
	files->add_theme_constant_override("v_separation", 8);
	files->set_allow_rmb_select(false);
	files->set_select_mode(ItemList::SELECT_MULTI);
	files->set_max_columns(0);
	files->set_icon_mode(ItemList::ICON_MODE_TOP);
	files->set_fixed_column_width(132);
	files->set_max_text_lines(1);
	files->set_fixed_icon_size(Size2i(56, 56));
	files->connect("item_activated", callable_mp(this, &TagFileSystemDock::_file_activated));
	files->connect("item_clicked", callable_mp(this, &TagFileSystemDock::_file_item_clicked));
	main_column->add_child(files);
	main_column->add_child(memnew(HSeparator));

	HBoxContainer *active_extensions_row = memnew(HBoxContainer);
	active_extensions_row->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	active_extensions_row->set_custom_minimum_size(Size2(0, 38));
	main_column->add_child(active_extensions_row);
	ScrollContainer *active_extensions_scroll = memnew(ScrollContainer);
	active_extensions_scroll->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	active_extensions_scroll->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_AUTO);
	active_extensions_scroll->set_vertical_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
	active_extensions_row->add_child(active_extensions_scroll);
	active_extensions = memnew(HBoxContainer);
	active_extensions->add_theme_constant_override("separation", 6);
	active_extensions_scroll->add_child(active_extensions);
	active_extensions_bulk_button = _make_tag_action_button();
	active_extensions_bulk_button->set_tooltip_text(TTR("Left-click to clear all enabled extension filters, or select all when none are enabled. Right-click to move all active extensions back to the extension tag library."));
	active_extensions_bulk_button->connect("pressed", callable_mp(this, &TagFileSystemDock::_active_extensions_bulk_pressed));
	active_extensions_bulk_button->connect("gui_input", callable_mp(this, &TagFileSystemDock::_active_extensions_bulk_gui_input));
	active_extensions_row->add_child(active_extensions_bulk_button);
	_add_tag_action_right_padding(active_extensions_row);

	VBoxContainer *library_column = memnew(VBoxContainer);
	library_column->set_custom_minimum_size(Size2(210, 0));
	content_split->add_child(library_column);
	tag_branch_button = _make_branch_button(TTR("Tags"));
	tag_branch_button->connect("toggled", callable_mp(this, &TagFileSystemDock::_tag_branch_toggled));
	library_column->add_child(tag_branch_button);
	tag_library_scroll = memnew(ScrollContainer);
	tag_library_scroll->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	tag_library_scroll->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	library_column->add_child(tag_library_scroll);
	tag_library = memnew(HFlowContainer);
	tag_library->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	tag_library->add_theme_constant_override("h_separation", 6);
	tag_library->add_theme_constant_override("v_separation", 6);
	tag_library_scroll->add_child(tag_library);
	extension_branch_button = _make_branch_button(TTR("Extension Tags"));
	extension_branch_button->connect("toggled", callable_mp(this, &TagFileSystemDock::_extension_branch_toggled));
	library_column->add_child(extension_branch_button);
	extension_library_scroll = memnew(ScrollContainer);
	extension_library_scroll->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	extension_library_scroll->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	library_column->add_child(extension_library_scroll);
	extension_library = memnew(HFlowContainer);
	extension_library->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	extension_library->add_theme_constant_override("h_separation", 6);
	extension_library->add_theme_constant_override("v_separation", 6);
	extension_library_scroll->add_child(extension_library);

	status = memnew(Label);
	status->set_text(TTR("Ready"));
	root->add_child(status);

	settings_dialog = memnew(AcceptDialog);
	settings_dialog->set_title(TTR("TFS Settings"));
	settings_dialog->set_ok_button_text(TTR("Close"));
	add_child(settings_dialog);
	VBoxContainer *new_file_settings_box = memnew(VBoxContainer);
	new_file_settings_box->set_custom_minimum_size(Size2(400, 135));
	settings_dialog->add_child(new_file_settings_box);
	Label *new_file_policy_label = memnew(Label);
	new_file_policy_label->set_text(TTR("When a scanned file has no database record"));
	new_file_settings_box->add_child(new_file_policy_label);
	new_file_policy_option = memnew(OptionButton);
	new_file_policy_option->add_item(TTR("Ask on each scan"), NEW_FILE_TAG_POLICY_ASK);
	new_file_policy_option->add_item(TTR("Create directory tags and record files"), NEW_FILE_TAG_POLICY_CREATE);
	new_file_policy_option->add_item(TTR("Skip new files"), NEW_FILE_TAG_POLICY_SKIP);
	new_file_policy_option->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	new_file_policy_option->connect("item_selected", callable_mp(this, &TagFileSystemDock::_new_file_policy_selected));
	new_file_settings_box->add_child(new_file_policy_option);
	Button *clear_cache_button = memnew(Button);
	clear_cache_button->set_text(TTR("Clear Database Cache"));
	clear_cache_button->connect("pressed", callable_mp(this, &TagFileSystemDock::_clear_cache_requested));
	new_file_settings_box->add_child(clear_cache_button);

	clear_cache_dialog = memnew(ConfirmationDialog);
	clear_cache_dialog->set_title(TTR("Clear Database Cache"));
	clear_cache_dialog->set_text(TTR("This clears cached file and tag records. Project files are not deleted."));
	clear_cache_dialog->set_ok_button_text(TTR("Clear Cache"));
	clear_cache_dialog->set_cancel_button_text(TTR("Cancel"));
	clear_cache_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_clear_cache_confirmed));
	add_child(clear_cache_dialog);

	new_file_dialog = memnew(ConfirmationDialog);
	new_file_dialog->set_title(TTR("New Files Found"));
	new_file_dialog->set_ok_button_text(TTR("Create Tags and Record"));
	new_file_dialog->set_cancel_button_text(TTR("Skip New Files"));
	new_file_dialog->set_hide_on_ok(false);
	new_file_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_new_files_create_confirmed));
	new_file_dialog->connect("canceled", callable_mp(this, &TagFileSystemDock::_new_files_skip_confirmed));
	add_child(new_file_dialog);
	VBoxContainer *new_file_prompt_box = memnew(VBoxContainer);
	new_file_dialog->add_child(new_file_prompt_box);
	new_file_prompt_label = memnew(Label);
	new_file_prompt_label->set_custom_minimum_size(Size2(480, 0));
	new_file_prompt_label->set_autowrap_mode(TextServer::AUTOWRAP_WORD);
	new_file_prompt_label->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	new_file_prompt_box->add_child(new_file_prompt_label);
	remember_new_file_policy = memnew(CheckBox);
	remember_new_file_policy->set_text(TTR("Remember this choice for future scans"));
	new_file_prompt_box->add_child(remember_new_file_policy);

	tag_settings_dialog = memnew(ConfirmationDialog);
	tag_settings_dialog->set_title(TTR("Tag Settings"));
	tag_settings_dialog->set_ok_button_text(TTR("Save"));
	tag_settings_dialog->set_hide_on_ok(false);
	tag_settings_dialog->add_button(TTR("Delete Tag"), true, "delete_tag");
	tag_settings_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_save_tag_settings));
	tag_settings_dialog->connect("custom_action", callable_mp(this, &TagFileSystemDock::_tag_settings_custom_action));
	add_child(tag_settings_dialog);
	VBoxContainer *settings_box = memnew(VBoxContainer);
	settings_box->set_custom_minimum_size(Size2(380, 135));
	tag_settings_dialog->add_child(settings_box);
	Label *color_label = memnew(Label);
	color_label->set_text(TTR("Color"));
	settings_box->add_child(color_label);
	HBoxContainer *color_row = memnew(HBoxContainer);
	color_row->add_theme_constant_override("separation", 8);
	settings_box->add_child(color_row);
	tag_preview = _make_tag_chip(TTR("Tag"), Color(0.42, 0.65, 0.95));
	tag_preview->set_h_size_flags(Control::SIZE_SHRINK_BEGIN);
	color_row->add_child(tag_preview);
	Control *color_row_spacer = memnew(Control);
	color_row_spacer->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	color_row->add_child(color_row_spacer);
	tag_color = memnew(ColorPickerButton);
	tag_color->set_edit_alpha(false);
	tag_color->set_custom_minimum_size(Size2(64, 30));
	tag_color->set_h_size_flags(Control::SIZE_SHRINK_END);
	tag_color->connect("color_changed", callable_mp(this, &TagFileSystemDock::_tag_color_changed));
	color_row->add_child(tag_color);
	Label *priority_label = memnew(Label);
	priority_label->set_text(TTR("Priority (must be unique)"));
	settings_box->add_child(priority_label);
	tag_priority = memnew(SpinBox);
	tag_priority->set_min(-1000000);
	tag_priority->set_max(1000000);
	tag_priority->set_step(1);
	settings_box->add_child(tag_priority);

	tag_delete_dialog = memnew(ConfirmationDialog);
	tag_delete_dialog->set_title(TTR("Delete Tag"));
	tag_delete_dialog->set_text(TTR("Delete this tag and remove it from all files?"));
	tag_delete_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_delete_tag_confirmed));
	tag_delete_dialog->connect("canceled", callable_mp(this, &TagFileSystemDock::_delete_tag_canceled));
	add_child(tag_delete_dialog);

	tag_create_dialog = memnew(ConfirmationDialog);
	tag_create_dialog->set_title(TTR("Create Tag"));
	tag_create_dialog->set_ok_button_text(TTR("Create"));
	tag_create_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_create_tag_confirmed));
	add_child(tag_create_dialog);

	file_tag_dialog = memnew(ConfirmationDialog);
	file_tag_dialog->set_title(TTR("Edit Tags for Selected Files"));
	file_tag_dialog->set_ok_button_text(TTR("Apply"));
	file_tag_dialog->set_hide_on_ok(false);
	file_tag_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_apply_file_tag_changes));
	add_child(file_tag_dialog);

	HBoxContainer *tag_lists = memnew(HBoxContainer);
	tag_lists->set_custom_minimum_size(Size2(680, 360));
	tag_lists->add_theme_constant_override("separation", 12);
	file_tag_dialog->add_child(tag_lists);

	VBoxContainer *assigned_column = memnew(VBoxContainer);
	assigned_column->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	assigned_column->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	tag_lists->add_child(assigned_column);
	Label *assigned_label = memnew(Label);
	assigned_label->set_text(TTR("Assigned Tags (click to remove)"));
	assigned_column->add_child(assigned_label);
	assigned_tag_list = memnew(ItemList);
	assigned_tag_list->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	assigned_tag_list->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	assigned_tag_list->set_select_mode(ItemList::SELECT_SINGLE);
	assigned_tag_list->connect("item_clicked", callable_mp(this, &TagFileSystemDock::_assigned_tag_clicked));
	assigned_column->add_child(assigned_tag_list);

	VBoxContainer *available_column = memnew(VBoxContainer);
	available_column->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	available_column->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	tag_lists->add_child(available_column);
	Label *available_label = memnew(Label);
	available_label->set_text(TTR("Available Tags (click to add)"));
	available_column->add_child(available_label);
	available_tag_search = memnew(LineEdit);
	available_tag_search->set_placeholder(TTR("Search tags"));
	available_tag_search->set_clear_button_enabled(true);
	available_tag_search->connect("text_changed", callable_mp(this, &TagFileSystemDock::_refresh_file_tag_lists));
	available_column->add_child(available_tag_search);
	available_tag_list = memnew(ItemList);
	available_tag_list->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	available_tag_list->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	available_tag_list->set_select_mode(ItemList::SELECT_SINGLE);
	available_tag_list->connect("item_clicked", callable_mp(this, &TagFileSystemDock::_available_tag_clicked));
	available_column->add_child(available_tag_list);

	scan_poll_timer = memnew(Timer);
	scan_poll_timer->set_one_shot(true);
	scan_poll_timer->set_wait_time(0.1);
	scan_poll_timer->connect("timeout", callable_mp(this, &TagFileSystemDock::_scan_poll));
	add_child(scan_poll_timer);

	filesystem_ready_timer = memnew(Timer);
	filesystem_ready_timer->set_one_shot(true);
	filesystem_ready_timer->set_wait_time(10);
	filesystem_ready_timer->connect("timeout", callable_mp(this, &TagFileSystemDock::_refresh_when_filesystem_ready));
	add_child(filesystem_ready_timer);
}

TagFileSystemDock::~TagFileSystemDock() {
	if (database) {
		memdelete(database);
		database = nullptr;
	}
}

void TagFileSystemDock::_refresh_view() {
	if (!database || !database->is_valid()) {
		status->set_text(TTR("Database initialization failed. Check the Godot output."));
		return;
	}
	const String query = search->get_text().strip_edges();
	const Vector<TagFileSystemTag> all_tags = database->get_tags();
	int active_tag_count = 0;
	int enabled_active_tag_count = 0;
	for (const TagFileSystemTag &tag : all_tags) {
		if (selected_tag_ids.has(tag.id)) {
			active_tag_count++;
			if (enabled_tag_ids.has(tag.id)) {
				enabled_active_tag_count++;
			}
		}
	}
	const StringName tag_selection_icon = enabled_active_tag_count == 0 ? SNAME("GuiUnchecked") : (enabled_active_tag_count == active_tag_count ? SNAME("GuiChecked") : SNAME("GuiIndeterminate"));
	active_tags_bulk_button->set_texture_normal(get_editor_theme_icon(tag_selection_icon));
	active_tags_bulk_button->set_disabled(active_tag_count == 0);
	const int active_extension_count = selected_extensions.size();
	int enabled_active_extension_count = 0;
	for (const String &extension : selected_extensions) {
		if (enabled_extensions.has(extension)) {
			enabled_active_extension_count++;
		}
	}
	const StringName extension_selection_icon = enabled_active_extension_count == 0 ? SNAME("GuiUnchecked") : (enabled_active_extension_count == active_extension_count ? SNAME("GuiChecked") : SNAME("GuiIndeterminate"));
	active_extensions_bulk_button->set_texture_normal(get_editor_theme_icon(extension_selection_icon));
	active_extensions_bulk_button->set_disabled(active_extension_count == 0);

	_clear_chip_container(active_tags);
	for (const TagFileSystemTag &tag : all_tags) {
		if (selected_tag_ids.has(tag.id)) {
			const bool enabled = enabled_tag_ids.has(tag.id);
			Button *chip = _make_tag_chip(tag.name, enabled ? tag.color : tag.color.darkened(0.55));
			chip->set_toggle_mode(true);
			chip->set_pressed(enabled);
			chip->connect("pressed", callable_mp(this, &TagFileSystemDock::_active_tag_pressed).bind(tag.id));
			chip->connect("gui_input", callable_mp(this, &TagFileSystemDock::_active_tag_gui_input).bind(tag.id));
			active_tags->add_child(chip);
		}
	}

	_clear_chip_container(active_extensions);
	for (const String &extension : selected_extensions) {
		const bool enabled = enabled_extensions.has(extension);
		Button *chip = _make_tag_chip("." + extension, enabled ? Color(0.24, 0.29, 0.36) : Color(0.13, 0.15, 0.18));
		chip->set_toggle_mode(true);
		chip->set_pressed(enabled);
		chip->connect("pressed", callable_mp(this, &TagFileSystemDock::_active_extension_pressed).bind(extension));
		chip->connect("gui_input", callable_mp(this, &TagFileSystemDock::_active_extension_gui_input).bind(extension));
		active_extensions->add_child(chip);
	}

	_clear_chip_container(tag_library);
	for (const TagFileSystemTag &tag : database->get_tags(query)) {
		Button *chip = _make_tag_chip(tag.name, tag.color);
		chip->connect("pressed", callable_mp(this, &TagFileSystemDock::_library_tag_pressed).bind(tag.id));
		chip->connect("gui_input", callable_mp(this, &TagFileSystemDock::_tag_chip_gui_input).bind(tag.id));
		tag_library->add_child(chip);
	}

	_clear_chip_container(extension_library);
	for (const String &extension : database->get_extensions(query)) {
		Button *chip = _make_tag_chip("." + extension, Color(0.24, 0.29, 0.36));
		chip->connect("pressed", callable_mp(this, &TagFileSystemDock::_library_extension_pressed).bind(extension));
		extension_library->add_child(chip);
	}

	Vector<ResourceUID::ID> previously_selected_uids;
	for (int selected_index : files->get_selected_items()) {
		previously_selected_uids.push_back(static_cast<ResourceUID::ID>(int64_t(files->get_item_metadata(selected_index))));
	}
	files->clear();
	file_paths.clear();
	const Vector<TagFileSystemFile> file_entries = database->get_files(query, enabled_tag_ids, enabled_extensions);
	for (const TagFileSystemFile &file : file_entries) {
		const int index = files->add_item(file.path.get_file(), _get_file_tile_icon(this, file.path), true);
		file_paths.push_back(file.path);
		files->set_item_metadata(index, int64_t(file.uid));
		files->set_item_tooltip(index, vformat(TTR("%s\nUID: %s"), file.path, ResourceUID::get_singleton()->id_to_text(file.uid)));
		if (previously_selected_uids.has(file.uid)) {
			files->select(index, false);
		}
	}
	status->set_text(vformat(TTR("Showing %d UID files"), file_entries.size()));
}

void TagFileSystemDock::_update_branch_icons() {
	_set_branch_button_expanded(tag_branch_button, tag_branch_button->is_pressed());
	_set_branch_button_expanded(extension_branch_button, extension_branch_button->is_pressed());
}

void TagFileSystemDock::_save_persistent_state() {
	EditorSettings *editor_settings = EditorSettings::get_singleton();
	if (!editor_settings) {
		return;
	}
	bool needs_save = false;
	if (content_split && !content_split->get_split_offsets().is_empty()) {
		editor_settings->set_project_metadata("tfs", "content_split_offset", content_split->get_split_offset());
		needs_save = true;
	}
	if (database && database->is_valid()) {
		PackedStringArray selected_tag_names;
		PackedStringArray enabled_tag_names;
		for (const TagFileSystemTag &tag : database->get_tags()) {
			if (selected_tag_ids.has(tag.id)) {
				selected_tag_names.push_back(tag.name);
			}
			if (enabled_tag_ids.has(tag.id)) {
				enabled_tag_names.push_back(tag.name);
			}
		}
		PackedStringArray selected_extension_names;
		PackedStringArray enabled_extension_names;
		for (const String &extension : selected_extensions) {
			selected_extension_names.push_back(extension);
		}
		for (const String &extension : enabled_extensions) {
			enabled_extension_names.push_back(extension);
		}
		editor_settings->set_project_metadata("tfs", "selected_tag_names", selected_tag_names);
		editor_settings->set_project_metadata("tfs", "enabled_tag_names", enabled_tag_names);
		editor_settings->set_project_metadata("tfs", "selected_extensions", selected_extension_names);
		editor_settings->set_project_metadata("tfs", "enabled_extensions", enabled_extension_names);
		needs_save = true;
	}
	if (needs_save) {
		editor_settings->save_project_metadata();
	}
}

void TagFileSystemDock::_restore_filter_state() {
	EditorSettings *editor_settings = EditorSettings::get_singleton();
	if (!editor_settings || !database || !database->is_valid()) {
		return;
	}
	const PackedStringArray selected_tag_names = editor_settings->get_project_metadata("tfs", "selected_tag_names", PackedStringArray());
	const PackedStringArray enabled_tag_names = editor_settings->get_project_metadata("tfs", "enabled_tag_names", PackedStringArray());
	const PackedStringArray stored_selected_extensions = editor_settings->get_project_metadata("tfs", "selected_extensions", PackedStringArray());
	const PackedStringArray stored_enabled_extensions = editor_settings->get_project_metadata("tfs", "enabled_extensions", PackedStringArray());
	const Vector<TagFileSystemTag> tags = database->get_tags();
	selected_tag_ids.clear();
	enabled_tag_ids.clear();
	for (const String &tag_name : selected_tag_names) {
		for (const TagFileSystemTag &tag : tags) {
			if (tag.name == tag_name && !selected_tag_ids.has(tag.id)) {
				selected_tag_ids.push_back(tag.id);
				break;
			}
		}
	}
	for (const String &tag_name : enabled_tag_names) {
		for (const TagFileSystemTag &tag : tags) {
			if (tag.name == tag_name && selected_tag_ids.has(tag.id) && !enabled_tag_ids.has(tag.id)) {
				enabled_tag_ids.push_back(tag.id);
				break;
			}
		}
	}
	selected_extensions.clear();
	enabled_extensions.clear();
	for (const String &extension : stored_selected_extensions) {
		if (!selected_extensions.has(extension)) {
			selected_extensions.push_back(extension);
		}
	}
	for (const String &extension : stored_enabled_extensions) {
		if (selected_extensions.has(extension) && !enabled_extensions.has(extension)) {
			enabled_extensions.push_back(extension);
		}
	}
}

void TagFileSystemDock::_notification(int p_what) {
	if (p_what == NOTIFICATION_PREDELETE) {
		_save_persistent_state();
	}
	EditorDock::_notification(p_what);
	switch (p_what) {
		case NOTIFICATION_READY: {
			EditorSettings *editor_settings = EditorSettings::get_singleton();
			if (editor_settings) {
				const int stored_policy = int(editor_settings->get_project_metadata("tfs", "new_file_tag_policy", NEW_FILE_TAG_POLICY_ASK));
				new_file_tag_policy = stored_policy >= NEW_FILE_TAG_POLICY_ASK && stored_policy <= NEW_FILE_TAG_POLICY_SKIP ? NewFileTagPolicy(stored_policy) : NEW_FILE_TAG_POLICY_ASK;
				const Variant stored_split_offset = editor_settings->get_project_metadata("tfs", "content_split_offset", String());
				if (stored_split_offset.get_type() == Variant::INT && !content_split->get_split_offsets().is_empty()) {
					content_split->set_split_offset(int(stored_split_offset));
				}
			}
			_restore_filter_state();
			new_file_policy_option->select(int(new_file_tag_policy));
			_update_branch_icons();
			_refresh_view();
			filesystem_ready_timer->start();
		} break;
		case NOTIFICATION_THEME_CHANGED: {
			if (is_inside_tree()) {
				_update_branch_icons();
				_refresh_view();
			}
		} break;
	}
}

void TagFileSystemDock::_refresh_when_filesystem_ready() {
	EditorFileSystem *filesystem = EditorFileSystem::get_singleton();
	if (!filesystem || filesystem->is_scanning() || !filesystem->get_filesystem()) {
		filesystem_ready_timer->start();
		return;
	}
	_refresh_view();
}

void TagFileSystemDock::_scan_pressed() {
	if (scan_requested) {
		return;
	}
	EditorFileSystem *filesystem = EditorFileSystem::get_singleton();
	if (!filesystem) {
		status->set_text(TTR("Godot FileSystem is unavailable."));
		return;
	}
	scan_requested = true;
	if (filesystem->is_scanning()) {
		scan_started = false;
		status->set_text(TTR("Waiting for the Godot FileSystem scan..."));
		scan_poll_timer->start();
		return;
	}
	status->set_text(TTR("Scanning project UIDs..."));
	filesystem->scan();
	scan_started = true;
	_scan_poll();
}

void TagFileSystemDock::_scan_poll() {
	if (!scan_requested) {
		return;
	}
	EditorFileSystem *filesystem = EditorFileSystem::get_singleton();
	if (!filesystem) {
		scan_requested = false;
		scan_started = false;
		pending_new_file_count = 0;
		status->set_text(TTR("Godot FileSystem is unavailable."));
		return;
	}
	if (filesystem->is_scanning()) {
		scan_poll_timer->start();
		return;
	}
	if (!scan_started) {
		status->set_text(TTR("Scanning project UIDs..."));
		filesystem->scan();
		scan_started = true;
		if (filesystem->is_scanning()) {
			scan_poll_timer->start();
			return;
		}
	}
	Vector<TagFileSystemFile> project_files;
	if (!database || !database->collect_project_files(project_files)) {
		scan_requested = false;
		scan_started = false;
		pending_new_file_count = 0;
		status->set_text(TTR("Godot FileSystem scan did not produce a file tree."));
		return;
	}
	Vector<TagFileSystemFile> new_files;
	if (!database->get_untracked_files(project_files, new_files)) {
		scan_requested = false;
		scan_started = false;
		pending_new_file_count = 0;
		status->set_text(TTR("Could not inspect the database cache. Check the Godot output."));
		return;
	}
	pending_new_file_count = new_files.size();
	if (!new_files.is_empty() && new_file_tag_policy == NEW_FILE_TAG_POLICY_ASK) {
		new_file_prompt_label->set_text(vformat(TTR("%d new files are not recorded. Create directory tags and add these files to the database?"), new_files.size()));
		new_file_prompt_label->set_size(Size2(480, 1));
		const Size2 label_minimum_size = new_file_prompt_label->get_minimum_size();
		new_file_prompt_label->set_custom_minimum_size(Size2(480, label_minimum_size.y));
		remember_new_file_policy->set_pressed(false);
		status->set_text(TTR("Waiting for the new-file decision."));
		const Size2 dialog_minimum_size = new_file_dialog->get_contents_minimum_size();
		const Size2i popup_size(int(Math::ceil(dialog_minimum_size.x)), int(Math::ceil(dialog_minimum_size.y)));
		new_file_dialog->popup_centered(popup_size);
		return;
	}
	_finish_scan(new_file_tag_policy != NEW_FILE_TAG_POLICY_SKIP);
}

void TagFileSystemDock::_finish_scan(bool p_include_new_files) {
	scan_requested = false;
	scan_started = false;
	Vector<TagFileSystemFile> project_files;
	if (!database || !database->collect_project_files(project_files) || !database->scan_create(project_files, p_include_new_files)) {
		pending_new_file_count = 0;
		status->set_text(TTR("UID synchronization failed. Check the Godot output."));
		return;
	}
	const int skipped_file_count = p_include_new_files ? 0 : pending_new_file_count;
	pending_new_file_count = 0;
	_refresh_view();
	status->set_text(skipped_file_count > 0 ? vformat(TTR("Project UIDs synchronized; skipped %d new files."), skipped_file_count) : TTR("Project UIDs synchronized."));
}

void TagFileSystemDock::_settings_pressed() {
	new_file_policy_option->select(int(new_file_tag_policy));
	settings_dialog->popup_centered(Size2i(460, 220));
}

void TagFileSystemDock::_new_file_policy_selected(int p_index) {
	if (p_index < NEW_FILE_TAG_POLICY_ASK || p_index > NEW_FILE_TAG_POLICY_SKIP) {
		return;
	}
	new_file_tag_policy = NewFileTagPolicy(p_index);
	EditorSettings *editor_settings = EditorSettings::get_singleton();
	if (editor_settings) {
		editor_settings->set_project_metadata("tfs", "new_file_tag_policy", int(new_file_tag_policy));
		editor_settings->save_project_metadata();
	}
}

void TagFileSystemDock::_clear_cache_requested() {
	settings_dialog->hide();
	clear_cache_dialog->popup_centered();
}

void TagFileSystemDock::_clear_cache_confirmed() {
	if (!database || !database->clear_cache()) {
		status->set_text(TTR("Could not clear the database cache. Check the Godot output."));
		return;
	}
	selected_tag_ids.clear();
	enabled_tag_ids.clear();
	selected_extensions.clear();
	enabled_extensions.clear();
	_refresh_view();
	status->set_text(TTR("Database cache cleared."));
}

void TagFileSystemDock::_new_files_create_confirmed() {
	_apply_new_file_decision(true);
}

void TagFileSystemDock::_new_files_skip_confirmed() {
	_apply_new_file_decision(false);
}

void TagFileSystemDock::_apply_new_file_decision(bool p_include_new_files) {
	new_file_dialog->hide();
	if (remember_new_file_policy->is_pressed()) {
		new_file_tag_policy = p_include_new_files ? NEW_FILE_TAG_POLICY_CREATE : NEW_FILE_TAG_POLICY_SKIP;
		new_file_policy_option->select(int(new_file_tag_policy));
		EditorSettings *editor_settings = EditorSettings::get_singleton();
		if (editor_settings) {
			editor_settings->set_project_metadata("tfs", "new_file_tag_policy", int(new_file_tag_policy));
			editor_settings->save_project_metadata();
		}
	}
	_finish_scan(p_include_new_files);
}

void TagFileSystemDock::_search_changed(const String &p_text) {
	_refresh_view();
}

void TagFileSystemDock::_search_submitted(const String &p_text) {
	if (!database || !database->is_valid()) {
		return;
	}
	const String name = p_text.strip_edges();
	if (name.is_empty()) {
		return;
	}

	int64_t matching_tag_id = 0;
	String matching_tag_name;
	for (const TagFileSystemTag &tag : database->get_tags()) {
		if (tag.name.to_lower() == name.to_lower()) {
			matching_tag_id = tag.id;
			matching_tag_name = tag.name;
			break;
		}
	}
	if (matching_tag_id != 0) {
		if (!selected_tag_ids.has(matching_tag_id)) {
			selected_tag_ids.push_back(matching_tag_id);
		}
		if (!enabled_tag_ids.has(matching_tag_id)) {
			enabled_tag_ids.push_back(matching_tag_id);
		}
		search->clear();
		_refresh_view();
		status->set_text(vformat(TTR("Added tag \"%s\" to the filters."), matching_tag_name));
		return;
	}

	pending_tag_name = name;
	tag_create_dialog->set_text(vformat(TTR("Tag \"%s\" does not exist. Create it?"), pending_tag_name));
	tag_create_dialog->popup_centered();
}

void TagFileSystemDock::_create_tag_confirmed() {
	if (!database || !database->is_valid() || pending_tag_name.is_empty()) {
		return;
	}
	const String tag_name = pending_tag_name;
	pending_tag_name = String();
	if (!database->add_tag(tag_name)) {
		status->set_text(TTR("Could not add tag. Check the Godot output."));
		return;
	}
	int64_t new_tag_id = 0;
	for (const TagFileSystemTag &tag : database->get_tags()) {
		if (tag.name == tag_name) {
			new_tag_id = tag.id;
			break;
		}
	}
	if (new_tag_id != 0) {
		selected_tag_ids.push_back(new_tag_id);
		enabled_tag_ids.push_back(new_tag_id);
	}
	search->clear();
	_refresh_view();
	status->set_text(vformat(TTR("Created tag \"%s\" and added it to the filters."), tag_name));
}

void TagFileSystemDock::_tag_branch_toggled(bool p_expanded) {
	tag_library_scroll->set_visible(p_expanded);
	_set_branch_button_expanded(tag_branch_button, p_expanded);
	queue_sort();
}

void TagFileSystemDock::_extension_branch_toggled(bool p_expanded) {
	extension_library_scroll->set_visible(p_expanded);
	_set_branch_button_expanded(extension_branch_button, p_expanded);
	queue_sort();
}

void TagFileSystemDock::_active_tag_pressed(int64_t p_tag_id) {
	if (enabled_tag_ids.has(p_tag_id)) {
		enabled_tag_ids.erase(p_tag_id);
	} else {
		enabled_tag_ids.push_back(p_tag_id);
	}
	_refresh_view();
}

void TagFileSystemDock::_active_extension_pressed(const String &p_extension) {
	if (enabled_extensions.has(p_extension)) {
		enabled_extensions.erase(p_extension);
	} else {
		enabled_extensions.push_back(p_extension);
	}
	_refresh_view();
}

void TagFileSystemDock::_active_tag_gui_input(const Ref<InputEvent> &p_event, int64_t p_tag_id) {
	const InputEventMouseButton *mouse_button = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse_button || !mouse_button->is_pressed() || mouse_button->get_button_index() != MouseButton::RIGHT) {
		return;
	}
	selected_tag_ids.erase(p_tag_id);
	enabled_tag_ids.erase(p_tag_id);
	_refresh_view();
	get_viewport()->set_input_as_handled();
}

void TagFileSystemDock::_active_tags_bulk_pressed() {
	bool has_enabled_active_tags = false;
	for (int64_t tag_id : selected_tag_ids) {
		if (enabled_tag_ids.has(tag_id)) {
			has_enabled_active_tags = true;
			break;
		}
	}
	enabled_tag_ids.clear();
	if (!has_enabled_active_tags) {
		for (int64_t tag_id : selected_tag_ids) {
			enabled_tag_ids.push_back(tag_id);
		}
	}
	_refresh_view();
}

void TagFileSystemDock::_active_tags_bulk_gui_input(const Ref<InputEvent> &p_event) {
	const InputEventMouseButton *mouse_button = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse_button || !mouse_button->is_pressed() || mouse_button->get_button_index() != MouseButton::RIGHT) {
		return;
	}
	selected_tag_ids.clear();
	enabled_tag_ids.clear();
	_refresh_view();
	get_viewport()->set_input_as_handled();
}

void TagFileSystemDock::_active_extension_gui_input(const Ref<InputEvent> &p_event, const String &p_extension) {
	const InputEventMouseButton *mouse_button = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse_button || !mouse_button->is_pressed() || mouse_button->get_button_index() != MouseButton::RIGHT) {
		return;
	}
	selected_extensions.erase(p_extension);
	enabled_extensions.erase(p_extension);
	_refresh_view();
	get_viewport()->set_input_as_handled();
}

void TagFileSystemDock::_active_extensions_bulk_pressed() {
	bool has_enabled_active_extensions = false;
	for (const String &extension : selected_extensions) {
		if (enabled_extensions.has(extension)) {
			has_enabled_active_extensions = true;
			break;
		}
	}
	enabled_extensions.clear();
	if (!has_enabled_active_extensions) {
		for (const String &extension : selected_extensions) {
			enabled_extensions.push_back(extension);
		}
	}
	_refresh_view();
}

void TagFileSystemDock::_active_extensions_bulk_gui_input(const Ref<InputEvent> &p_event) {
	const InputEventMouseButton *mouse_button = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse_button || !mouse_button->is_pressed() || mouse_button->get_button_index() != MouseButton::RIGHT) {
		return;
	}
	selected_extensions.clear();
	enabled_extensions.clear();
	_refresh_view();
	get_viewport()->set_input_as_handled();
}

void TagFileSystemDock::_library_tag_pressed(int64_t p_tag_id) {
	bool changed = false;
	if (!selected_tag_ids.has(p_tag_id)) {
		selected_tag_ids.push_back(p_tag_id);
		changed = true;
	}
	if (!enabled_tag_ids.has(p_tag_id)) {
		enabled_tag_ids.push_back(p_tag_id);
		changed = true;
	}
	if (changed) {
		_refresh_view();
	}
}

void TagFileSystemDock::_library_extension_pressed(const String &p_extension) {
	bool changed = false;
	if (!selected_extensions.has(p_extension)) {
		selected_extensions.push_back(p_extension);
		changed = true;
	}
	if (!enabled_extensions.has(p_extension)) {
		enabled_extensions.push_back(p_extension);
		changed = true;
	}
	if (changed) {
		_refresh_view();
	}
}

void TagFileSystemDock::_tag_chip_gui_input(const Ref<InputEvent> &p_event, int64_t p_tag_id) {
	const InputEventMouseButton *mouse_button = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse_button || !mouse_button->is_pressed() || mouse_button->get_button_index() != MouseButton::RIGHT) {
		return;
	}
	_open_tag_settings(p_tag_id);
	get_viewport()->set_input_as_handled();
}

void TagFileSystemDock::_file_activated(int p_index) {
	if (p_index < 0 || p_index >= file_paths.size()) {
		return;
	}
	FileSystemDock *filesystem_dock = FileSystemDock::get_singleton();
	if (filesystem_dock) {
		filesystem_dock->navigate_to_path(file_paths[p_index]);
	}
}

void TagFileSystemDock::_file_item_clicked(int p_index, const Vector2 &, int p_button) {
	if (p_button != static_cast<int>(MouseButton::RIGHT) || p_index < 0 || p_index >= files->get_item_count()) {
		return;
	}
	if (!files->is_selected(p_index)) {
		files->deselect_all();
		files->select(p_index, true);
	}
	_open_file_tag_dialog();
}

void TagFileSystemDock::_open_file_tag_dialog() {
	if (!database || !database->is_valid()) {
		return;
	}
	file_tag_target_uids.clear();
	for (int selected_index : files->get_selected_items()) {
		file_tag_target_uids.push_back(static_cast<ResourceUID::ID>(int64_t(files->get_item_metadata(selected_index))));
	}
	if (file_tag_target_uids.is_empty()) {
		return;
	}

	existing_file_tag_ids.clear();
	for (ResourceUID::ID uid : file_tag_target_uids) {
		for (int64_t tag_id : database->get_file_tag_ids(uid)) {
			if (!existing_file_tag_ids.has(tag_id)) {
				existing_file_tag_ids.push_back(tag_id);
			}
		}
	}
	pending_add_tag_ids.clear();
	pending_remove_tag_ids.clear();
	available_tag_search->clear();
	file_tag_dialog->set_title(vformat(TTR("Edit Tags for %d Files"), file_tag_target_uids.size()));
	_refresh_file_tag_lists(String());
	file_tag_dialog->popup_centered();
}

void TagFileSystemDock::_refresh_file_tag_lists(const String &p_search) {
	if (!database || !file_tag_dialog) {
		return;
	}
	assigned_tag_list->clear();
	available_tag_list->clear();
	const String search_text = p_search.strip_edges().to_lower();
	for (const TagFileSystemTag &tag : database->get_tags()) {
		const bool is_assigned = (existing_file_tag_ids.has(tag.id) && !pending_remove_tag_ids.has(tag.id)) || pending_add_tag_ids.has(tag.id);
		if (is_assigned) {
			const int index = assigned_tag_list->add_item(tag.name);
			assigned_tag_list->set_item_metadata(index, tag.id);
			continue;
		}
		if (search_text.is_empty() || tag.name.to_lower().contains(search_text)) {
			const int index = available_tag_list->add_item(tag.name);
			available_tag_list->set_item_metadata(index, tag.id);
		}
	}
}

void TagFileSystemDock::_available_tag_clicked(int p_index, const Vector2 &, int p_button) {
	if (p_button != static_cast<int>(MouseButton::LEFT) || p_index < 0 || p_index >= available_tag_list->get_item_count()) {
		return;
	}
	const int64_t tag_id = int64_t(available_tag_list->get_item_metadata(p_index));
	if (existing_file_tag_ids.has(tag_id)) {
		for (int i = 0; i < pending_remove_tag_ids.size(); i++) {
			if (pending_remove_tag_ids[i] == tag_id) {
				pending_remove_tag_ids.remove_at(i);
				break;
			}
		}
	} else if (!pending_add_tag_ids.has(tag_id)) {
		pending_add_tag_ids.push_back(tag_id);
	}
	_refresh_file_tag_lists(available_tag_search->get_text());
}

void TagFileSystemDock::_assigned_tag_clicked(int p_index, const Vector2 &, int p_button) {
	if (p_button != static_cast<int>(MouseButton::LEFT) || p_index < 0 || p_index >= assigned_tag_list->get_item_count()) {
		return;
	}
	const int64_t tag_id = int64_t(assigned_tag_list->get_item_metadata(p_index));
	if (pending_add_tag_ids.has(tag_id)) {
		for (int i = 0; i < pending_add_tag_ids.size(); i++) {
			if (pending_add_tag_ids[i] == tag_id) {
				pending_add_tag_ids.remove_at(i);
				break;
			}
		}
	} else if (existing_file_tag_ids.has(tag_id) && !pending_remove_tag_ids.has(tag_id)) {
		pending_remove_tag_ids.push_back(tag_id);
	}
	_refresh_file_tag_lists(available_tag_search->get_text());
}

void TagFileSystemDock::_apply_file_tag_changes() {
	if (!database) {
		return;
	}
	if (!database->update_file_tags(file_tag_target_uids, pending_add_tag_ids, pending_remove_tag_ids)) {
		status->set_text(TTR("Could not update tags. Check the Godot output."));
		return;
	}
	file_tag_dialog->hide();
	_refresh_view();
	status->set_text(vformat(TTR("Tags updated for %d files."), file_tag_target_uids.size()));
}

void TagFileSystemDock::_open_tag_settings(int64_t p_tag_id) {
	if (!database) {
		return;
	}
	for (const TagFileSystemTag &tag : database->get_tags()) {
		if (tag.id == p_tag_id) {
			editing_tag_id = tag.id;
			tag_preview->set_text(tag.name);
			tag_color->set_pick_color(tag.color);
			_tag_color_changed(tag.color);
			tag_priority->set_value(tag.priority);
			tag_settings_dialog->popup_centered(Size2i(440, 280));
			return;
		}
	}
}

void TagFileSystemDock::_save_tag_settings() {
	if (!database || editing_tag_id == 0) {
		return;
	}
	if (!database->update_tag(editing_tag_id, tag_color->get_pick_color(), int(tag_priority->get_value()))) {
		status->set_text(TTR("Could not save: priority must be unique."));
		return;
	}
	tag_settings_dialog->hide();
	_refresh_view();
	status->set_text(TTR("Tag settings saved."));
}

void TagFileSystemDock::_tag_color_changed(const Color &p_color) {
	if (tag_preview) {
		_set_tag_chip_color(tag_preview, p_color);
	}
}

void TagFileSystemDock::_tag_settings_custom_action(const String &p_action) {
	if (p_action != "delete_tag" || editing_tag_id == 0) {
		return;
	}
	deleting_tag_id = editing_tag_id;
	tag_settings_dialog->hide();
	tag_delete_dialog->popup_centered();
}

void TagFileSystemDock::_delete_tag_canceled() {
	deleting_tag_id = 0;
	if (editing_tag_id != 0) {
		callable_mp(this, &TagFileSystemDock::_restore_tag_settings).call_deferred();
	}
}

void TagFileSystemDock::_restore_tag_settings() {
	if (!database || editing_tag_id == 0) {
		return;
	}
	for (const TagFileSystemTag &tag : database->get_tags()) {
		if (tag.id == editing_tag_id) {
			tag_settings_dialog->popup_centered(Size2i(440, 280));
			return;
		}
	}
}

void TagFileSystemDock::_delete_tag_confirmed() {
	if (!database || deleting_tag_id == 0) {
		return;
	}
	if (!database->remove_tag(deleting_tag_id)) {
		status->set_text(TTR("Could not delete the tag. Check the Godot output."));
		return;
	}
	selected_tag_ids.erase(deleting_tag_id);
	enabled_tag_ids.erase(deleting_tag_id);
	deleting_tag_id = 0;
	editing_tag_id = 0;
	tag_settings_dialog->hide();
	_refresh_view();
	status->set_text(TTR("Tag deleted and removed from linked files."));
}
