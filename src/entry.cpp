#include <godot_cpp/core/defs.hpp>

import godot;

import tfs;

using namespace godot;

void init_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_EDITOR) {
		return;
	}
	ClassDB::register_class<TagFileFilterDock>();
	ClassDB::register_class<TagFileFilterPlugin>();
}

void clear_module(ModuleInitializationLevel) {}

extern "C" {
GDExtensionBool GDE_EXPORT
init_library(GDExtensionInterfaceGetProcAddress p_get_proc_address,
			 const GDExtensionClassLibraryPtr p_library,
			 GDExtensionInitialization *r_initialization) {
	GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
	init_obj.register_initializer(init_module);
	init_obj.register_terminator(clear_module);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_EDITOR);
	return init_obj.init();
}
}
