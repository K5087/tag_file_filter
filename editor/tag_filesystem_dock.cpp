#include "tag_filesystem_dock.h"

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
#include "editor/themes/editor_scale.h"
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
	button->set_custom_minimum_size(Size2{ 30, 30 });
	button->set_v_size_flags(Control::SIZE_SHRINK_CENTER);
	button->set_ignore_texture_size(true);
	button->set_stretch_mode(TextureButton::STRETCH_SCALE);
	return button;
}

static void _add_tag_action_right_padding(HBoxContainer *p_row) {
	Control *right_padding = memnew(Control);
	right_padding->set_custom_minimum_size(Size2(5, 0));
	p_row->add_child(right_padding);
}

static void _set_file_tile_size(ItemList *p_list, int p_icon_size) {
	p_list->set_fixed_icon_size(Size2i(p_icon_size, p_icon_size));
	p_list->set_fixed_column_width(p_icon_size * 2 + 20);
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
	const StringName file_type = filesystem ? filesystem->get_file_type(p_path) : String();
	if (!file_type.is_empty() && p_owner->has_theme_icon(file_type, SNAME("EditorIcons"))) {
		return p_owner->get_editor_theme_icon(file_type);
	}
	return p_owner->get_editor_theme_icon(SNAME("File"));
}

TagFileSystemDock::TagFileSystemDock() {
	set_title(TTR("Tag File Filter"));
	// Keep the original layout key so renamed or translated titles reuse the saved dock height.
	set_layout_key("Tag File System");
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
	search->set_clear_button_enabled(true);
	search->connect("text_changed", callable_mp(this, &TagFileSystemDock::_search_changed));
	search->connect("text_submitted", callable_mp(this, &TagFileSystemDock::_search_submitted));
	toolbar->add_child(search);
	// Debounce file searches so typing only rebuilds the list after a 150 ms pause.
	search_debounce_timer = memnew(Timer);
	search_debounce_timer->set_one_shot(true);
	search_debounce_timer->set_wait_time(0.15);
	search_debounce_timer->connect("timeout", callable_mp(this, &TagFileSystemDock::_refresh_files));
	add_child(search_debounce_timer);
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
	main_column->add_child(active_tags_row);
	ScrollContainer *active_tags_scroll = memnew(ScrollContainer);
	active_tags_scroll->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	active_tags_scroll->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_AUTO);
	active_tags_scroll->set_vertical_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
	active_tags_row->add_child(active_tags_scroll);
	active_tags = memnew(HBoxContainer);
	active_tags->set_v_size_flags(Control::SIZE_SHRINK_CENTER);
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
	files->set_max_text_lines(1);
	files->connect("item_activated", callable_mp(this, &TagFileSystemDock::_file_activated));
	files->connect("item_clicked", callable_mp(this, &TagFileSystemDock::_file_item_clicked));
	files->connect("gui_input", callable_mp(this, &TagFileSystemDock::_file_list_gui_input));
	main_column->add_child(files);
	main_column->add_child(memnew(HSeparator));

	HBoxContainer *active_extensions_row = memnew(HBoxContainer);
	active_extensions_row->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	main_column->add_child(active_extensions_row);
	ScrollContainer *active_extensions_scroll = memnew(ScrollContainer);
	active_extensions_scroll->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	active_extensions_scroll->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_AUTO);
	active_extensions_scroll->set_vertical_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
	active_extensions_row->add_child(active_extensions_scroll);
	active_extensions = memnew(HBoxContainer);
	active_extensions->set_v_size_flags(Control::SIZE_SHRINK_CENTER);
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
	// Existing projects may not have a dock layout section on the first launch.
	const Variant legacy_offset = EditorSettings::get_singleton()->get_project_metadata("tfs", "content_split_offset", -800);
	content_split->set_split_offset(legacy_offset.get_type() == Variant::INT ? int(legacy_offset) : -800);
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
	new_file_policy_option->add_item(TTR("Ask on each scan"), TagConfig::ASK);
	new_file_policy_option->add_item(TTR("Create directory tags and record files"), TagConfig::CREATE);
	new_file_policy_option->add_item(TTR("Skip new files"), TagConfig::SKIP);
	new_file_policy_option->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	new_file_policy_option->connect("item_selected", callable_mp(this, &TagFileSystemDock::_new_file_policy_selected));
	new_file_settings_box->add_child(new_file_policy_option);
	Button *clear_cache_button = memnew(Button);
	clear_cache_button->set_text(TTR("Clear Database Cache"));
	clear_cache_button->connect("pressed", callable_mp(this, &TagFileSystemDock::_clear_cache_requested));
	new_file_settings_box->add_child(clear_cache_button);

	auto make_confirmation = [this](const String &p_title, const String &p_ok, const String &p_cancel = String()) {
		ConfirmationDialog *dialog = memnew(ConfirmationDialog);
		dialog->set_title(p_title);
		dialog->set_ok_button_text(p_ok);
		dialog->set_cancel_button_text(p_cancel.is_empty() ? TTR("Cancel") : p_cancel);
		add_child(dialog);
		return dialog;
	};

	clear_cache_dialog = make_confirmation(TTR("Clear Database Cache"), TTR("Clear Cache"));
	clear_cache_dialog->set_text(TTR("This clears cached file and tag records. Project files are not deleted."));
	clear_cache_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_clear_cache_confirmed));

	new_file_dialog = make_confirmation(TTR("New Files Found"), TTR("Create Tags and Record"), TTR("Skip New Files"));
	new_file_dialog->set_hide_on_ok(false);
	new_file_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_new_files_create_confirmed));
	new_file_dialog->connect("canceled", callable_mp(this, &TagFileSystemDock::_new_files_skip_confirmed));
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

	tag_settings_dialog = make_confirmation(TTR("Tag Settings"), TTR("Save"));
	tag_settings_dialog->set_hide_on_ok(false);
	tag_settings_dialog->add_button(TTR("Delete Tag"), true, "delete_tag");
	tag_settings_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_save_tag_settings));
	tag_settings_dialog->connect("custom_action", callable_mp(this, &TagFileSystemDock::_tag_settings_custom_action));
	VBoxContainer *settings_box = memnew(VBoxContainer);
	settings_box->set_custom_minimum_size(Size2(380, 135) * EDSCALE);
	tag_settings_dialog->add_child(settings_box);
	Label *color_label = memnew(Label);
	color_label->set_text(TTR("Color"));
	settings_box->add_child(color_label);
	HBoxContainer *color_row = memnew(HBoxContainer);
	color_row->add_theme_constant_override("separation", 8);
	settings_box->add_child(color_row);
	tag_preview = _make_tag_chip(TTR("Tag"), Color(0.42, 0.65, 0.95));
	tag_preview->set_h_size_flags(Control::SIZE_EXPAND);
	tag_preview->set_tooltip_text(TTR("Double-click to rename this tag."));
	tag_preview->connect("gui_input", callable_mp(this, &TagFileSystemDock::_tag_preview_gui_input));
	color_row->add_child(tag_preview);
	tag_name_edit = memnew(LineEdit);
	tag_name_edit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	tag_name_edit->set_keep_editing_on_text_submit(true);
	tag_name_edit->connect("gui_input", callable_mp(this, &TagFileSystemDock::_tag_name_gui_input));
	tag_name_edit->connect("text_submitted", callable_mp(this, &TagFileSystemDock::_finish_tag_rename).unbind(1));
	tag_name_edit->connect("focus_exited", callable_mp(this, &TagFileSystemDock::_finish_tag_rename));
	tag_name_edit->hide();
	color_row->add_child(tag_name_edit);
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
	// Keep this row in the layout so the first message wraps at the dialog width.
	tag_settings_error = memnew(Label);
	tag_settings_error->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
	settings_box->add_child(tag_settings_error);

	tag_delete_dialog = make_confirmation(TTR("Delete Tag"), TTR("Delete Tag"));
	tag_delete_dialog->set_text(TTR("Delete this tag and remove it from all files?"));
	tag_delete_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_delete_tag_confirmed));
	tag_delete_dialog->connect("canceled", callable_mp(this, &TagFileSystemDock::_delete_tag_canceled));

	tag_create_dialog = make_confirmation(TTR("Create Tag"), TTR("Create"));
	tag_create_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_create_tag_confirmed));

	file_tag_dialog = make_confirmation(TTR("Edit Tags for Selected Files"), TTR("Apply"));
	file_tag_dialog->set_hide_on_ok(false);
	file_tag_dialog->connect("confirmed", callable_mp(this, &TagFileSystemDock::_apply_file_tag_changes));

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

	file_size_preview = memnew(ItemList);
	file_size_preview->set_mouse_filter(Control::MOUSE_FILTER_IGNORE);
	file_size_preview->set_z_index(10);
	file_size_preview->set_select_mode(ItemList::SELECT_SINGLE);
	file_size_preview->set_icon_mode(ItemList::ICON_MODE_TOP);
	file_size_preview->set_max_columns(1);
	file_size_preview->set_max_text_lines(1);
	file_size_preview->set_auto_width(true);
	file_size_preview->set_auto_height(true);
	file_size_preview->set_visible(false);
	files->add_child(file_size_preview);
	files->connect("resized", callable_mp(this, &TagFileSystemDock::_center_file_size_preview));

	set_process_input(true);
}

TagFileSystemDock::~TagFileSystemDock() {
	memdelete(database);
}

static void _update_bulk_button(TextureButton *p_button, int p_selected, int p_enabled) {
	const char *icon = p_enabled == 0 ? "GuiUnchecked" : (p_enabled == p_selected ? "GuiChecked" : "GuiIndeterminate");
	p_button->set_texture_normal(p_button->get_editor_theme_icon(icon));
	p_button->set_disabled(p_selected == 0);
}

bool TagFileSystemDock::_refresh_view() {
	if (!_refresh_tag_library() || !_refresh_extension_library()) {
		return false;
	}
	_refresh_active_tags();
	_refresh_active_extensions();
	return _refresh_files();
}

void TagFileSystemDock::_refresh_active_tags() {
	_update_bulk_button(active_tags_bulk_button, selected_tag_ids.size(), enabled_tag_ids.size());

	_clear_chip_container(active_tags);
	for (const TagFileSystemTag &tag : tags) {
		if (selected_tag_ids.has(tag.id)) {
			const bool enabled = enabled_tag_ids.has(tag.id);
			Button *chip = _make_tag_chip(tag.name, enabled ? tag.color : tag.color.darkened(0.55));
			chip->set_v_size_flags(Control::SIZE_SHRINK_CENTER);
			chip->set_toggle_mode(true);
			chip->set_pressed(enabled);
			chip->connect("pressed", callable_mp(this, &TagFileSystemDock::_active_tag_pressed).bind(tag.id, chip, tag.color));
			chip->connect("gui_input", callable_mp(this, &TagFileSystemDock::_active_tag_gui_input).bind(tag.id));
			active_tags->add_child(chip);
		}
	}
}

static Color _extension_chip_color(bool p_enabled) {
	return p_enabled ? Color(0.24, 0.29, 0.36) : Color(0.13, 0.15, 0.18);
}

void TagFileSystemDock::_refresh_active_extensions() {
	_update_bulk_button(active_extensions_bulk_button, selected_extensions.size(), enabled_extensions.size());
	_clear_chip_container(active_extensions);
	for (const String &extension : selected_extensions) {
		const bool enabled = enabled_extensions.has(extension);
		Button *chip = _make_tag_chip("." + extension, _extension_chip_color(enabled));
		chip->set_v_size_flags(Control::SIZE_SHRINK_CENTER);
		chip->set_toggle_mode(true);
		chip->set_pressed(enabled);
		chip->connect("pressed", callable_mp(this, &TagFileSystemDock::_active_extension_pressed).bind(extension, chip));
		chip->connect("gui_input", callable_mp(this, &TagFileSystemDock::_active_extension_gui_input).bind(extension));
		active_extensions->add_child(chip);
	}
}

bool TagFileSystemDock::_refresh_tag_library() {
	if (!database->get_tags(tags)) {
		status->set_text(TTR("Could not load tags. Check the Godot output."));
		return false;
	}
	if (!filters_restored) {
		_restore_filter_state();
		filters_restored = true;
	}
	const String query = search->get_text().strip_edges();
	_clear_chip_container(tag_library);
	for (const TagFileSystemTag &tag : tags) {
		Button *chip = _make_tag_chip(tag.name, tag.color);
		chip->connect("pressed", callable_mp(this, &TagFileSystemDock::_library_tag_pressed).bind(tag.id));
		chip->connect("gui_input", callable_mp(this, &TagFileSystemDock::_tag_chip_gui_input).bind(tag.id));
		chip->set_visible(query.is_empty() || tag.name.contains(query));
		tag_library->add_child(chip);
	}
	return true;
}

bool TagFileSystemDock::_refresh_extension_library() {
	Vector<String> extensions;
	if (!database->get_extensions(extensions)) {
		status->set_text(TTR("Could not load extensions. Check the Godot output."));
		return false;
	}
	for (int i = selected_extensions.size() - 1; i >= 0; --i) {
		if (!extensions.has(selected_extensions[i])) {
			enabled_extensions.erase(selected_extensions[i]);
			selected_extensions.remove_at(i);
		}
	}
	const String query = search->get_text().strip_edges();
	_clear_chip_container(extension_library);
	for (const String &extension : extensions) {
		Button *chip = _make_tag_chip("." + extension, _extension_chip_color(true));
		chip->connect("pressed", callable_mp(this, &TagFileSystemDock::_library_extension_pressed).bind(extension));
		chip->set_visible(query.is_empty() || extension.containsn(query));
		extension_library->add_child(chip);
	}
	return true;
}

bool TagFileSystemDock::_refresh_files() {
	search_debounce_timer->stop();
	Vector<TagFileSystemFile> file_entries;
	if (!database->get_files(search->get_text(), enabled_tag_ids, enabled_extensions, file_entries)) {
		status->set_text(TTR("Could not load files. Check the Godot output."));
		return false;
	}
	HashSet<int64_t> previously_selected_uids;
	for (int selected_index : files->get_selected_items()) {
		previously_selected_uids.insert(int64_t(files->get_item_metadata(selected_index)));
	}
	files->clear();
	file_paths.clear();
	for (const TagFileSystemFile &file : file_entries) {
		const int index = files->add_item(file.path.get_file(), _get_file_tile_icon(this, file.path), true);
		file_paths.push_back(file.path);
		files->set_item_metadata(index, file.uid);
		files->set_item_tooltip(index, vformat(TTR("%s\nUID: %s"), file.path, ResourceUID::get_singleton()->id_to_text(file.uid)));
		if (previously_selected_uids.has(file.uid)) {
			files->select(index, false);
		}
	}
	status->set_text(vformat(TTR("Showing %d UID files"), file_entries.size()));
	return true;
}

void TagFileSystemDock::_file_list_gui_input(const Ref<InputEvent> &p_event) {
	const InputEventMouseButton *mouse_button = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse_button || !mouse_button->is_pressed() || !mouse_button->is_ctrl_pressed()) {
		return;
	}
	int step = 0;
	if (mouse_button->get_button_index() == MouseButton::WHEEL_UP) {
		step = 8;
	} else if (mouse_button->get_button_index() == MouseButton::WHEEL_DOWN) {
		step = -8;
	} else {
		return;
	}

	const int size = file_size_preview->is_visible() ? file_size_preview->get_fixed_icon_size().x : config.get_file_icon_size();
	_update_file_size_preview(CLAMP(size + step, TagConfig::MIN_FILE_ICON_SIZE, TagConfig::MAX_FILE_ICON_SIZE));
	files->accept_event();
}

void TagFileSystemDock::input(const Ref<InputEvent> &p_event) {
	if (!file_size_preview->is_visible()) {
		return;
	}
	const InputEventKey *key = Object::cast_to<InputEventKey>(p_event.ptr());
	if (!key || key->is_echo()) {
		return;
	}
	if (key->is_pressed() && key->get_keycode() == Key::ESCAPE) {
		file_size_preview->hide();
		get_viewport()->set_input_as_handled();
	} else if (!key->is_pressed() && key->get_keycode() == Key::CTRL) {
		const int size = file_size_preview->get_fixed_icon_size().x;
		file_size_preview->hide();
		if (size != config.get_file_icon_size()) {
			config.set_file_icon_size(size);
			_set_file_tile_size(files, size);
		}
	}
}

void TagFileSystemDock::_update_file_size_preview(int p_size) {
	file_size_preview->clear();
	int item_index = files->get_item_at_position(files->get_local_mouse_position(), false);
	if (item_index < 0 && files->get_item_count() > 0) {
		item_index = 0;
	}
	const String text = item_index >= 0 ? files->get_item_text(item_index) : TTR("File");
	const Ref<Texture2D> icon = item_index >= 0 ? files->get_item_icon(item_index) : get_editor_theme_icon(SNAME("File"));
	_set_file_tile_size(file_size_preview, p_size);
	file_size_preview->add_item(text, icon, false);
	file_size_preview->set_item_custom_bg_color(0, Color(0.35, 0.35, 0.35, 0.78));
	file_size_preview->force_update_list_size();
	file_size_preview->update_minimum_size();
	file_size_preview->set_size(file_size_preview->get_combined_minimum_size());
	file_size_preview->show();
	_center_file_size_preview();
}

void TagFileSystemDock::_center_file_size_preview() {
	if (file_size_preview->is_visible()) {
		file_size_preview->set_position((files->get_size() - file_size_preview->get_size()) / 2.0);
	}
}

void TagFileSystemDock::_refresh_file_icons(bool) {
	for (int i = 0; i < file_paths.size(); i++) {
		files->set_item_icon(i, _get_file_tile_icon(this, file_paths[i]));
	}
}

void TagFileSystemDock::_apply_default_bottom_height() {
	if (!is_visible_in_tree() || !get_parent()->is_class("EditorBottomPanel")) {
		return;
	}
	// Godot applies the active tab's saved offset before this deferred call.
	SplitContainer *split = Object::cast_to<SplitContainer>(get_parent()->get_parent());
	if (split && split->get_split_offset() == 0) {
		split->set_split_offset(-int(400 * EDSCALE));
	}
}

void TagFileSystemDock::_update_filter_theme() {
	tag_settings_error->add_theme_color_override("font_color", get_theme_color("error_color", "Editor"));
	const Size2 row_minimum(0, tag_preview->get_combined_minimum_size().y);
	active_tags->set_custom_minimum_size(row_minimum);
	active_extensions->set_custom_minimum_size(row_minimum);
	_set_branch_button_expanded(tag_branch_button, tag_branch_button->is_pressed());
	_set_branch_button_expanded(extension_branch_button, extension_branch_button->is_pressed());
}

void TagFileSystemDock::_capture_filter_state() {
	if (!filters_restored) {
		return;
	}
	TagConfig::Filters filters;
	for (const TagFileSystemTag &tag : tags) {
		if (selected_tag_ids.has(tag.id)) {
			filters.selected_tag_names.push_back(tag.name);
		}
		if (enabled_tag_ids.has(tag.id)) {
			filters.enabled_tag_names.push_back(tag.name);
		}
	}
	for (const String &extension : selected_extensions) {
		filters.selected_extensions.push_back(extension);
	}
	for (const String &extension : enabled_extensions) {
		filters.enabled_extensions.push_back(extension);
	}
	config.filters = filters;
}

void TagFileSystemDock::save_layout_to_config(Ref<ConfigFile> &p_config, const String &p_section) const {
	p_config->set_value(p_section, "content_split_offset", content_split->get_split_offset());
}

void TagFileSystemDock::load_layout_from_config(const Ref<ConfigFile> &p_config, const String &p_section) {
	const Variant stored_split_offset = p_config->get_value(p_section, "content_split_offset", content_split->get_split_offset());
	if (stored_split_offset.get_type() == Variant::INT) {
		content_split->set_split_offset(int(stored_split_offset));
	}
}

void TagFileSystemDock::_restore_filter_state() {
	const TagConfig::Filters &filters = config.filters;
	selected_tag_ids.clear();
	enabled_tag_ids.clear();
	for (const String &tag_name : filters.selected_tag_names) {
		for (const TagFileSystemTag &tag : tags) {
			if (tag.name == tag_name && !selected_tag_ids.has(tag.id)) {
				selected_tag_ids.push_back(tag.id);
				break;
			}
		}
	}
	for (const String &tag_name : filters.enabled_tag_names) {
		for (const TagFileSystemTag &tag : tags) {
			if (tag.name == tag_name && selected_tag_ids.has(tag.id) && !enabled_tag_ids.has(tag.id)) {
				enabled_tag_ids.push_back(tag.id);
				break;
			}
		}
	}
	selected_extensions.clear();
	enabled_extensions.clear();
	for (const String &extension : filters.selected_extensions) {
		if (!selected_extensions.has(extension)) {
			selected_extensions.push_back(extension);
		}
	}
	for (const String &extension : filters.enabled_extensions) {
		if (selected_extensions.has(extension) && !enabled_extensions.has(extension)) {
			enabled_extensions.push_back(extension);
		}
	}
}

void TagFileSystemDock::_notification(int p_what) {
	switch (p_what) {
	case NOTIFICATION_READY: {
		config.load();
		_set_file_tile_size(files, config.get_file_icon_size());
		new_file_policy_option->select(int(config.get_new_file_policy()));
		_update_filter_theme();
		_refresh_view();
		EditorFileSystem *filesystem = EditorFileSystem::get_singleton();
		if (filesystem && filesystem->is_scanning()) {
			filesystem->connect("sources_changed", callable_mp(this, &TagFileSystemDock::_refresh_file_icons), Object::CONNECT_ONE_SHOT);
		}
	} break;
	case NOTIFICATION_PREDELETE: {
		_capture_filter_state();
		config.save();
	} break;
	case NOTIFICATION_WM_WINDOW_FOCUS_OUT:
	case NOTIFICATION_APPLICATION_FOCUS_OUT:
		file_size_preview->hide();
		break;
	case NOTIFICATION_VISIBILITY_CHANGED: {
		if (is_visible_in_tree()) {
			callable_mp(this, &TagFileSystemDock::_apply_default_bottom_height).call_deferred();
		} else {
			file_size_preview->hide();
		}
	} break;
	case NOTIFICATION_THEME_CHANGED: {
		if (is_ready()) {
			_update_filter_theme();
			_refresh_view();
		}
	} break;
	}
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
	if (!database->collect_project_files(pending_scan)) {
		scan_requested = false;
		scan_started = false;
		status->set_text(TTR("Could not collect project files. Check the Godot output."));
		return;
	}
	if (!pending_scan.new_files.is_empty() && config.get_new_file_policy() == TagConfig::ASK) {
		new_file_prompt_label->set_text(vformat(TTR("%d new files are not recorded. Create directory tags and add these files to the database?"), pending_scan.new_files.size()));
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
	_finish_scan(config.get_new_file_policy() != TagConfig::SKIP);
}

void TagFileSystemDock::_finish_scan(bool p_include_new_files) {
	scan_requested = false;
	scan_started = false;
	const int skipped_file_count = p_include_new_files ? 0 : pending_scan.new_files.size();
	const bool success = database->synchronize_files(pending_scan, p_include_new_files);
	pending_scan = {};
	if (!success) {
		status->set_text(TTR("UID synchronization failed. Check the Godot output."));
		return;
	}
	if (_refresh_view()) {
		status->set_text(skipped_file_count > 0 ? vformat(TTR("Project UIDs synchronized; skipped %d new files."), skipped_file_count) : TTR("Project UIDs synchronized."));
	}
}

void TagFileSystemDock::_settings_pressed() {
	new_file_policy_option->select(int(config.get_new_file_policy()));
	settings_dialog->popup_centered(Size2i(460, 220));
}

void TagFileSystemDock::_new_file_policy_selected(int p_index) {
	config.set_new_file_policy(p_index);
}

void TagFileSystemDock::_clear_cache_requested() {
	settings_dialog->hide();
	clear_cache_dialog->popup_centered();
}

void TagFileSystemDock::_clear_cache_confirmed() {
	if (!database->clear_cache()) {
		status->set_text(TTR("Could not clear the database cache. Check the Godot output."));
		return;
	}
	selected_tag_ids.clear();
	enabled_tag_ids.clear();
	selected_extensions.clear();
	enabled_extensions.clear();
	if (_refresh_view()) {
		status->set_text(TTR("Database cache cleared."));
	}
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
		config.set_new_file_policy(p_include_new_files ? TagConfig::CREATE : TagConfig::SKIP);
		new_file_policy_option->select(int(config.get_new_file_policy()));
	}
	_finish_scan(p_include_new_files);
}

bool TagFileSystemDock::_search_changed(const String &p_text) {
	const String query = p_text.strip_edges();
	for (int i = 0; i < tag_library->get_child_count(); i++) {
		Button *chip = Object::cast_to<Button>(tag_library->get_child(i));
		chip->set_visible(query.is_empty() || chip->get_text().contains(query));
	}
	for (int i = 0; i < extension_library->get_child_count(); i++) {
		Button *chip = Object::cast_to<Button>(extension_library->get_child(i));
		chip->set_visible(query.is_empty() || chip->get_text().substr(1).containsn(query));
	}
	if (query.is_empty()) {
		return _refresh_files();
	}
	search_debounce_timer->start();
	return true;
}

void TagFileSystemDock::_search_submitted(const String &p_text) {
	if (!database->is_valid()) {
		return;
	}
	const String name = p_text.strip_edges();
	if (name.is_empty()) {
		return;
	}

	for (const TagFileSystemTag &tag : tags) {
		if (tag.name != name) {
			continue;
		}
		if (!selected_tag_ids.has(tag.id)) {
			selected_tag_ids.push_back(tag.id);
		}
		if (!enabled_tag_ids.has(tag.id)) {
			enabled_tag_ids.push_back(tag.id);
		}
		_refresh_active_tags();
		search->set_text(String());
		if (_search_changed(String())) {
			status->set_text(vformat(TTR("Added tag \"%s\" to the filters."), tag.name));
		}
		return;
	}

	pending_tag_name = name;
	tag_create_dialog->set_text(vformat(TTR("Tag \"%s\" does not exist. Create it?"), pending_tag_name));
	tag_create_dialog->popup_centered();
}

void TagFileSystemDock::_create_tag_confirmed() {
	if (!database->is_valid() || pending_tag_name.is_empty()) {
		return;
	}
	const String tag_name = pending_tag_name;
	pending_tag_name = String();
	const int64_t new_tag_id = database->add_tag(tag_name);
	if (new_tag_id == 0) {
		status->set_text(TTR("Could not add tag. Check the Godot output."));
		return;
	}
	if (!_refresh_tag_library()) {
		return;
	}
	selected_tag_ids.push_back(new_tag_id);
	enabled_tag_ids.push_back(new_tag_id);
	_refresh_active_tags();
	search->set_text(String());
	if (_search_changed(String())) {
		status->set_text(vformat(TTR("Created tag \"%s\" and added it to the filters."), tag_name));
	}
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

void TagFileSystemDock::_active_tag_pressed(int64_t p_tag_id, Button *p_chip, const Color &p_color) {
	if (p_chip->is_pressed()) {
		enabled_tag_ids.push_back(p_tag_id);
	} else {
		enabled_tag_ids.erase(p_tag_id);
	}
	_set_tag_chip_color(p_chip, p_chip->is_pressed() ? p_color : p_color.darkened(0.55));
	_update_bulk_button(active_tags_bulk_button, selected_tag_ids.size(), enabled_tag_ids.size());
	_refresh_files();
}

void TagFileSystemDock::_active_extension_pressed(const String &p_extension, Button *p_chip) {
	if (p_chip->is_pressed()) {
		enabled_extensions.push_back(p_extension);
	} else {
		enabled_extensions.erase(p_extension);
	}
	_set_tag_chip_color(p_chip, _extension_chip_color(p_chip->is_pressed()));
	_update_bulk_button(active_extensions_bulk_button, selected_extensions.size(), enabled_extensions.size());
	_refresh_files();
}

void TagFileSystemDock::_active_tag_gui_input(const Ref<InputEvent> &p_event, int64_t p_tag_id) {
	const InputEventMouseButton *mouse_button = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse_button || !mouse_button->is_pressed() || mouse_button->get_button_index() != MouseButton::RIGHT) {
		return;
	}
	selected_tag_ids.erase(p_tag_id);
	enabled_tag_ids.erase(p_tag_id);
	_refresh_active_tags();
	_refresh_files();
	get_viewport()->set_input_as_handled();
}

void TagFileSystemDock::_active_tags_bulk_pressed() {
	if (enabled_tag_ids.is_empty()) {
		enabled_tag_ids = selected_tag_ids;
	} else {
		enabled_tag_ids.clear();
	}
	_refresh_active_tags();
	_refresh_files();
}

void TagFileSystemDock::_active_tags_bulk_gui_input(const Ref<InputEvent> &p_event) {
	const InputEventMouseButton *mouse_button = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse_button || !mouse_button->is_pressed() || mouse_button->get_button_index() != MouseButton::RIGHT) {
		return;
	}
	selected_tag_ids.clear();
	enabled_tag_ids.clear();
	_refresh_active_tags();
	_refresh_files();
	get_viewport()->set_input_as_handled();
}

void TagFileSystemDock::_active_extension_gui_input(const Ref<InputEvent> &p_event, const String &p_extension) {
	const InputEventMouseButton *mouse_button = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse_button || !mouse_button->is_pressed() || mouse_button->get_button_index() != MouseButton::RIGHT) {
		return;
	}
	selected_extensions.erase(p_extension);
	enabled_extensions.erase(p_extension);
	_refresh_active_extensions();
	_refresh_files();
	get_viewport()->set_input_as_handled();
}

void TagFileSystemDock::_active_extensions_bulk_pressed() {
	if (enabled_extensions.is_empty()) {
		enabled_extensions = selected_extensions;
	} else {
		enabled_extensions.clear();
	}
	_refresh_active_extensions();
	_refresh_files();
}

void TagFileSystemDock::_active_extensions_bulk_gui_input(const Ref<InputEvent> &p_event) {
	const InputEventMouseButton *mouse_button = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse_button || !mouse_button->is_pressed() || mouse_button->get_button_index() != MouseButton::RIGHT) {
		return;
	}
	selected_extensions.clear();
	enabled_extensions.clear();
	_refresh_active_extensions();
	_refresh_files();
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
		_refresh_active_tags();
		_refresh_files();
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
		_refresh_active_extensions();
		_refresh_files();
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
	if (FileSystemDock *filesystem_dock = FileSystemDock::get_singleton()) {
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
	if (!database->is_valid()) {
		return;
	}
	file_tag_target_uids.clear();
	for (int selected_index : files->get_selected_items()) {
		file_tag_target_uids.push_back(int64_t(files->get_item_metadata(selected_index)));
	}
	if (file_tag_target_uids.is_empty()) {
		return;
	}

	if (!database->get_file_tag_ids(file_tag_target_uids, existing_file_tag_ids)) {
		status->set_text(TTR("Could not load file tags. Check the Godot output."));
		return;
	}
	pending_add_tag_ids.clear();
	pending_remove_tag_ids.clear();
	available_tag_search->clear();
	file_tag_dialog->set_title(vformat(TTR("Edit Tags for %d Files"), file_tag_target_uids.size()));
	_refresh_file_tag_lists(String());
	file_tag_dialog->popup_centered();
}

void TagFileSystemDock::_refresh_file_tag_lists(const String &p_search) {
	assigned_tag_list->clear();
	available_tag_list->clear();
	const String search_text = p_search.strip_edges();
	for (const TagFileSystemTag &tag : tags) {
		const bool is_assigned = (existing_file_tag_ids.has(tag.id) && !pending_remove_tag_ids.has(tag.id)) || pending_add_tag_ids.has(tag.id);
		if (is_assigned) {
			const int index = assigned_tag_list->add_item(tag.name);
			assigned_tag_list->set_item_metadata(index, tag.id);
			continue;
		}
		if (search_text.is_empty() || tag.name.contains(search_text)) {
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
		pending_remove_tag_ids.erase(tag_id);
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
	if (!pending_add_tag_ids.erase(tag_id) && existing_file_tag_ids.has(tag_id) && !pending_remove_tag_ids.has(tag_id)) {
		pending_remove_tag_ids.push_back(tag_id);
	}
	_refresh_file_tag_lists(available_tag_search->get_text());
}

void TagFileSystemDock::_apply_file_tag_changes() {
	if (!database->update_file_tags(file_tag_target_uids, pending_add_tag_ids, pending_remove_tag_ids)) {
		status->set_text(TTR("Could not update tags. Check the Godot output."));
		return;
	}
	file_tag_dialog->hide();
	if (!enabled_tag_ids.is_empty() && !_refresh_files()) {
		return;
	}
	status->set_text(vformat(TTR("Tags updated for %d files."), file_tag_target_uids.size()));
}

void TagFileSystemDock::_open_tag_settings(int64_t p_tag_id) {
	for (const TagFileSystemTag &tag : tags) {
		if (tag.id == p_tag_id) {
			editing_tag_id = tag.id;
			tag_name_edit->hide();
			tag_settings_error->set_text(String());
			tag_preview->show();
			tag_preview->set_text(tag.name);
			tag_color->set_pick_color(tag.color);
			_tag_color_changed(tag.color);
			tag_priority->set_value(tag.priority);
			tag_settings_dialog->popup_centered(Size2i(440, 280));
			return;
		}
	}
}

void TagFileSystemDock::_tag_preview_gui_input(const Ref<InputEvent> &p_event) {
	const InputEventMouseButton *mouse = Object::cast_to<InputEventMouseButton>(p_event.ptr());
	if (!mouse || !mouse->is_pressed() || mouse->get_button_index() != MouseButton::LEFT || !mouse->is_double_click()) {
		return;
	}
	tag_preview->accept_event();
	tag_name_edit->set_text(tag_preview->get_text());
	tag_preview->hide();
	tag_name_edit->show();
	tag_name_edit->grab_focus();
	// The double-click started on the preview, so the editor may never receive the release.
	tag_name_edit->set_caret_column(tag_name_edit->get_text().length());
	tag_name_edit->select_all();
}

void TagFileSystemDock::_tag_name_gui_input(const Ref<InputEvent> &p_event) {
	if (p_event->is_action_pressed("ui_cancel")) {
		tag_name_edit->accept_event();
		tag_name_edit->set_text(tag_preview->get_text());
		_finish_tag_rename();
	}
}

bool TagFileSystemDock::_finish_tag_rename() {
	if (!tag_name_edit->is_visible()) {
		return true;
	}
	const String name = tag_name_edit->get_text().strip_edges();
	if (name.is_empty()) {
		tag_settings_error->set_text(TTR("Tag name cannot be empty."));
		return false;
	}
	for (const TagFileSystemTag &tag : tags) {
		if (tag.id != editing_tag_id && tag.name == name) {
			tag_settings_error->set_text(TTR("A tag with this name already exists."));
			return false;
		}
	}
	tag_settings_error->set_text(String());
	tag_preview->set_text(name);
	tag_name_edit->hide();
	tag_preview->show();
	return true;
}

void TagFileSystemDock::_save_tag_settings() {
	if (editing_tag_id == 0 || !_finish_tag_rename()) {
		return;
	}
	const int priority = int(tag_priority->get_value());
	for (const TagFileSystemTag &tag : tags) {
		if (tag.id != editing_tag_id && tag.priority == priority) {
			tag_settings_error->set_text(TTR("Could not save: priority must be unique."));
			return;
		}
	}
	if (!database->update_tag(editing_tag_id, tag_preview->get_text(), tag_color->get_pick_color(), priority)) {
		tag_settings_error->set_text(TTR("Could not update tags. Check the Godot output."));
		return;
	}
	tag_settings_dialog->hide();
	if (!_refresh_tag_library()) {
		return;
	}
	_refresh_active_tags();
	status->set_text(TTR("Tag settings saved."));
}

void TagFileSystemDock::_tag_color_changed(const Color &p_color) {
	_set_tag_chip_color(tag_preview, p_color);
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
	if (editing_tag_id == 0) {
		return;
	}
	for (const TagFileSystemTag &tag : tags) {
		if (tag.id == editing_tag_id) {
			tag_settings_dialog->popup_centered(Size2i(440, 280));
			return;
		}
	}
}

void TagFileSystemDock::_delete_tag_confirmed() {
	if (deleting_tag_id == 0) {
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
	if (!_refresh_tag_library()) {
		return;
	}
	_refresh_active_tags();
	if (_refresh_files()) {
		status->set_text(TTR("Tag deleted and removed from linked files."));
	}
}
