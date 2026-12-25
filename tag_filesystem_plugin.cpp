#include "tag_filesystem_plugin.h"

#include "editor/docks/editor_dock_manager.h"
#include "editor/tag_filesystem_dock.h"

TagFileSystemPlugin::TagFileSystemPlugin() {
	editor = memnew(TagFileSystemDock);
	EditorDockManager::get_singleton()->add_dock(editor);
}

TagFileSystemPlugin::~TagFileSystemPlugin() {
	if (editor) {
		if (EditorDockManager::get_singleton()) {
			EditorDockManager::get_singleton()->remove_dock(editor);
		}
		memdelete(editor);
		editor = nullptr;
	}
}
