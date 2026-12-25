#include "register_types.h"

#include "tag_filesystem_plugin.h"

#include "core/object/class_db.h"

void initialize_tfs_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_EDITOR) {
		return;
	}
	EditorPlugins::add_by_type<TagFileSystemPlugin>();
}

void uninitialize_tfs_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_EDITOR) {
		return;
	}
}
