#pragma once

#include "editor/plugins/editor_plugin.h"

class TagFileSystemDock;

class TagFileSystemPlugin : public EditorPlugin {
	GDCLASS(TagFileSystemPlugin, EditorPlugin);

public:
	TagFileSystemPlugin();
	~TagFileSystemPlugin();

private:
	TagFileSystemDock *editor = nullptr;
};
