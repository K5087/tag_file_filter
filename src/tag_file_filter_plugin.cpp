module;
#include <godot_cpp/core/memory.hpp>
module tfs;
import :plugin;
import godot;

using namespace godot;

void TagFileFilterPlugin::_bind_methods() {}

void TagFileFilterPlugin::_enter_tree() {
	if (dock) {
		return;
	}

	const Ref<Script> script = get_script();
	if (script.is_valid()) {
		const String directory = script->get_path().get_base_dir().path_join("translations");
		ResourceLoader *loader = ResourceLoader::get_singleton();
		Ref<TranslationDomain> domain = TranslationServer::get_singleton()->get_or_add_domain(TagFileFilterDock::TRANSLATION_DOMAIN);
		for (const String &file : loader->list_directory(directory)) {
			const String path = directory.path_join(file);
			if (!ClassDB::is_parent_class(loader->get_resource_type(path), "Translation")) {
				continue;
			}
			Ref<Translation> translation = loader->load(path, "Translation");
			if (translation.is_valid()) {
				domain->add_translation(translation);
			}
		}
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
	TranslationServer::get_singleton()->remove_domain(TagFileFilterDock::TRANSLATION_DOMAIN);
}
