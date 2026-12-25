module;
#include <godot_cpp/classes/wrapped.hpp>
export module tfs:plugin;

import :dock;
import godot;
using namespace godot;

export class TagFileFilterPlugin : public EditorPlugin {
	GDCLASS(TagFileFilterPlugin, EditorPlugin);

	TagFileFilterDock *dock = nullptr;

protected:
	static void _bind_methods();

public:
	TagFileFilterPlugin() = default;
	~TagFileFilterPlugin() = default;

	void _enter_tree() override;
	void _exit_tree() override;
};
