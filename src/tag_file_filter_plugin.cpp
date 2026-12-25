module;
#include <godot_cpp/core/memory.hpp>
module tfs;
import :plugin;

void TagFileFilterPlugin::_bind_methods() {}

void TagFileFilterPlugin::_enter_tree() {
	if (dock) {
		return;
	}
	dock = memnew(TagFileFilterDock);
	add_dock(dock);
}

void TagFileFilterPlugin::_exit_tree() {
	if (!dock) {
		return;
	}

	remove_dock(dock);
	dock->queue_free();
	dock = nullptr;
}
