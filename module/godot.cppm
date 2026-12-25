module;


#include <godot_cpp/classes/a_star2d.hpp>
#include <godot_cpp/classes/a_star3d.hpp>
#include <godot_cpp/classes/a_star_grid2d.hpp>
#include <godot_cpp/classes/accept_dialog.hpp>
#include <godot_cpp/classes/accessibility_server.hpp>
#include <godot_cpp/classes/aes_context.hpp>
#include <godot_cpp/classes/aim_modifier3d.hpp>
#include <godot_cpp/classes/animatable_body2d.hpp>
#include <godot_cpp/classes/animatable_body3d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/animated_sprite3d.hpp>
#include <godot_cpp/classes/animated_texture.hpp>
#include <godot_cpp/classes/animation.hpp>
#include <godot_cpp/classes/animation_library.hpp>
#include <godot_cpp/classes/animation_mixer.hpp>
#include <godot_cpp/classes/animation_node.hpp>
#include <godot_cpp/classes/animation_node_add2.hpp>
#include <godot_cpp/classes/animation_node_add3.hpp>
#include <godot_cpp/classes/animation_node_animation.hpp>
#include <godot_cpp/classes/animation_node_blend2.hpp>
#include <godot_cpp/classes/animation_node_blend3.hpp>
#include <godot_cpp/classes/animation_node_blend_space1_d.hpp>
#include <godot_cpp/classes/animation_node_blend_space2d.hpp>
#include <godot_cpp/classes/animation_node_blend_tree.hpp>
#include <godot_cpp/classes/animation_node_extension.hpp>
#include <godot_cpp/classes/animation_node_observer.hpp>
#include <godot_cpp/classes/animation_node_observer_blend_space.hpp>
#include <godot_cpp/classes/animation_node_observer_one_shot.hpp>
#include <godot_cpp/classes/animation_node_observer_transition.hpp>
#include <godot_cpp/classes/animation_node_one_shot.hpp>
#include <godot_cpp/classes/animation_node_output.hpp>
#include <godot_cpp/classes/animation_node_state_machine.hpp>
#include <godot_cpp/classes/animation_node_state_machine_playback.hpp>
#include <godot_cpp/classes/animation_node_state_machine_transition.hpp>
#include <godot_cpp/classes/animation_node_sub2.hpp>
#include <godot_cpp/classes/animation_node_sync.hpp>
#include <godot_cpp/classes/animation_node_time_scale.hpp>
#include <godot_cpp/classes/animation_node_time_seek.hpp>
#include <godot_cpp/classes/animation_node_transition.hpp>
#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/animation_root_node.hpp>
#include <godot_cpp/classes/animation_tree.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/classes/area_light3d.hpp>
#include <godot_cpp/classes/array_mesh.hpp>
#include <godot_cpp/classes/array_occluder3d.hpp>
#include <godot_cpp/classes/aspect_ratio_container.hpp>
#include <godot_cpp/classes/atlas_texture.hpp>
#include <godot_cpp/classes/audio_bus_layout.hpp>
#include <godot_cpp/classes/audio_effect.hpp>
#include <godot_cpp/classes/audio_effect_amplify.hpp>
#include <godot_cpp/classes/audio_effect_band_limit_filter.hpp>
#include <godot_cpp/classes/audio_effect_band_pass_filter.hpp>
#include <godot_cpp/classes/audio_effect_capture.hpp>
#include <godot_cpp/classes/audio_effect_chorus.hpp>
#include <godot_cpp/classes/audio_effect_compressor.hpp>
#include <godot_cpp/classes/audio_effect_delay.hpp>
#include <godot_cpp/classes/audio_effect_distortion.hpp>
#include <godot_cpp/classes/audio_effect_eq.hpp>
#include <godot_cpp/classes/audio_effect_eq10.hpp>
#include <godot_cpp/classes/audio_effect_eq21.hpp>
#include <godot_cpp/classes/audio_effect_eq6.hpp>
#include <godot_cpp/classes/audio_effect_filter.hpp>
#include <godot_cpp/classes/audio_effect_hard_limiter.hpp>
#include <godot_cpp/classes/audio_effect_high_pass_filter.hpp>
#include <godot_cpp/classes/audio_effect_high_shelf_filter.hpp>
#include <godot_cpp/classes/audio_effect_instance.hpp>
#include <godot_cpp/classes/audio_effect_limiter.hpp>
#include <godot_cpp/classes/audio_effect_low_pass_filter.hpp>
#include <godot_cpp/classes/audio_effect_low_shelf_filter.hpp>
#include <godot_cpp/classes/audio_effect_notch_filter.hpp>
#include <godot_cpp/classes/audio_effect_panner.hpp>
#include <godot_cpp/classes/audio_effect_phaser.hpp>
#include <godot_cpp/classes/audio_effect_pitch_shift.hpp>
#include <godot_cpp/classes/audio_effect_record.hpp>
#include <godot_cpp/classes/audio_effect_reverb.hpp>
#include <godot_cpp/classes/audio_effect_spectrum_analyzer.hpp>
#include <godot_cpp/classes/audio_effect_spectrum_analyzer_instance.hpp>
#include <godot_cpp/classes/audio_effect_stereo_enhance.hpp>
#include <godot_cpp/classes/audio_listener2d.hpp>
#include <godot_cpp/classes/audio_listener3d.hpp>
#include <godot_cpp/classes/audio_sample.hpp>
#include <godot_cpp/classes/audio_sample_playback.hpp>
#include <godot_cpp/classes/audio_server.hpp>
#include <godot_cpp/classes/audio_stream.hpp>
#include <godot_cpp/classes/audio_stream_generator.hpp>
#include <godot_cpp/classes/audio_stream_generator_playback.hpp>
#include <godot_cpp/classes/audio_stream_interactive.hpp>
#include <godot_cpp/classes/audio_stream_microphone.hpp>
#include <godot_cpp/classes/audio_stream_mp3.hpp>
#include <godot_cpp/classes/audio_stream_ogg_vorbis.hpp>
#include <godot_cpp/classes/audio_stream_playback.hpp>
#include <godot_cpp/classes/audio_stream_playback_interactive.hpp>
#include <godot_cpp/classes/audio_stream_playback_ogg_vorbis.hpp>
#include <godot_cpp/classes/audio_stream_playback_playlist.hpp>
#include <godot_cpp/classes/audio_stream_playback_polyphonic.hpp>
#include <godot_cpp/classes/audio_stream_playback_resampled.hpp>
#include <godot_cpp/classes/audio_stream_playback_synchronized.hpp>
#include <godot_cpp/classes/audio_stream_player.hpp>
#include <godot_cpp/classes/audio_stream_player2d.hpp>
#include <godot_cpp/classes/audio_stream_player3d.hpp>
#include <godot_cpp/classes/audio_stream_playlist.hpp>
#include <godot_cpp/classes/audio_stream_polyphonic.hpp>
#include <godot_cpp/classes/audio_stream_randomizer.hpp>
#include <godot_cpp/classes/audio_stream_synchronized.hpp>
#include <godot_cpp/classes/audio_stream_wav.hpp>
#include <godot_cpp/classes/await_tweener.hpp>
#include <godot_cpp/classes/back_buffer_copy.hpp>
#include <godot_cpp/classes/base_button.hpp>
#include <godot_cpp/classes/base_material3d.hpp>
#include <godot_cpp/classes/bit_map.hpp>
#include <godot_cpp/classes/blit_material.hpp>
#include <godot_cpp/classes/bone2d.hpp>
#include <godot_cpp/classes/bone_attachment3d.hpp>
#include <godot_cpp/classes/bone_constraint3d.hpp>
#include <godot_cpp/classes/bone_map.hpp>
#include <godot_cpp/classes/bone_space_adjuster3d.hpp>
#include <godot_cpp/classes/bone_twist_disperser3d.hpp>
#include <godot_cpp/classes/box_container.hpp>
#include <godot_cpp/classes/box_mesh.hpp>
#include <godot_cpp/classes/box_occluder3d.hpp>
#include <godot_cpp/classes/box_shape3d.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/button_group.hpp>
#include <godot_cpp/classes/callback_tweener.hpp>
#include <godot_cpp/classes/camera2d.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/camera_attributes.hpp>
#include <godot_cpp/classes/camera_attributes_physical.hpp>
#include <godot_cpp/classes/camera_attributes_practical.hpp>
#include <godot_cpp/classes/camera_feed.hpp>
#include <godot_cpp/classes/camera_server.hpp>
#include <godot_cpp/classes/camera_texture.hpp>
#include <godot_cpp/classes/canvas_group.hpp>
#include <godot_cpp/classes/canvas_item.hpp>
#include <godot_cpp/classes/canvas_item_material.hpp>
#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/canvas_modulate.hpp>
#include <godot_cpp/classes/canvas_texture.hpp>
#include <godot_cpp/classes/capsule_mesh.hpp>
#include <godot_cpp/classes/capsule_shape2d.hpp>
#include <godot_cpp/classes/capsule_shape3d.hpp>
#include <godot_cpp/classes/ccdik3d.hpp>
#include <godot_cpp/classes/center_container.hpp>
#include <godot_cpp/classes/chain_ik3d.hpp>
#include <godot_cpp/classes/char_fx_transform.hpp>
#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/character_body3d.hpp>
#include <godot_cpp/classes/check_box.hpp>
#include <godot_cpp/classes/check_button.hpp>
#include <godot_cpp/classes/circle_shape2d.hpp>
#include <godot_cpp/classes/class_db_singleton.hpp>
#include <godot_cpp/classes/code_edit.hpp>
#include <godot_cpp/classes/code_highlighter.hpp>
#include <godot_cpp/classes/collision_object2d.hpp>
#include <godot_cpp/classes/collision_object3d.hpp>
#include <godot_cpp/classes/collision_polygon2d.hpp>
#include <godot_cpp/classes/collision_polygon3d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/color_palette.hpp>
#include <godot_cpp/classes/color_picker.hpp>
#include <godot_cpp/classes/color_picker_button.hpp>
#include <godot_cpp/classes/color_rect.hpp>
#include <godot_cpp/classes/compositor.hpp>
#include <godot_cpp/classes/compositor_effect.hpp>
#include <godot_cpp/classes/compressed_cubemap.hpp>
#include <godot_cpp/classes/compressed_cubemap_array.hpp>
#include <godot_cpp/classes/compressed_texture2d.hpp>
#include <godot_cpp/classes/compressed_texture2d_array.hpp>
#include <godot_cpp/classes/compressed_texture3d.hpp>
#include <godot_cpp/classes/compressed_texture_layered.hpp>
#include <godot_cpp/classes/concave_polygon_shape2d.hpp>
#include <godot_cpp/classes/concave_polygon_shape3d.hpp>
#include <godot_cpp/classes/cone_twist_joint3d.hpp>
#include <godot_cpp/classes/config_file.hpp>
#include <godot_cpp/classes/confirmation_dialog.hpp>
#include <godot_cpp/classes/container.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/convert_transform_modifier3d.hpp>
#include <godot_cpp/classes/convex_polygon_shape2d.hpp>
#include <godot_cpp/classes/convex_polygon_shape3d.hpp>
#include <godot_cpp/classes/copy_transform_modifier3d.hpp>
#include <godot_cpp/classes/cpu_particles2d.hpp>
#include <godot_cpp/classes/cpu_particles3d.hpp>
#include <godot_cpp/classes/crypto.hpp>
#include <godot_cpp/classes/crypto_key.hpp>
#include <godot_cpp/classes/csg_box3d.hpp>
#include <godot_cpp/classes/csg_combiner3d.hpp>
#include <godot_cpp/classes/csg_cylinder3d.hpp>
#include <godot_cpp/classes/csg_mesh3d.hpp>
#include <godot_cpp/classes/csg_polygon3d.hpp>
#include <godot_cpp/classes/csg_primitive3d.hpp>
#include <godot_cpp/classes/csg_shape3d.hpp>
#include <godot_cpp/classes/csg_sphere3d.hpp>
#include <godot_cpp/classes/csg_torus3d.hpp>
#include <godot_cpp/classes/cubemap.hpp>
#include <godot_cpp/classes/cubemap_array.hpp>
#include <godot_cpp/classes/curve.hpp>
#include <godot_cpp/classes/curve2d.hpp>
#include <godot_cpp/classes/curve3d.hpp>
#include <godot_cpp/classes/curve_texture.hpp>
#include <godot_cpp/classes/curve_xyz_texture.hpp>
#include <godot_cpp/classes/cylinder_mesh.hpp>
#include <godot_cpp/classes/cylinder_shape3d.hpp>
#include <godot_cpp/classes/damped_spring_joint2d.hpp>
#include <godot_cpp/classes/decal.hpp>
#include <godot_cpp/classes/dir_access.hpp>
#include <godot_cpp/classes/directional_light2d.hpp>
#include <godot_cpp/classes/directional_light3d.hpp>
#include <godot_cpp/classes/display_server.hpp>
#include <godot_cpp/classes/dpi_texture.hpp>
#include <godot_cpp/classes/drawable_texture2d.hpp>
#include <godot_cpp/classes/dtls_server.hpp>
#include <godot_cpp/classes/e_net_connection.hpp>
#include <godot_cpp/classes/e_net_multiplayer_peer.hpp>
#include <godot_cpp/classes/e_net_packet_peer.hpp>
#include <godot_cpp/classes/editor_command_palette.hpp>
#include <godot_cpp/classes/editor_context_menu_plugin.hpp>
#include <godot_cpp/classes/editor_debugger_plugin.hpp>
#include <godot_cpp/classes/editor_debugger_session.hpp>
#include <godot_cpp/classes/editor_dock.hpp>
#include <godot_cpp/classes/editor_export_platform.hpp>
#include <godot_cpp/classes/editor_export_platform_android.hpp>
#include <godot_cpp/classes/editor_export_platform_apple_embedded.hpp>
#include <godot_cpp/classes/editor_export_platform_extension.hpp>
#include <godot_cpp/classes/editor_export_platform_ios.hpp>
#include <godot_cpp/classes/editor_export_platform_linux_bsd.hpp>
#include <godot_cpp/classes/editor_export_platform_mac_os.hpp>
#include <godot_cpp/classes/editor_export_platform_pc.hpp>
#include <godot_cpp/classes/editor_export_platform_vision_os.hpp>
#include <godot_cpp/classes/editor_export_platform_web.hpp>
#include <godot_cpp/classes/editor_export_platform_windows.hpp>
#include <godot_cpp/classes/editor_export_plugin.hpp>
#include <godot_cpp/classes/editor_export_preset.hpp>
#include <godot_cpp/classes/editor_feature_profile.hpp>
#include <godot_cpp/classes/editor_file_dialog.hpp>
#include <godot_cpp/classes/editor_file_system.hpp>
#include <godot_cpp/classes/editor_file_system_directory.hpp>
#include <godot_cpp/classes/editor_file_system_import_format_support_query.hpp>
#include <godot_cpp/classes/editor_import_plugin.hpp>
#include <godot_cpp/classes/editor_inspector.hpp>
#include <godot_cpp/classes/editor_inspector_plugin.hpp>
#include <godot_cpp/classes/editor_interface.hpp>
#include <godot_cpp/classes/editor_node3d_gizmo.hpp>
#include <godot_cpp/classes/editor_node3d_gizmo_plugin.hpp>
#include <godot_cpp/classes/editor_paths.hpp>
#include <godot_cpp/classes/editor_plugin.hpp>
#include <godot_cpp/classes/editor_property.hpp>
#include <godot_cpp/classes/editor_resource_conversion_plugin.hpp>
#include <godot_cpp/classes/editor_resource_picker.hpp>
#include <godot_cpp/classes/editor_resource_preview.hpp>
#include <godot_cpp/classes/editor_resource_preview_generator.hpp>
#include <godot_cpp/classes/editor_resource_tooltip_plugin.hpp>
#include <godot_cpp/classes/editor_scene_format_importer.hpp>
#include <godot_cpp/classes/editor_scene_format_importer_blend.hpp>
#include <godot_cpp/classes/editor_scene_format_importer_fbx2_gltf.hpp>
#include <godot_cpp/classes/editor_scene_format_importer_gltf.hpp>
#include <godot_cpp/classes/editor_scene_format_importer_ufbx.hpp>
#include <godot_cpp/classes/editor_scene_post_import.hpp>
#include <godot_cpp/classes/editor_scene_post_import_plugin.hpp>
#include <godot_cpp/classes/editor_script.hpp>
#include <godot_cpp/classes/editor_script_picker.hpp>
#include <godot_cpp/classes/editor_selection.hpp>
#include <godot_cpp/classes/editor_settings.hpp>
#include <godot_cpp/classes/editor_spin_slider.hpp>
#include <godot_cpp/classes/editor_syntax_highlighter.hpp>
#include <godot_cpp/classes/editor_toaster.hpp>
#include <godot_cpp/classes/editor_translation_parser_plugin.hpp>
#include <godot_cpp/classes/editor_undo_redo_manager.hpp>
#include <godot_cpp/classes/editor_vcs_interface.hpp>
#include <godot_cpp/classes/encoded_object_as_id.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/engine_debugger.hpp>
#include <godot_cpp/classes/engine_profiler.hpp>
#include <godot_cpp/classes/environment.hpp>
#include <godot_cpp/classes/expression.hpp>
#include <godot_cpp/classes/external_texture.hpp>
#include <godot_cpp/classes/fabrik3d.hpp>
#include <godot_cpp/classes/fast_noise_lite.hpp>
#include <godot_cpp/classes/fbx_document.hpp>
#include <godot_cpp/classes/fbx_state.hpp>
#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/classes/file_dialog.hpp>
#include <godot_cpp/classes/file_system_dock.hpp>
#include <godot_cpp/classes/flow_container.hpp>
#include <godot_cpp/classes/fog_material.hpp>
#include <godot_cpp/classes/fog_volume.hpp>
#include <godot_cpp/classes/foldable_container.hpp>
#include <godot_cpp/classes/foldable_group.hpp>
#include <godot_cpp/classes/font.hpp>
#include <godot_cpp/classes/font_file.hpp>
#include <godot_cpp/classes/font_variation.hpp>
#include <godot_cpp/classes/framebuffer_cache_rd.hpp>
#include <godot_cpp/classes/fuzzy_search.hpp>
#include <godot_cpp/classes/fuzzy_search_match.hpp>
#include <godot_cpp/classes/gd_extension.hpp>
#include <godot_cpp/classes/gd_extension_manager.hpp>
#include <godot_cpp/classes/gd_script.hpp>
#include <godot_cpp/classes/gd_script_language_protocol.hpp>
#include <godot_cpp/classes/gd_script_syntax_highlighter.hpp>
#include <godot_cpp/classes/gd_script_text_document.hpp>
#include <godot_cpp/classes/gd_script_workspace.hpp>
#include <godot_cpp/classes/generic6_dof_joint3d.hpp>
#include <godot_cpp/classes/geometry2d.hpp>
#include <godot_cpp/classes/geometry3d.hpp>
#include <godot_cpp/classes/geometry_instance3d.hpp>
#include <godot_cpp/classes/gltf_accessor.hpp>
#include <godot_cpp/classes/gltf_animation.hpp>
#include <godot_cpp/classes/gltf_buffer_view.hpp>
#include <godot_cpp/classes/gltf_camera.hpp>
#include <godot_cpp/classes/gltf_document.hpp>
#include <godot_cpp/classes/gltf_document_extension.hpp>
#include <godot_cpp/classes/gltf_document_extension_convert_importer_mesh.hpp>
#include <godot_cpp/classes/gltf_light.hpp>
#include <godot_cpp/classes/gltf_mesh.hpp>
#include <godot_cpp/classes/gltf_node.hpp>
#include <godot_cpp/classes/gltf_object_model_property.hpp>
#include <godot_cpp/classes/gltf_physics_body.hpp>
#include <godot_cpp/classes/gltf_physics_shape.hpp>
#include <godot_cpp/classes/gltf_skeleton.hpp>
#include <godot_cpp/classes/gltf_skin.hpp>
#include <godot_cpp/classes/gltf_spec_gloss.hpp>
#include <godot_cpp/classes/gltf_state.hpp>
#include <godot_cpp/classes/gltf_texture.hpp>
#include <godot_cpp/classes/gltf_texture_sampler.hpp>
#include <godot_cpp/classes/godot_instance.hpp>
#include <godot_cpp/classes/gpu_particles2d.hpp>
#include <godot_cpp/classes/gpu_particles3d.hpp>
#include <godot_cpp/classes/gpu_particles_attractor3d.hpp>
#include <godot_cpp/classes/gpu_particles_attractor_box3d.hpp>
#include <godot_cpp/classes/gpu_particles_attractor_sphere3d.hpp>
#include <godot_cpp/classes/gpu_particles_attractor_vector_field3d.hpp>
#include <godot_cpp/classes/gpu_particles_collision3d.hpp>
#include <godot_cpp/classes/gpu_particles_collision_box3d.hpp>
#include <godot_cpp/classes/gpu_particles_collision_height_field3d.hpp>
#include <godot_cpp/classes/gpu_particles_collision_sdf3d.hpp>
#include <godot_cpp/classes/gpu_particles_collision_sphere3d.hpp>
#include <godot_cpp/classes/gradient.hpp>
#include <godot_cpp/classes/gradient_texture1_d.hpp>
#include <godot_cpp/classes/gradient_texture2d.hpp>
#include <godot_cpp/classes/graph_edit.hpp>
#include <godot_cpp/classes/graph_element.hpp>
#include <godot_cpp/classes/graph_frame.hpp>
#include <godot_cpp/classes/graph_node.hpp>
#include <godot_cpp/classes/grid_container.hpp>
#include <godot_cpp/classes/grid_map.hpp>
#include <godot_cpp/classes/grid_map_editor_plugin.hpp>
#include <godot_cpp/classes/groove_joint2d.hpp>
#include <godot_cpp/classes/h_box_container.hpp>
#include <godot_cpp/classes/h_flow_container.hpp>
#include <godot_cpp/classes/h_scroll_bar.hpp>
#include <godot_cpp/classes/h_separator.hpp>
#include <godot_cpp/classes/h_slider.hpp>
#include <godot_cpp/classes/h_split_container.hpp>
#include <godot_cpp/classes/hashing_context.hpp>
#include <godot_cpp/classes/height_map_shape3d.hpp>
#include <godot_cpp/classes/hinge_joint3d.hpp>
#include <godot_cpp/classes/hmac_context.hpp>
#include <godot_cpp/classes/http_client.hpp>
#include <godot_cpp/classes/http_request.hpp>
#include <godot_cpp/classes/ik_modifier3d.hpp>
#include <godot_cpp/classes/image.hpp>
#include <godot_cpp/classes/image_format_loader.hpp>
#include <godot_cpp/classes/image_format_loader_extension.hpp>
#include <godot_cpp/classes/image_texture.hpp>
#include <godot_cpp/classes/image_texture3d.hpp>
#include <godot_cpp/classes/image_texture_layered.hpp>
#include <godot_cpp/classes/immediate_mesh.hpp>
#include <godot_cpp/classes/importer_mesh.hpp>
#include <godot_cpp/classes/importer_mesh_instance3d.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/input_event_action.hpp>
#include <godot_cpp/classes/input_event_from_window.hpp>
#include <godot_cpp/classes/input_event_gesture.hpp>
#include <godot_cpp/classes/input_event_joypad_button.hpp>
#include <godot_cpp/classes/input_event_joypad_motion.hpp>
#include <godot_cpp/classes/input_event_key.hpp>
#include <godot_cpp/classes/input_event_magnify_gesture.hpp>
#include <godot_cpp/classes/input_event_midi.hpp>
#include <godot_cpp/classes/input_event_mouse.hpp>
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include <godot_cpp/classes/input_event_mouse_motion.hpp>
#include <godot_cpp/classes/input_event_pan_gesture.hpp>
#include <godot_cpp/classes/input_event_screen_drag.hpp>
#include <godot_cpp/classes/input_event_screen_touch.hpp>
#include <godot_cpp/classes/input_event_shortcut.hpp>
#include <godot_cpp/classes/input_event_with_modifiers.hpp>
#include <godot_cpp/classes/input_map.hpp>
#include <godot_cpp/classes/instance_placeholder.hpp>
#include <godot_cpp/classes/interval_tweener.hpp>
#include <godot_cpp/classes/ip.hpp>
#include <godot_cpp/classes/item_list.hpp>
#include <godot_cpp/classes/iterate_ik3d.hpp>
#include <godot_cpp/classes/jacobian_ik3d.hpp>
#include <godot_cpp/classes/java_class.hpp>
#include <godot_cpp/classes/java_class_wrapper.hpp>
#include <godot_cpp/classes/java_object.hpp>
#include <godot_cpp/classes/java_script_bridge.hpp>
#include <godot_cpp/classes/java_script_object.hpp>
#include <godot_cpp/classes/jni_singleton.hpp>
#include <godot_cpp/classes/joint2d.hpp>
#include <godot_cpp/classes/joint3d.hpp>
#include <godot_cpp/classes/joint_limitation3d.hpp>
#include <godot_cpp/classes/joint_limitation_cone3d.hpp>
#include <godot_cpp/classes/json.hpp>
#include <godot_cpp/classes/jsonrpc.hpp>
#include <godot_cpp/classes/kinematic_collision2d.hpp>
#include <godot_cpp/classes/kinematic_collision3d.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/label3d.hpp>
#include <godot_cpp/classes/label_settings.hpp>
#include <godot_cpp/classes/light2d.hpp>
#include <godot_cpp/classes/light3d.hpp>
#include <godot_cpp/classes/light_occluder2d.hpp>
#include <godot_cpp/classes/lightmap_gi.hpp>
#include <godot_cpp/classes/lightmap_gi_data.hpp>
#include <godot_cpp/classes/lightmap_probe.hpp>
#include <godot_cpp/classes/lightmapper.hpp>
#include <godot_cpp/classes/lightmapper_rd.hpp>
#include <godot_cpp/classes/limit_angular_velocity_modifier3d.hpp>
#include <godot_cpp/classes/line2d.hpp>
#include <godot_cpp/classes/line_base3d.hpp>
#include <godot_cpp/classes/line_edit.hpp>
#include <godot_cpp/classes/link_button.hpp>
#include <godot_cpp/classes/logger.hpp>
#include <godot_cpp/classes/look_at_modifier3d.hpp>
#include <godot_cpp/classes/main_loop.hpp>
#include <godot_cpp/classes/margin_container.hpp>
#include <godot_cpp/classes/marker2d.hpp>
#include <godot_cpp/classes/marker3d.hpp>
#include <godot_cpp/classes/marshalls.hpp>
#include <godot_cpp/classes/material.hpp>
#include <godot_cpp/classes/menu_bar.hpp>
#include <godot_cpp/classes/menu_button.hpp>
#include <godot_cpp/classes/mesh.hpp>
#include <godot_cpp/classes/mesh_convex_decomposition_settings.hpp>
#include <godot_cpp/classes/mesh_data_tool.hpp>
#include <godot_cpp/classes/mesh_instance2d.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/mesh_library.hpp>
#include <godot_cpp/classes/mesh_texture.hpp>
#include <godot_cpp/classes/method_tweener.hpp>
#include <godot_cpp/classes/missing_node.hpp>
#include <godot_cpp/classes/missing_resource.hpp>
#include <godot_cpp/classes/mobile_vr_interface.hpp>
#include <godot_cpp/classes/modifier_bone_target3d.hpp>
#include <godot_cpp/classes/movie_writer.hpp>
#include <godot_cpp/classes/multi_mesh.hpp>
#include <godot_cpp/classes/multi_mesh_instance2d.hpp>
#include <godot_cpp/classes/multi_mesh_instance3d.hpp>
#include <godot_cpp/classes/multiplayer_api.hpp>
#include <godot_cpp/classes/multiplayer_api_extension.hpp>
#include <godot_cpp/classes/multiplayer_peer.hpp>
#include <godot_cpp/classes/multiplayer_peer_extension.hpp>
#include <godot_cpp/classes/multiplayer_spawner.hpp>
#include <godot_cpp/classes/multiplayer_synchronizer.hpp>
#include <godot_cpp/classes/mutex.hpp>
#include <godot_cpp/classes/native_menu.hpp>
#include <godot_cpp/classes/navigation_agent2d.hpp>
#include <godot_cpp/classes/navigation_agent3d.hpp>
#include <godot_cpp/classes/navigation_link2d.hpp>
#include <godot_cpp/classes/navigation_link3d.hpp>
#include <godot_cpp/classes/navigation_mesh.hpp>
#include <godot_cpp/classes/navigation_mesh_generator.hpp>
#include <godot_cpp/classes/navigation_mesh_source_geometry_data2d.hpp>
#include <godot_cpp/classes/navigation_mesh_source_geometry_data3d.hpp>
#include <godot_cpp/classes/navigation_obstacle2d.hpp>
#include <godot_cpp/classes/navigation_obstacle3d.hpp>
#include <godot_cpp/classes/navigation_path_query_parameters2d.hpp>
#include <godot_cpp/classes/navigation_path_query_parameters3d.hpp>
#include <godot_cpp/classes/navigation_path_query_result2d.hpp>
#include <godot_cpp/classes/navigation_path_query_result3d.hpp>
#include <godot_cpp/classes/navigation_polygon.hpp>
#include <godot_cpp/classes/navigation_region2d.hpp>
#include <godot_cpp/classes/navigation_region3d.hpp>
#include <godot_cpp/classes/navigation_server2d.hpp>
#include <godot_cpp/classes/navigation_server2d_manager.hpp>
#include <godot_cpp/classes/navigation_server3d.hpp>
#include <godot_cpp/classes/navigation_server3d_manager.hpp>
#include <godot_cpp/classes/nine_patch_rect.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/node3d_gizmo.hpp>
#include <godot_cpp/classes/noise.hpp>
#include <godot_cpp/classes/noise_texture2d.hpp>
#include <godot_cpp/classes/noise_texture3d.hpp>
#include <godot_cpp/classes/object.hpp>
#include <godot_cpp/classes/occluder3d.hpp>
#include <godot_cpp/classes/occluder_instance3d.hpp>
#include <godot_cpp/classes/occluder_polygon2d.hpp>
#include <godot_cpp/classes/offline_multiplayer_peer.hpp>
#include <godot_cpp/classes/ogg_packet_sequence.hpp>
#include <godot_cpp/classes/ogg_packet_sequence_playback.hpp>
#include <godot_cpp/classes/omni_light3d.hpp>
#include <godot_cpp/classes/open_xr_action.hpp>
#include <godot_cpp/classes/open_xr_action_binding_modifier.hpp>
#include <godot_cpp/classes/open_xr_action_map.hpp>
#include <godot_cpp/classes/open_xr_action_set.hpp>
#include <godot_cpp/classes/open_xr_analog_threshold_modifier.hpp>
#include <godot_cpp/classes/open_xr_anchor_tracker.hpp>
#include <godot_cpp/classes/open_xr_android_thread_settings_extension.hpp>
#include <godot_cpp/classes/open_xr_binding_modifier.hpp>
#include <godot_cpp/classes/open_xr_binding_modifier_editor.hpp>
#include <godot_cpp/classes/open_xr_composition_layer.hpp>
#include <godot_cpp/classes/open_xr_composition_layer_cylinder.hpp>
#include <godot_cpp/classes/open_xr_composition_layer_equirect.hpp>
#include <godot_cpp/classes/open_xr_composition_layer_quad.hpp>
#include <godot_cpp/classes/open_xr_dpad_binding_modifier.hpp>
#include <godot_cpp/classes/open_xr_extension_wrapper.hpp>
#include <godot_cpp/classes/open_xr_extension_wrapper_extension.hpp>
#include <godot_cpp/classes/open_xr_foveated_inset_viewport.hpp>
#include <godot_cpp/classes/open_xr_frame_synthesis_extension.hpp>
#include <godot_cpp/classes/open_xr_future_extension.hpp>
#include <godot_cpp/classes/open_xr_future_result.hpp>
#include <godot_cpp/classes/open_xr_hand.hpp>
#include <godot_cpp/classes/open_xr_haptic_base.hpp>
#include <godot_cpp/classes/open_xr_haptic_vibration.hpp>
#include <godot_cpp/classes/open_xr_interaction_profile.hpp>
#include <godot_cpp/classes/open_xr_interaction_profile_editor.hpp>
#include <godot_cpp/classes/open_xr_interaction_profile_editor_base.hpp>
#include <godot_cpp/classes/open_xr_interaction_profile_metadata.hpp>
#include <godot_cpp/classes/open_xr_interface.hpp>
#include <godot_cpp/classes/open_xr_marker_tracker.hpp>
#include <godot_cpp/classes/open_xr_plane_tracker.hpp>
#include <godot_cpp/classes/open_xr_render_model.hpp>
#include <godot_cpp/classes/open_xr_render_model_extension.hpp>
#include <godot_cpp/classes/open_xr_render_model_manager.hpp>
#include <godot_cpp/classes/open_xr_spatial_anchor_capability.hpp>
#include <godot_cpp/classes/open_xr_spatial_capability_configuration_anchor.hpp>
#include <godot_cpp/classes/open_xr_spatial_capability_configuration_april_tag.hpp>
#include <godot_cpp/classes/open_xr_spatial_capability_configuration_aruco.hpp>
#include <godot_cpp/classes/open_xr_spatial_capability_configuration_base_header.hpp>
#include <godot_cpp/classes/open_xr_spatial_capability_configuration_micro_qr_code.hpp>
#include <godot_cpp/classes/open_xr_spatial_capability_configuration_plane_tracking.hpp>
#include <godot_cpp/classes/open_xr_spatial_capability_configuration_qr_code.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_anchor_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_bounded2d_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_bounded3d_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_data.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_marker_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_mesh2d_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_mesh3d_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_parent_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_persistence_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_plane_alignment_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_plane_semantic_label_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_component_polygon2d_list.hpp>
#include <godot_cpp/classes/open_xr_spatial_container_extension.hpp>
#include <godot_cpp/classes/open_xr_spatial_container_self_rendering_extension.hpp>
#include <godot_cpp/classes/open_xr_spatial_container_state.hpp>
#include <godot_cpp/classes/open_xr_spatial_context_persistence_config.hpp>
#include <godot_cpp/classes/open_xr_spatial_entity_extension.hpp>
#include <godot_cpp/classes/open_xr_spatial_entity_tracker.hpp>
#include <godot_cpp/classes/open_xr_spatial_marker_tracking_capability.hpp>
#include <godot_cpp/classes/open_xr_spatial_plane_tracking_capability.hpp>
#include <godot_cpp/classes/open_xr_spatial_query_result_data.hpp>
#include <godot_cpp/classes/open_xr_structure_base.hpp>
#include <godot_cpp/classes/open_xr_visibility_mask.hpp>
#include <godot_cpp/classes/open_xrapi_extension.hpp>
#include <godot_cpp/classes/open_xrip_binding.hpp>
#include <godot_cpp/classes/open_xrip_binding_modifier.hpp>
#include <godot_cpp/classes/optimized_translation.hpp>
#include <godot_cpp/classes/option_button.hpp>
#include <godot_cpp/classes/orm_material3d.hpp>
#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/packed_data_container.hpp>
#include <godot_cpp/classes/packed_data_container_ref.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/packet_peer.hpp>
#include <godot_cpp/classes/packet_peer_dtls.hpp>
#include <godot_cpp/classes/packet_peer_extension.hpp>
#include <godot_cpp/classes/packet_peer_stream.hpp>
#include <godot_cpp/classes/packet_peer_udp.hpp>
#include <godot_cpp/classes/panel.hpp>
#include <godot_cpp/classes/panel_container.hpp>
#include <godot_cpp/classes/panorama_sky_material.hpp>
#include <godot_cpp/classes/parallax2d.hpp>
#include <godot_cpp/classes/parallax_background.hpp>
#include <godot_cpp/classes/parallax_layer.hpp>
#include <godot_cpp/classes/particle_process_material.hpp>
#include <godot_cpp/classes/path2d.hpp>
#include <godot_cpp/classes/path3d.hpp>
#include <godot_cpp/classes/path_follow2d.hpp>
#include <godot_cpp/classes/path_follow3d.hpp>
#include <godot_cpp/classes/pck_packer.hpp>
#include <godot_cpp/classes/performance.hpp>
#include <godot_cpp/classes/physical_bone2d.hpp>
#include <godot_cpp/classes/physical_bone3d.hpp>
#include <godot_cpp/classes/physical_bone_simulator3d.hpp>
#include <godot_cpp/classes/physical_sky_material.hpp>
#include <godot_cpp/classes/physics_body2d.hpp>
#include <godot_cpp/classes/physics_body3d.hpp>
#include <godot_cpp/classes/physics_cast_motion_result2d.hpp>
#include <godot_cpp/classes/physics_cast_motion_result3d.hpp>
#include <godot_cpp/classes/physics_collide_shape_result2d.hpp>
#include <godot_cpp/classes/physics_collide_shape_result3d.hpp>
#include <godot_cpp/classes/physics_direct_body_state2d.hpp>
#include <godot_cpp/classes/physics_direct_body_state2d_extension.hpp>
#include <godot_cpp/classes/physics_direct_body_state3d.hpp>
#include <godot_cpp/classes/physics_direct_body_state3d_extension.hpp>
#include <godot_cpp/classes/physics_direct_space_state2d.hpp>
#include <godot_cpp/classes/physics_direct_space_state2d_extension.hpp>
#include <godot_cpp/classes/physics_direct_space_state3d.hpp>
#include <godot_cpp/classes/physics_direct_space_state3d_extension.hpp>
#include <godot_cpp/classes/physics_get_rest_info_result2d.hpp>
#include <godot_cpp/classes/physics_get_rest_info_result3d.hpp>
#include <godot_cpp/classes/physics_intersect_point_result2d.hpp>
#include <godot_cpp/classes/physics_intersect_point_result3d.hpp>
#include <godot_cpp/classes/physics_intersect_ray_result2d.hpp>
#include <godot_cpp/classes/physics_intersect_ray_result3d.hpp>
#include <godot_cpp/classes/physics_intersect_shape_result2d.hpp>
#include <godot_cpp/classes/physics_intersect_shape_result3d.hpp>
#include <godot_cpp/classes/physics_material.hpp>
#include <godot_cpp/classes/physics_point_query_parameters2d.hpp>
#include <godot_cpp/classes/physics_point_query_parameters3d.hpp>
#include <godot_cpp/classes/physics_ray_query_parameters2d.hpp>
#include <godot_cpp/classes/physics_ray_query_parameters3d.hpp>
#include <godot_cpp/classes/physics_server2d.hpp>
#include <godot_cpp/classes/physics_server2d_extension.hpp>
#include <godot_cpp/classes/physics_server2d_manager.hpp>
#include <godot_cpp/classes/physics_server3d.hpp>
#include <godot_cpp/classes/physics_server3d_extension.hpp>
#include <godot_cpp/classes/physics_server3d_manager.hpp>
#include <godot_cpp/classes/physics_server3d_rendering_server_handler.hpp>
#include <godot_cpp/classes/physics_shape_query_parameters2d.hpp>
#include <godot_cpp/classes/physics_shape_query_parameters3d.hpp>
#include <godot_cpp/classes/physics_test_motion_parameters2d.hpp>
#include <godot_cpp/classes/physics_test_motion_parameters3d.hpp>
#include <godot_cpp/classes/physics_test_motion_result2d.hpp>
#include <godot_cpp/classes/physics_test_motion_result3d.hpp>
#include <godot_cpp/classes/pin_joint2d.hpp>
#include <godot_cpp/classes/pin_joint3d.hpp>
#include <godot_cpp/classes/placeholder_cubemap.hpp>
#include <godot_cpp/classes/placeholder_cubemap_array.hpp>
#include <godot_cpp/classes/placeholder_material.hpp>
#include <godot_cpp/classes/placeholder_mesh.hpp>
#include <godot_cpp/classes/placeholder_texture2d.hpp>
#include <godot_cpp/classes/placeholder_texture2d_array.hpp>
#include <godot_cpp/classes/placeholder_texture3d.hpp>
#include <godot_cpp/classes/placeholder_texture_layered.hpp>
#include <godot_cpp/classes/plane_mesh.hpp>
#include <godot_cpp/classes/point_light2d.hpp>
#include <godot_cpp/classes/point_mesh.hpp>
#include <godot_cpp/classes/polygon2d.hpp>
#include <godot_cpp/classes/polygon_occluder3d.hpp>
#include <godot_cpp/classes/polygon_path_finder.hpp>
#include <godot_cpp/classes/popup.hpp>
#include <godot_cpp/classes/popup_menu.hpp>
#include <godot_cpp/classes/popup_panel.hpp>
#include <godot_cpp/classes/portable_compressed_texture2d.hpp>
#include <godot_cpp/classes/primitive_mesh.hpp>
#include <godot_cpp/classes/prism_mesh.hpp>
#include <godot_cpp/classes/procedural_sky_material.hpp>
#include <godot_cpp/classes/progress_bar.hpp>
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/classes/property_tweener.hpp>
#include <godot_cpp/classes/quad_mesh.hpp>
#include <godot_cpp/classes/quad_occluder3d.hpp>
#include <godot_cpp/classes/random_number_generator.hpp>
#include <godot_cpp/classes/range.hpp>
#include <godot_cpp/classes/ray_cast2d.hpp>
#include <godot_cpp/classes/ray_cast3d.hpp>
#include <godot_cpp/classes/rd_acceleration_structure_geometry.hpp>
#include <godot_cpp/classes/rd_acceleration_structure_instance.hpp>
#include <godot_cpp/classes/rd_attachment_format.hpp>
#include <godot_cpp/classes/rd_framebuffer_pass.hpp>
#include <godot_cpp/classes/rd_hit_group.hpp>
#include <godot_cpp/classes/rd_pipeline_color_blend_state.hpp>
#include <godot_cpp/classes/rd_pipeline_color_blend_state_attachment.hpp>
#include <godot_cpp/classes/rd_pipeline_depth_stencil_state.hpp>
#include <godot_cpp/classes/rd_pipeline_multisample_state.hpp>
#include <godot_cpp/classes/rd_pipeline_rasterization_state.hpp>
#include <godot_cpp/classes/rd_pipeline_shader.hpp>
#include <godot_cpp/classes/rd_pipeline_specialization_constant.hpp>
#include <godot_cpp/classes/rd_sampler_state.hpp>
#include <godot_cpp/classes/rd_shader_file.hpp>
#include <godot_cpp/classes/rd_shader_source.hpp>
#include <godot_cpp/classes/rd_shader_spirv.hpp>
#include <godot_cpp/classes/rd_texture_format.hpp>
#include <godot_cpp/classes/rd_texture_view.hpp>
#include <godot_cpp/classes/rd_uniform.hpp>
#include <godot_cpp/classes/rd_vertex_attribute.hpp>
#include <godot_cpp/classes/rectangle_shape2d.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/classes/reference_rect.hpp>
#include <godot_cpp/classes/reflection_probe.hpp>
#include <godot_cpp/classes/reg_ex.hpp>
#include <godot_cpp/classes/reg_ex_match.hpp>
#include <godot_cpp/classes/remote_transform2d.hpp>
#include <godot_cpp/classes/remote_transform3d.hpp>
#include <godot_cpp/classes/render_data.hpp>
#include <godot_cpp/classes/render_data_extension.hpp>
#include <godot_cpp/classes/render_data_rd.hpp>
#include <godot_cpp/classes/render_scene_buffers.hpp>
#include <godot_cpp/classes/render_scene_buffers_configuration.hpp>
#include <godot_cpp/classes/render_scene_buffers_extension.hpp>
#include <godot_cpp/classes/render_scene_buffers_rd.hpp>
#include <godot_cpp/classes/render_scene_data.hpp>
#include <godot_cpp/classes/render_scene_data_extension.hpp>
#include <godot_cpp/classes/render_scene_data_rd.hpp>
#include <godot_cpp/classes/rendering_device.hpp>
#include <godot_cpp/classes/rendering_server.hpp>
#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/classes/resource_format_loader.hpp>
#include <godot_cpp/classes/resource_format_saver.hpp>
#include <godot_cpp/classes/resource_importer.hpp>
#include <godot_cpp/classes/resource_importer_bit_map.hpp>
#include <godot_cpp/classes/resource_importer_bm_font.hpp>
#include <godot_cpp/classes/resource_importer_csv_translation.hpp>
#include <godot_cpp/classes/resource_importer_dynamic_font.hpp>
#include <godot_cpp/classes/resource_importer_image.hpp>
#include <godot_cpp/classes/resource_importer_image_font.hpp>
#include <godot_cpp/classes/resource_importer_layered_texture.hpp>
#include <godot_cpp/classes/resource_importer_mp3.hpp>
#include <godot_cpp/classes/resource_importer_obj.hpp>
#include <godot_cpp/classes/resource_importer_ogg_vorbis.hpp>
#include <godot_cpp/classes/resource_importer_scene.hpp>
#include <godot_cpp/classes/resource_importer_shader_file.hpp>
#include <godot_cpp/classes/resource_importer_streamed_texture.hpp>
#include <godot_cpp/classes/resource_importer_svg.hpp>
#include <godot_cpp/classes/resource_importer_texture.hpp>
#include <godot_cpp/classes/resource_importer_texture_atlas.hpp>
#include <godot_cpp/classes/resource_importer_wav.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/resource_preloader.hpp>
#include <godot_cpp/classes/resource_saver.hpp>
#include <godot_cpp/classes/resource_uid.hpp>
#include <godot_cpp/classes/retarget_modifier3d.hpp>
#include <godot_cpp/classes/ribbon_trail_mesh.hpp>
#include <godot_cpp/classes/rich_text_effect.hpp>
#include <godot_cpp/classes/rich_text_label.hpp>
#include <godot_cpp/classes/rigid_body2d.hpp>
#include <godot_cpp/classes/rigid_body3d.hpp>
#include <godot_cpp/classes/root_motion_view.hpp>
#include <godot_cpp/classes/scene_multiplayer.hpp>
#include <godot_cpp/classes/scene_paint2d_editor.hpp>
#include <godot_cpp/classes/scene_replication_config.hpp>
#include <godot_cpp/classes/scene_state.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/scene_tree_timer.hpp>
#include <godot_cpp/classes/script.hpp>
#include <godot_cpp/classes/script_backtrace.hpp>
#include <godot_cpp/classes/script_create_dialog.hpp>
#include <godot_cpp/classes/script_editor.hpp>
#include <godot_cpp/classes/script_editor_base.hpp>
#include <godot_cpp/classes/script_extension.hpp>
#include <godot_cpp/classes/script_language.hpp>
#include <godot_cpp/classes/script_language_extension.hpp>
#include <godot_cpp/classes/scroll_bar.hpp>
#include <godot_cpp/classes/scroll_container.hpp>
#include <godot_cpp/classes/segment_shape2d.hpp>
#include <godot_cpp/classes/semaphore.hpp>
#include <godot_cpp/classes/separation_ray_shape2d.hpp>
#include <godot_cpp/classes/separation_ray_shape3d.hpp>
#include <godot_cpp/classes/separator.hpp>
#include <godot_cpp/classes/shader.hpp>
#include <godot_cpp/classes/shader_globals_override.hpp>
#include <godot_cpp/classes/shader_include.hpp>
#include <godot_cpp/classes/shader_include_db.hpp>
#include <godot_cpp/classes/shader_material.hpp>
#include <godot_cpp/classes/shape2d.hpp>
#include <godot_cpp/classes/shape3d.hpp>
#include <godot_cpp/classes/shape_cast2d.hpp>
#include <godot_cpp/classes/shape_cast3d.hpp>
#include <godot_cpp/classes/shortcut.hpp>
#include <godot_cpp/classes/skeleton2d.hpp>
#include <godot_cpp/classes/skeleton3d.hpp>
#include <godot_cpp/classes/skeleton_ik3d.hpp>
#include <godot_cpp/classes/skeleton_modification2d.hpp>
#include <godot_cpp/classes/skeleton_modification2d_jiggle.hpp>
#include <godot_cpp/classes/skeleton_modification2d_look_at.hpp>
#include <godot_cpp/classes/skeleton_modification2d_physical_bones.hpp>
#include <godot_cpp/classes/skeleton_modification2d_stack_holder.hpp>
#include <godot_cpp/classes/skeleton_modification2d_two_bone_ik.hpp>
#include <godot_cpp/classes/skeleton_modification2dccdik.hpp>
#include <godot_cpp/classes/skeleton_modification2dfabrik.hpp>
#include <godot_cpp/classes/skeleton_modification_stack2d.hpp>
#include <godot_cpp/classes/skeleton_modifier3d.hpp>
#include <godot_cpp/classes/skeleton_profile.hpp>
#include <godot_cpp/classes/skeleton_profile_humanoid.hpp>
#include <godot_cpp/classes/skin.hpp>
#include <godot_cpp/classes/skin_reference.hpp>
#include <godot_cpp/classes/sky.hpp>
#include <godot_cpp/classes/slider.hpp>
#include <godot_cpp/classes/slider_joint3d.hpp>
#include <godot_cpp/classes/socket_server.hpp>
#include <godot_cpp/classes/soft_body3d.hpp>
#include <godot_cpp/classes/sphere_mesh.hpp>
#include <godot_cpp/classes/sphere_occluder3d.hpp>
#include <godot_cpp/classes/sphere_shape3d.hpp>
#include <godot_cpp/classes/spin_box.hpp>
#include <godot_cpp/classes/spline_ik3d.hpp>
#include <godot_cpp/classes/split_container.hpp>
#include <godot_cpp/classes/spot_light3d.hpp>
#include <godot_cpp/classes/spring_arm3d.hpp>
#include <godot_cpp/classes/spring_bone_collision3d.hpp>
#include <godot_cpp/classes/spring_bone_collision_capsule3d.hpp>
#include <godot_cpp/classes/spring_bone_collision_plane3d.hpp>
#include <godot_cpp/classes/spring_bone_collision_sphere3d.hpp>
#include <godot_cpp/classes/spring_bone_simulator3d.hpp>
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/sprite3d.hpp>
#include <godot_cpp/classes/sprite_base3d.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>
#include <godot_cpp/classes/static_body2d.hpp>
#include <godot_cpp/classes/static_body3d.hpp>
#include <godot_cpp/classes/status_indicator.hpp>
#include <godot_cpp/classes/stream_peer.hpp>
#include <godot_cpp/classes/stream_peer_buffer.hpp>
#include <godot_cpp/classes/stream_peer_extension.hpp>
#include <godot_cpp/classes/stream_peer_gzip.hpp>
#include <godot_cpp/classes/stream_peer_socket.hpp>
#include <godot_cpp/classes/stream_peer_tcp.hpp>
#include <godot_cpp/classes/stream_peer_tls.hpp>
#include <godot_cpp/classes/stream_peer_uds.hpp>
#include <godot_cpp/classes/streamed_texture2d.hpp>
#include <godot_cpp/classes/style_box.hpp>
#include <godot_cpp/classes/style_box_empty.hpp>
#include <godot_cpp/classes/style_box_flat.hpp>
#include <godot_cpp/classes/style_box_line.hpp>
#include <godot_cpp/classes/style_box_texture.hpp>
#include <godot_cpp/classes/sub_viewport.hpp>
#include <godot_cpp/classes/sub_viewport_container.hpp>
#include <godot_cpp/classes/subtween_tweener.hpp>
#include <godot_cpp/classes/surface_tool.hpp>
#include <godot_cpp/classes/syntax_highlighter.hpp>
#include <godot_cpp/classes/system_font.hpp>
#include <godot_cpp/classes/tab_bar.hpp>
#include <godot_cpp/classes/tab_container.hpp>
#include <godot_cpp/classes/tcp_server.hpp>
#include <godot_cpp/classes/text_edit.hpp>
#include <godot_cpp/classes/text_line.hpp>
#include <godot_cpp/classes/text_mesh.hpp>
#include <godot_cpp/classes/text_paragraph.hpp>
#include <godot_cpp/classes/text_server.hpp>
#include <godot_cpp/classes/text_server_advanced.hpp>
#include <godot_cpp/classes/text_server_dummy.hpp>
#include <godot_cpp/classes/text_server_extension.hpp>
#include <godot_cpp/classes/text_server_manager.hpp>
#include <godot_cpp/classes/texture.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/classes/texture2d_array.hpp>
#include <godot_cpp/classes/texture2d_array_rd.hpp>
#include <godot_cpp/classes/texture2drd.hpp>
#include <godot_cpp/classes/texture3d.hpp>
#include <godot_cpp/classes/texture3drd.hpp>
#include <godot_cpp/classes/texture_button.hpp>
#include <godot_cpp/classes/texture_cubemap_array_rd.hpp>
#include <godot_cpp/classes/texture_cubemap_rd.hpp>
#include <godot_cpp/classes/texture_layered.hpp>
#include <godot_cpp/classes/texture_layered_rd.hpp>
#include <godot_cpp/classes/texture_progress_bar.hpp>
#include <godot_cpp/classes/texture_rect.hpp>
#include <godot_cpp/classes/texture_streaming.hpp>
#include <godot_cpp/classes/theme.hpp>
#include <godot_cpp/classes/theme_db.hpp>
#include <godot_cpp/classes/thread.hpp>
#include <godot_cpp/classes/tile_data.hpp>
#include <godot_cpp/classes/tile_map.hpp>
#include <godot_cpp/classes/tile_map_layer.hpp>
#include <godot_cpp/classes/tile_map_pattern.hpp>
#include <godot_cpp/classes/tile_set.hpp>
#include <godot_cpp/classes/tile_set_atlas_source.hpp>
#include <godot_cpp/classes/tile_set_scenes_collection_source.hpp>
#include <godot_cpp/classes/tile_set_source.hpp>
#include <godot_cpp/classes/time.hpp>
#include <godot_cpp/classes/timer.hpp>
#include <godot_cpp/classes/tls_options.hpp>
#include <godot_cpp/classes/torus_mesh.hpp>
#include <godot_cpp/classes/touch_screen_button.hpp>
#include <godot_cpp/classes/trail3d.hpp>
#include <godot_cpp/classes/translation.hpp>
#include <godot_cpp/classes/translation_domain.hpp>
#include <godot_cpp/classes/translation_server.hpp>
#include <godot_cpp/classes/tree.hpp>
#include <godot_cpp/classes/tree_item.hpp>
#include <godot_cpp/classes/triangle_mesh.hpp>
#include <godot_cpp/classes/tube_trail_mesh.hpp>
#include <godot_cpp/classes/tween.hpp>
#include <godot_cpp/classes/tweener.hpp>
#include <godot_cpp/classes/two_bone_ik3d.hpp>
#include <godot_cpp/classes/udp_server.hpp>
#include <godot_cpp/classes/uds_server.hpp>
#include <godot_cpp/classes/undo_redo.hpp>
#include <godot_cpp/classes/uniform_set_cache_rd.hpp>
#include <godot_cpp/classes/upnp.hpp>
#include <godot_cpp/classes/upnp_device.hpp>
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/classes/v_flow_container.hpp>
#include <godot_cpp/classes/v_scroll_bar.hpp>
#include <godot_cpp/classes/v_separator.hpp>
#include <godot_cpp/classes/v_slider.hpp>
#include <godot_cpp/classes/v_split_container.hpp>
#include <godot_cpp/classes/vehicle_body3d.hpp>
#include <godot_cpp/classes/vehicle_wheel3d.hpp>
#include <godot_cpp/classes/video_stream.hpp>
#include <godot_cpp/classes/video_stream_playback.hpp>
#include <godot_cpp/classes/video_stream_player.hpp>
#include <godot_cpp/classes/video_stream_theora.hpp>
#include <godot_cpp/classes/viewport.hpp>
#include <godot_cpp/classes/viewport_texture.hpp>
#include <godot_cpp/classes/virtual_joystick.hpp>
#include <godot_cpp/classes/visible_on_screen_enabler2d.hpp>
#include <godot_cpp/classes/visible_on_screen_enabler3d.hpp>
#include <godot_cpp/classes/visible_on_screen_notifier2d.hpp>
#include <godot_cpp/classes/visible_on_screen_notifier3d.hpp>
#include <godot_cpp/classes/visual_instance3d.hpp>
#include <godot_cpp/classes/visual_shader.hpp>
#include <godot_cpp/classes/visual_shader_group.hpp>
#include <godot_cpp/classes/visual_shader_node.hpp>
#include <godot_cpp/classes/visual_shader_node_billboard.hpp>
#include <godot_cpp/classes/visual_shader_node_boolean_constant.hpp>
#include <godot_cpp/classes/visual_shader_node_boolean_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_clamp.hpp>
#include <godot_cpp/classes/visual_shader_node_color_constant.hpp>
#include <godot_cpp/classes/visual_shader_node_color_func.hpp>
#include <godot_cpp/classes/visual_shader_node_color_op.hpp>
#include <godot_cpp/classes/visual_shader_node_color_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_comment.hpp>
#include <godot_cpp/classes/visual_shader_node_compare.hpp>
#include <godot_cpp/classes/visual_shader_node_constant.hpp>
#include <godot_cpp/classes/visual_shader_node_cubemap.hpp>
#include <godot_cpp/classes/visual_shader_node_cubemap_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_curve_texture.hpp>
#include <godot_cpp/classes/visual_shader_node_curve_xyz_texture.hpp>
#include <godot_cpp/classes/visual_shader_node_custom.hpp>
#include <godot_cpp/classes/visual_shader_node_derivative_func.hpp>
#include <godot_cpp/classes/visual_shader_node_determinant.hpp>
#include <godot_cpp/classes/visual_shader_node_distance_fade.hpp>
#include <godot_cpp/classes/visual_shader_node_dot_product.hpp>
#include <godot_cpp/classes/visual_shader_node_expression.hpp>
#include <godot_cpp/classes/visual_shader_node_face_forward.hpp>
#include <godot_cpp/classes/visual_shader_node_float_constant.hpp>
#include <godot_cpp/classes/visual_shader_node_float_func.hpp>
#include <godot_cpp/classes/visual_shader_node_float_op.hpp>
#include <godot_cpp/classes/visual_shader_node_float_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_frame.hpp>
#include <godot_cpp/classes/visual_shader_node_fresnel.hpp>
#include <godot_cpp/classes/visual_shader_node_global_expression.hpp>
#include <godot_cpp/classes/visual_shader_node_group.hpp>
#include <godot_cpp/classes/visual_shader_node_group_base.hpp>
#include <godot_cpp/classes/visual_shader_node_group_input.hpp>
#include <godot_cpp/classes/visual_shader_node_group_output.hpp>
#include <godot_cpp/classes/visual_shader_node_if.hpp>
#include <godot_cpp/classes/visual_shader_node_input.hpp>
#include <godot_cpp/classes/visual_shader_node_int_constant.hpp>
#include <godot_cpp/classes/visual_shader_node_int_func.hpp>
#include <godot_cpp/classes/visual_shader_node_int_op.hpp>
#include <godot_cpp/classes/visual_shader_node_int_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_is.hpp>
#include <godot_cpp/classes/visual_shader_node_linear_scene_depth.hpp>
#include <godot_cpp/classes/visual_shader_node_mix.hpp>
#include <godot_cpp/classes/visual_shader_node_multiply_add.hpp>
#include <godot_cpp/classes/visual_shader_node_outer_product.hpp>
#include <godot_cpp/classes/visual_shader_node_output.hpp>
#include <godot_cpp/classes/visual_shader_node_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_parameter_ref.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_accelerator.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_box_emitter.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_cone_velocity.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_emit.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_emitter.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_mesh_emitter.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_multiply_by_axis_angle.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_output.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_randomness.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_ring_emitter.hpp>
#include <godot_cpp/classes/visual_shader_node_particle_sphere_emitter.hpp>
#include <godot_cpp/classes/visual_shader_node_proximity_fade.hpp>
#include <godot_cpp/classes/visual_shader_node_random_range.hpp>
#include <godot_cpp/classes/visual_shader_node_remap.hpp>
#include <godot_cpp/classes/visual_shader_node_reroute.hpp>
#include <godot_cpp/classes/visual_shader_node_resizable_base.hpp>
#include <godot_cpp/classes/visual_shader_node_rotation_by_axis.hpp>
#include <godot_cpp/classes/visual_shader_node_sample3d.hpp>
#include <godot_cpp/classes/visual_shader_node_screen_normal_world_space.hpp>
#include <godot_cpp/classes/visual_shader_node_screen_uv_to_sdf.hpp>
#include <godot_cpp/classes/visual_shader_node_sdf_raymarch.hpp>
#include <godot_cpp/classes/visual_shader_node_sdf_to_screen_uv.hpp>
#include <godot_cpp/classes/visual_shader_node_smooth_step.hpp>
#include <godot_cpp/classes/visual_shader_node_step.hpp>
#include <godot_cpp/classes/visual_shader_node_switch.hpp>
#include <godot_cpp/classes/visual_shader_node_texture.hpp>
#include <godot_cpp/classes/visual_shader_node_texture2d_array.hpp>
#include <godot_cpp/classes/visual_shader_node_texture2d_array_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_texture2d_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_texture3d.hpp>
#include <godot_cpp/classes/visual_shader_node_texture3d_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_texture_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_texture_parameter_triplanar.hpp>
#include <godot_cpp/classes/visual_shader_node_texture_sdf.hpp>
#include <godot_cpp/classes/visual_shader_node_texture_sdf_normal.hpp>
#include <godot_cpp/classes/visual_shader_node_transform_compose.hpp>
#include <godot_cpp/classes/visual_shader_node_transform_constant.hpp>
#include <godot_cpp/classes/visual_shader_node_transform_decompose.hpp>
#include <godot_cpp/classes/visual_shader_node_transform_func.hpp>
#include <godot_cpp/classes/visual_shader_node_transform_op.hpp>
#include <godot_cpp/classes/visual_shader_node_transform_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_transform_vec_mult.hpp>
#include <godot_cpp/classes/visual_shader_node_u_int_constant.hpp>
#include <godot_cpp/classes/visual_shader_node_u_int_func.hpp>
#include <godot_cpp/classes/visual_shader_node_u_int_op.hpp>
#include <godot_cpp/classes/visual_shader_node_u_int_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_uv_func.hpp>
#include <godot_cpp/classes/visual_shader_node_uv_polar_coord.hpp>
#include <godot_cpp/classes/visual_shader_node_varying.hpp>
#include <godot_cpp/classes/visual_shader_node_varying_getter.hpp>
#include <godot_cpp/classes/visual_shader_node_varying_setter.hpp>
#include <godot_cpp/classes/visual_shader_node_vec2_constant.hpp>
#include <godot_cpp/classes/visual_shader_node_vec2_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_vec3_constant.hpp>
#include <godot_cpp/classes/visual_shader_node_vec3_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_vec4_constant.hpp>
#include <godot_cpp/classes/visual_shader_node_vec4_parameter.hpp>
#include <godot_cpp/classes/visual_shader_node_vector_base.hpp>
#include <godot_cpp/classes/visual_shader_node_vector_compose.hpp>
#include <godot_cpp/classes/visual_shader_node_vector_decompose.hpp>
#include <godot_cpp/classes/visual_shader_node_vector_distance.hpp>
#include <godot_cpp/classes/visual_shader_node_vector_func.hpp>
#include <godot_cpp/classes/visual_shader_node_vector_len.hpp>
#include <godot_cpp/classes/visual_shader_node_vector_op.hpp>
#include <godot_cpp/classes/visual_shader_node_vector_refract.hpp>
#include <godot_cpp/classes/visual_shader_node_world_position_from_depth.hpp>
#include <godot_cpp/classes/voxel_gi.hpp>
#include <godot_cpp/classes/voxel_gi_data.hpp>
#include <godot_cpp/classes/weak_ref.hpp>
#include <godot_cpp/classes/web_rtc_data_channel.hpp>
#include <godot_cpp/classes/web_rtc_data_channel_extension.hpp>
#include <godot_cpp/classes/web_rtc_multiplayer_peer.hpp>
#include <godot_cpp/classes/web_rtc_peer_connection.hpp>
#include <godot_cpp/classes/web_rtc_peer_connection_extension.hpp>
#include <godot_cpp/classes/web_socket_multiplayer_peer.hpp>
#include <godot_cpp/classes/web_socket_peer.hpp>
#include <godot_cpp/classes/web_xr_interface.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/classes/worker_thread_pool.hpp>
#include <godot_cpp/classes/world2d.hpp>
#include <godot_cpp/classes/world3d.hpp>
#include <godot_cpp/classes/world_boundary_shape2d.hpp>
#include <godot_cpp/classes/world_boundary_shape3d.hpp>
#include <godot_cpp/classes/world_environment.hpp>
#include <godot_cpp/classes/x509_certificate.hpp>
#include <godot_cpp/classes/xml_parser.hpp>
#include <godot_cpp/classes/xr_anchor3d.hpp>
#include <godot_cpp/classes/xr_body_modifier3d.hpp>
#include <godot_cpp/classes/xr_body_tracker.hpp>
#include <godot_cpp/classes/xr_camera3d.hpp>
#include <godot_cpp/classes/xr_controller3d.hpp>
#include <godot_cpp/classes/xr_controller_tracker.hpp>
#include <godot_cpp/classes/xr_face_modifier3d.hpp>
#include <godot_cpp/classes/xr_face_tracker.hpp>
#include <godot_cpp/classes/xr_hand_modifier3d.hpp>
#include <godot_cpp/classes/xr_hand_tracker.hpp>
#include <godot_cpp/classes/xr_interface.hpp>
#include <godot_cpp/classes/xr_interface_extension.hpp>
#include <godot_cpp/classes/xr_node3d.hpp>
#include <godot_cpp/classes/xr_origin3d.hpp>
#include <godot_cpp/classes/xr_pose.hpp>
#include <godot_cpp/classes/xr_positional_tracker.hpp>
#include <godot_cpp/classes/xr_server.hpp>
#include <godot_cpp/classes/xr_tracker.hpp>
#include <godot_cpp/classes/xrvrs.hpp>
#include <godot_cpp/classes/zip_packer.hpp>
#include <godot_cpp/classes/zip_reader.hpp>
#include <godot_cpp/core/gdextension_interface_loader.hpp>
#include <godot_cpp/core/version.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/builtin_types.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>
#include <godot_cpp/variant/packed_color_array.hpp>
#include <godot_cpp/variant/packed_float32_array.hpp>
#include <godot_cpp/variant/packed_float64_array.hpp>
#include <godot_cpp/variant/packed_int32_array.hpp>
#include <godot_cpp/variant/packed_int64_array.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>
#include <godot_cpp/variant/packed_vector2_array.hpp>
#include <godot_cpp/variant/packed_vector3_array.hpp>
#include <godot_cpp/variant/packed_vector4_array.hpp>
#include <godot_cpp/variant/rid.hpp>
#include <godot_cpp/variant/signal.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/string_name.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/editor_plugin_registration.hpp>
#include <godot_cpp/classes/wrapped.hpp>
#include <godot_cpp/core/binder_common.hpp>
#include <godot_cpp/core/builtin_ptrcall.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>
#include <godot_cpp/core/math.hpp>
#include "godot_cpp/core/math_defs.hpp"
#include <godot_cpp/core/memory.hpp>
#include <godot_cpp/core/method_bind.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/core/print_string.hpp>
#include <godot_cpp/godot.hpp>
#include <godot_cpp/templates/hash_map.hpp>
#include <godot_cpp/templates/hashfuncs.hpp>
#include <godot_cpp/templates/vector.hpp>
#include <godot_cpp/thirdparty/misc/ok_color.h>
#include <godot_cpp/variant/aabb.hpp>
#include <godot_cpp/variant/basis.hpp>
#include <godot_cpp/variant/callable_custom.hpp>
#include <godot_cpp/variant/callable_method_pointer.hpp>
#include <godot_cpp/variant/char_string.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/plane.hpp>
#include <godot_cpp/variant/projection.hpp>
#include <godot_cpp/variant/quaternion.hpp>
#include <godot_cpp/variant/rect2.hpp>
#include <godot_cpp/variant/rect2i.hpp>
#include <godot_cpp/variant/transform2d.hpp>
#include <godot_cpp/variant/transform3d.hpp>
#include <godot_cpp/variant/variant.hpp>
#include <godot_cpp/variant/variant_internal.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/vector2i.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <godot_cpp/variant/vector3i.hpp>
#include <godot_cpp/variant/vector4.hpp>
#include <godot_cpp/variant/vector4i.hpp>

export module godot;

template <class T> using unnamed_enum = T;

export using ::GDExtensionBool;
export using ::GDExtensionCallError;
export using ::GDExtensionCallErrorType;
export using ::GDExtensionCallableCustomCall;
export using ::GDExtensionCallableCustomEqual;
export using ::GDExtensionCallableCustomFree;
export using ::GDExtensionCallableCustomGetArgumentCount;
export using ::GDExtensionCallableCustomHash;
export using ::GDExtensionCallableCustomInfo2;
export using ::GDExtensionCallableCustomInfo;
export using ::GDExtensionCallableCustomIsValid;
export using ::GDExtensionCallableCustomLessThan;
export using ::GDExtensionCallableCustomToString;
export using ::GDExtensionClassCallVirtual;
export using ::GDExtensionClassCallVirtualWithData;
export using ::GDExtensionClassConstructor;
export using ::GDExtensionClassCreateInstance2;
export using ::GDExtensionClassCreateInstance3;
export using ::GDExtensionClassCreateInstance;
export using ::GDExtensionClassCreationInfo2;
export using ::GDExtensionClassCreationInfo3;
export using ::GDExtensionClassCreationInfo4;
export using ::GDExtensionClassCreationInfo5;
export using ::GDExtensionClassCreationInfo6;
export using ::GDExtensionClassCreationInfo;
export using ::GDExtensionClassFreeInstance;
export using ::GDExtensionClassFreePropertyList2;
export using ::GDExtensionClassFreePropertyList;
export using ::GDExtensionClassGet;
export using ::GDExtensionClassGetPropertyList;
export using ::GDExtensionClassGetRID;
export using ::GDExtensionClassGetVirtual2;
export using ::GDExtensionClassGetVirtual;
export using ::GDExtensionClassGetVirtualCallData2;
export using ::GDExtensionClassGetVirtualCallData;
export using ::GDExtensionClassInstancePtr;
export using ::GDExtensionClassLibraryPtr;
export using ::GDExtensionClassMethodArgumentMetadata;
export using ::GDExtensionClassMethodCall;
export using ::GDExtensionClassMethodFlags;
export using ::GDExtensionClassMethodInfo;
export using ::GDExtensionClassMethodPtrCall;
export using ::GDExtensionClassMethodValidatedCall;
export using ::GDExtensionClassNotification2;
export using ::GDExtensionClassNotification;
export using ::GDExtensionClassPropertyCanRevert;
export using ::GDExtensionClassPropertyGetRevert;
export using ::GDExtensionClassRecreateInstance;
export using ::GDExtensionClassReference;
export using ::GDExtensionClassSet;
export using ::GDExtensionClassToString;
export using ::GDExtensionClassUnreference;
export using ::GDExtensionClassValidateProperty;
export using ::GDExtensionClassVirtualMethodInfo;
export using ::GDExtensionConstObjectPtr;
export using ::GDExtensionConstRefPtr;
export using ::GDExtensionConstStringNamePtr;
export using ::GDExtensionConstStringPtr;
export using ::GDExtensionConstTypePtr;
export using ::GDExtensionConstVariantPtr;
export using ::GDExtensionDeinitializeCallback;
export using ::GDExtensionEditorGetClassesUsedCallback;
export using ::GDExtensionGodotVersion2;
export using ::GDExtensionGodotVersion;
export using ::GDExtensionInitialization;
export using ::GDExtensionInitializationFunction;
export using ::GDExtensionInitializationLevel;
export using ::GDExtensionInitializeCallback;
export using ::GDExtensionInstanceBindingCallbacks;
export using ::GDExtensionInstanceBindingCreateCallback;
export using ::GDExtensionInstanceBindingFreeCallback;
export using ::GDExtensionInstanceBindingReferenceCallback;
export using ::GDExtensionInt;
export using ::GDExtensionInterfaceArrayOperatorIndex;
export using ::GDExtensionInterfaceArrayOperatorIndexConst;
export using ::GDExtensionInterfaceArrayRef;
export using ::GDExtensionInterfaceArraySetTyped;
export using ::GDExtensionInterfaceCallableCustomCreate2;
export using ::GDExtensionInterfaceCallableCustomCreate;
export using ::GDExtensionInterfaceCallableCustomGetUserdata;
export using ::GDExtensionInterfaceClassdbConstructObject2;
export using ::GDExtensionInterfaceClassdbConstructObject3;
export using ::GDExtensionInterfaceClassdbConstructObject;
export using ::GDExtensionInterfaceClassdbGetClassTag;
export using ::GDExtensionInterfaceClassdbGetMethodBind;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClass2;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClass3;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClass4;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClass5;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClass6;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClass;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClassIntegerConstant;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClassMethod;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClassProperty;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClassPropertyGroup;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClassPropertyIndexed;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClassPropertySubgroup;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClassSignal;
export using ::GDExtensionInterfaceClassdbRegisterExtensionClassVirtualMethod;
export using ::GDExtensionInterfaceClassdbUnregisterExtensionClass;
export using ::GDExtensionInterfaceDictionaryOperatorIndex;
export using ::GDExtensionInterfaceDictionaryOperatorIndexConst;
export using ::GDExtensionInterfaceDictionarySetTyped;
export using ::GDExtensionInterfaceEditorAddPlugin;
export using ::GDExtensionInterfaceEditorHelpLoadXmlFromUtf8Chars;
export using ::GDExtensionInterfaceEditorHelpLoadXmlFromUtf8CharsAndLen;
export using ::GDExtensionInterfaceEditorRegisterGetClassesUsedCallback;
export using ::GDExtensionInterfaceEditorRemovePlugin;
export using ::GDExtensionInterfaceFileAccessGetBuffer;
export using ::GDExtensionInterfaceFileAccessStoreBuffer;
export using ::GDExtensionInterfaceFunctionPtr;
export using ::GDExtensionInterfaceGetGodotVersion2;
export using ::GDExtensionInterfaceGetGodotVersion;
export using ::GDExtensionInterfaceGetLibraryPath;
export using ::GDExtensionInterfaceGetNativeStructSize;
export using ::GDExtensionInterfaceGetProcAddress;
export using ::GDExtensionInterfaceGetVariantFromTypeConstructor;
export using ::GDExtensionInterfaceGetVariantToTypeConstructor;
export using ::GDExtensionInterfaceGlobalGetSingleton;
export using ::GDExtensionInterfaceImagePtr;
export using ::GDExtensionInterfaceImagePtrw;
export using ::GDExtensionInterfaceMemAlloc2;
export using ::GDExtensionInterfaceMemAlloc;
export using ::GDExtensionInterfaceMemFree2;
export using ::GDExtensionInterfaceMemFree;
export using ::GDExtensionInterfaceMemRealloc2;
export using ::GDExtensionInterfaceMemRealloc;
export using ::GDExtensionInterfaceObjectCallScriptMethod;
export using ::GDExtensionInterfaceObjectCastTo;
export using ::GDExtensionInterfaceObjectDestroy;
export using ::GDExtensionInterfaceObjectFreeInstanceBinding;
export using ::GDExtensionInterfaceObjectGetClassName;
export using ::GDExtensionInterfaceObjectGetInstanceBinding;
export using ::GDExtensionInterfaceObjectGetInstanceFromId;
export using ::GDExtensionInterfaceObjectGetInstanceId;
export using ::GDExtensionInterfaceObjectGetScriptInstance;
export using ::GDExtensionInterfaceObjectHasScriptMethod;
export using ::GDExtensionInterfaceObjectMethodBindCall;
export using ::GDExtensionInterfaceObjectMethodBindPtrcall;
export using ::GDExtensionInterfaceObjectSetInstance;
export using ::GDExtensionInterfaceObjectSetInstanceBinding;
export using ::GDExtensionInterfaceObjectSetScriptInstance;
export using ::GDExtensionInterfacePackedByteArrayOperatorIndex;
export using ::GDExtensionInterfacePackedByteArrayOperatorIndexConst;
export using ::GDExtensionInterfacePackedColorArrayOperatorIndex;
export using ::GDExtensionInterfacePackedColorArrayOperatorIndexConst;
export using ::GDExtensionInterfacePackedFloat32ArrayOperatorIndex;
export using ::GDExtensionInterfacePackedFloat32ArrayOperatorIndexConst;
export using ::GDExtensionInterfacePackedFloat64ArrayOperatorIndex;
export using ::GDExtensionInterfacePackedFloat64ArrayOperatorIndexConst;
export using ::GDExtensionInterfacePackedInt32ArrayOperatorIndex;
export using ::GDExtensionInterfacePackedInt32ArrayOperatorIndexConst;
export using ::GDExtensionInterfacePackedInt64ArrayOperatorIndex;
export using ::GDExtensionInterfacePackedInt64ArrayOperatorIndexConst;
export using ::GDExtensionInterfacePackedStringArrayOperatorIndex;
export using ::GDExtensionInterfacePackedStringArrayOperatorIndexConst;
export using ::GDExtensionInterfacePackedVector2ArrayOperatorIndex;
export using ::GDExtensionInterfacePackedVector2ArrayOperatorIndexConst;
export using ::GDExtensionInterfacePackedVector3ArrayOperatorIndex;
export using ::GDExtensionInterfacePackedVector3ArrayOperatorIndexConst;
export using ::GDExtensionInterfacePackedVector4ArrayOperatorIndex;
export using ::GDExtensionInterfacePackedVector4ArrayOperatorIndexConst;
export using ::GDExtensionInterfacePlaceholderScriptInstanceCreate;
export using ::GDExtensionInterfacePlaceholderScriptInstanceUpdate;
export using ::GDExtensionInterfacePrintError;
export using ::GDExtensionInterfacePrintErrorWithMessage;
export using ::GDExtensionInterfacePrintScriptError;
export using ::GDExtensionInterfacePrintScriptErrorWithMessage;
export using ::GDExtensionInterfacePrintWarning;
export using ::GDExtensionInterfacePrintWarningWithMessage;
export using ::GDExtensionInterfaceRefGetObject;
export using ::GDExtensionInterfaceRefSetObject;
export using ::GDExtensionInterfaceRegisterMainLoopCallbacks;
export using ::GDExtensionInterfaceScriptInstanceCreate2;
export using ::GDExtensionInterfaceScriptInstanceCreate3;
export using ::GDExtensionInterfaceScriptInstanceCreate;
export using ::GDExtensionInterfaceStringNameNewWithLatin1Chars;
export using ::GDExtensionInterfaceStringNameNewWithUtf8Chars;
export using ::GDExtensionInterfaceStringNameNewWithUtf8CharsAndLen;
export using ::GDExtensionInterfaceStringNewWithLatin1Chars;
export using ::GDExtensionInterfaceStringNewWithLatin1CharsAndLen;
export using ::GDExtensionInterfaceStringNewWithUtf16Chars;
export using ::GDExtensionInterfaceStringNewWithUtf16CharsAndLen2;
export using ::GDExtensionInterfaceStringNewWithUtf16CharsAndLen;
export using ::GDExtensionInterfaceStringNewWithUtf32Chars;
export using ::GDExtensionInterfaceStringNewWithUtf32CharsAndLen;
export using ::GDExtensionInterfaceStringNewWithUtf8Chars;
export using ::GDExtensionInterfaceStringNewWithUtf8CharsAndLen2;
export using ::GDExtensionInterfaceStringNewWithUtf8CharsAndLen;
export using ::GDExtensionInterfaceStringNewWithWideChars;
export using ::GDExtensionInterfaceStringNewWithWideCharsAndLen;
export using ::GDExtensionInterfaceStringOperatorIndex;
export using ::GDExtensionInterfaceStringOperatorIndexConst;
export using ::GDExtensionInterfaceStringOperatorPlusEqC32str;
export using ::GDExtensionInterfaceStringOperatorPlusEqChar;
export using ::GDExtensionInterfaceStringOperatorPlusEqCstr;
export using ::GDExtensionInterfaceStringOperatorPlusEqString;
export using ::GDExtensionInterfaceStringOperatorPlusEqWcstr;
export using ::GDExtensionInterfaceStringResize;
export using ::GDExtensionInterfaceStringToLatin1Chars;
export using ::GDExtensionInterfaceStringToUtf16Chars;
export using ::GDExtensionInterfaceStringToUtf32Chars;
export using ::GDExtensionInterfaceStringToUtf8Chars;
export using ::GDExtensionInterfaceStringToWideChars;
export using ::GDExtensionInterfaceVariantBooleanize;
export using ::GDExtensionInterfaceVariantCall;
export using ::GDExtensionInterfaceVariantCallStatic;
export using ::GDExtensionInterfaceVariantCanConvert;
export using ::GDExtensionInterfaceVariantCanConvertStrict;
export using ::GDExtensionInterfaceVariantConstruct;
export using ::GDExtensionInterfaceVariantDestroy;
export using ::GDExtensionInterfaceVariantDuplicate;
export using ::GDExtensionInterfaceVariantEvaluate;
export using ::GDExtensionInterfaceVariantGet;
export using ::GDExtensionInterfaceVariantGetConstantValue;
export using ::GDExtensionInterfaceVariantGetIndexed;
export using ::GDExtensionInterfaceVariantGetKeyed;
export using ::GDExtensionInterfaceVariantGetNamed;
export using ::GDExtensionInterfaceVariantGetObjectInstanceId;
export using ::GDExtensionInterfaceVariantGetPtrBuiltinMethod;
export using ::GDExtensionInterfaceVariantGetPtrConstructor;
export using ::GDExtensionInterfaceVariantGetPtrDestructor;
export using ::GDExtensionInterfaceVariantGetPtrGetter;
export using ::GDExtensionInterfaceVariantGetPtrIndexedGetter;
export using ::GDExtensionInterfaceVariantGetPtrIndexedSetter;
export using ::GDExtensionInterfaceVariantGetPtrInternalGetter;
export using ::GDExtensionInterfaceVariantGetPtrKeyedChecker;
export using ::GDExtensionInterfaceVariantGetPtrKeyedGetter;
export using ::GDExtensionInterfaceVariantGetPtrKeyedSetter;
export using ::GDExtensionInterfaceVariantGetPtrOperatorEvaluator;
export using ::GDExtensionInterfaceVariantGetPtrSetter;
export using ::GDExtensionInterfaceVariantGetPtrUtilityFunction;
export using ::GDExtensionInterfaceVariantGetType;
export using ::GDExtensionInterfaceVariantGetTypeByName;
export using ::GDExtensionInterfaceVariantGetTypeName;
export using ::GDExtensionInterfaceVariantHasKey;
export using ::GDExtensionInterfaceVariantHasMember;
export using ::GDExtensionInterfaceVariantHasMethod;
export using ::GDExtensionInterfaceVariantHash;
export using ::GDExtensionInterfaceVariantHashCompare;
export using ::GDExtensionInterfaceVariantIterGet;
export using ::GDExtensionInterfaceVariantIterInit;
export using ::GDExtensionInterfaceVariantIterNext;
export using ::GDExtensionInterfaceVariantNewCopy;
export using ::GDExtensionInterfaceVariantNewNil;
export using ::GDExtensionInterfaceVariantRecursiveHash;
export using ::GDExtensionInterfaceVariantSet;
export using ::GDExtensionInterfaceVariantSetIndexed;
export using ::GDExtensionInterfaceVariantSetKeyed;
export using ::GDExtensionInterfaceVariantSetNamed;
export using ::GDExtensionInterfaceVariantStringify;
export using ::GDExtensionInterfaceWorkerThreadPoolAddNativeGroupTask;
export using ::GDExtensionInterfaceWorkerThreadPoolAddNativeTask;
export using ::GDExtensionInterfaceXmlParserOpenBuffer;
export using ::GDExtensionMainLoopCallbacks;
export using ::GDExtensionMainLoopFrameCallback;
export using ::GDExtensionMainLoopShutdownCallback;
export using ::GDExtensionMainLoopStartupCallback;
export using ::GDExtensionMethodBindPtr;
export using ::GDExtensionMethodInfo;
export using ::GDExtensionObjectPtr;
export using ::GDExtensionPropertyInfo;
export using ::GDExtensionPtrBuiltInMethod;
export using ::GDExtensionPtrConstructor;
export using ::GDExtensionPtrDestructor;
export using ::GDExtensionPtrGetter;
export using ::GDExtensionPtrIndexedGetter;
export using ::GDExtensionPtrIndexedSetter;
export using ::GDExtensionPtrKeyedChecker;
export using ::GDExtensionPtrKeyedGetter;
export using ::GDExtensionPtrKeyedSetter;
export using ::GDExtensionPtrOperatorEvaluator;
export using ::GDExtensionPtrSetter;
export using ::GDExtensionPtrUtilityFunction;
export using ::GDExtensionRefPtr;
export using ::GDExtensionScriptInstanceCall;
export using ::GDExtensionScriptInstanceDataPtr;
export using ::GDExtensionScriptInstanceFree;
export using ::GDExtensionScriptInstanceFreeMethodList2;
export using ::GDExtensionScriptInstanceFreeMethodList;
export using ::GDExtensionScriptInstanceFreePropertyList2;
export using ::GDExtensionScriptInstanceFreePropertyList;
export using ::GDExtensionScriptInstanceGet;
export using ::GDExtensionScriptInstanceGetClassCategory;
export using ::GDExtensionScriptInstanceGetLanguage;
export using ::GDExtensionScriptInstanceGetMethodArgumentCount;
export using ::GDExtensionScriptInstanceGetMethodList;
export using ::GDExtensionScriptInstanceGetOwner;
export using ::GDExtensionScriptInstanceGetPropertyList;
export using ::GDExtensionScriptInstanceGetPropertyState;
export using ::GDExtensionScriptInstanceGetPropertyType;
export using ::GDExtensionScriptInstanceGetScript;
export using ::GDExtensionScriptInstanceHasMethod;
export using ::GDExtensionScriptInstanceInfo2;
export using ::GDExtensionScriptInstanceInfo3;
export using ::GDExtensionScriptInstanceInfo;
export using ::GDExtensionScriptInstanceIsPlaceholder;
export using ::GDExtensionScriptInstanceNotification2;
export using ::GDExtensionScriptInstanceNotification;
export using ::GDExtensionScriptInstancePropertyCanRevert;
export using ::GDExtensionScriptInstancePropertyGetRevert;
export using ::GDExtensionScriptInstancePropertyStateAdd;
export using ::GDExtensionScriptInstancePtr;
export using ::GDExtensionScriptInstanceRefCountDecremented;
export using ::GDExtensionScriptInstanceRefCountIncremented;
export using ::GDExtensionScriptInstanceSet;
export using ::GDExtensionScriptInstanceToString;
export using ::GDExtensionScriptInstanceValidateProperty;
export using ::GDExtensionScriptLanguagePtr;
export using ::GDExtensionStringNamePtr;
export using ::GDExtensionStringPtr;
export using ::GDExtensionTypeFromVariantConstructorFunc;
export using ::GDExtensionTypePtr;
export using ::GDExtensionUninitializedObjectPtr;
export using ::GDExtensionUninitializedStringNamePtr;
export using ::GDExtensionUninitializedStringPtr;
export using ::GDExtensionUninitializedTypePtr;
export using ::GDExtensionUninitializedVariantPtr;
export using ::GDExtensionVariantFromTypeConstructorFunc;
export using ::GDExtensionVariantGetInternalPtrFunc;
export using ::GDExtensionVariantOperator;
export using ::GDExtensionVariantPtr;
export using ::GDExtensionVariantType;
export using ::GDExtensionWorkerThreadPoolGroupTask;
export using ::GDExtensionWorkerThreadPoolTask;
export using ::GDObjectInstanceID;
export using ::ok_color;
export using ::operator new;
export using ::real_t;
export using enum unnamed_enum<decltype(::GDEXTENSION_CALL_ERROR_INSTANCE_IS_NULL)>;
export using enum unnamed_enum<decltype(::GDEXTENSION_INITIALIZATION_CORE)>;
export using enum unnamed_enum<decltype(::GDEXTENSION_METHOD_ARGUMENT_METADATA_INT_IS_CHAR16)>;
export using enum unnamed_enum<decltype(::GDEXTENSION_METHOD_FLAGS_DEFAULT)>;
export using enum unnamed_enum<decltype(::GDEXTENSION_VARIANT_OP_ADD)>;
export using enum unnamed_enum<decltype(::GDEXTENSION_VARIANT_TYPE_AABB)>;

export namespace godot {
using ::godot::AABB;
using ::godot::ABS;
using ::godot::AESContext;
using ::godot::AHashMap;
using ::godot::AStar2D;
using ::godot::AStar3D;
using ::godot::AStarGrid2D;
using ::godot::AcceptDialog;
using ::godot::AccessibilityServer;
using ::godot::AimModifier3D;
using ::godot::AnimatableBody2D;
using ::godot::AnimatableBody3D;
using ::godot::AnimatedSprite2D;
using ::godot::AnimatedSprite3D;
using ::godot::AnimatedTexture;
using ::godot::Animation;
using ::godot::AnimationLibrary;
using ::godot::AnimationMixer;
using ::godot::AnimationNode;
using ::godot::AnimationNodeAdd2;
using ::godot::AnimationNodeAdd3;
using ::godot::AnimationNodeAnimation;
using ::godot::AnimationNodeBlend2;
using ::godot::AnimationNodeBlend3;
using ::godot::AnimationNodeBlendSpace1D;
using ::godot::AnimationNodeBlendSpace2D;
using ::godot::AnimationNodeBlendTree;
using ::godot::AnimationNodeExtension;
using ::godot::AnimationNodeObserver;
using ::godot::AnimationNodeObserverBlendSpace;
using ::godot::AnimationNodeObserverOneShot;
using ::godot::AnimationNodeObserverTransition;
using ::godot::AnimationNodeOneShot;
using ::godot::AnimationNodeOutput;
using ::godot::AnimationNodeStateMachine;
using ::godot::AnimationNodeStateMachinePlayback;
using ::godot::AnimationNodeStateMachineTransition;
using ::godot::AnimationNodeSub2;
using ::godot::AnimationNodeSync;
using ::godot::AnimationNodeTimeScale;
using ::godot::AnimationNodeTimeSeek;
using ::godot::AnimationNodeTransition;
using ::godot::AnimationPlayer;
using ::godot::AnimationRootNode;
using ::godot::AnimationTree;
using ::godot::Area2D;
using ::godot::Area3D;
using ::godot::AreaLight3D;
using ::godot::Array;
using ::godot::ArrayMesh;
using ::godot::ArrayOccluder3D;
using ::godot::AspectRatioContainer;
using ::godot::AtlasTexture;
using ::godot::AudioBusLayout;
using ::godot::AudioEffect;
using ::godot::AudioEffectAmplify;
using ::godot::AudioEffectBandLimitFilter;
using ::godot::AudioEffectBandPassFilter;
using ::godot::AudioEffectCapture;
using ::godot::AudioEffectChorus;
using ::godot::AudioEffectCompressor;
using ::godot::AudioEffectDelay;
using ::godot::AudioEffectDistortion;
using ::godot::AudioEffectEQ10;
using ::godot::AudioEffectEQ21;
using ::godot::AudioEffectEQ6;
using ::godot::AudioEffectEQ;
using ::godot::AudioEffectFilter;
using ::godot::AudioEffectHardLimiter;
using ::godot::AudioEffectHighPassFilter;
using ::godot::AudioEffectHighShelfFilter;
using ::godot::AudioEffectInstance;
using ::godot::AudioEffectLimiter;
using ::godot::AudioEffectLowPassFilter;
using ::godot::AudioEffectLowShelfFilter;
using ::godot::AudioEffectNotchFilter;
using ::godot::AudioEffectPanner;
using ::godot::AudioEffectPhaser;
using ::godot::AudioEffectPitchShift;
using ::godot::AudioEffectRecord;
using ::godot::AudioEffectReverb;
using ::godot::AudioEffectSpectrumAnalyzer;
using ::godot::AudioEffectSpectrumAnalyzerInstance;
using ::godot::AudioEffectStereoEnhance;
using ::godot::AudioFrame;
using ::godot::AudioListener2D;
using ::godot::AudioListener3D;
using ::godot::AudioSample;
using ::godot::AudioSamplePlayback;
using ::godot::AudioServer;
using ::godot::AudioStream;
using ::godot::AudioStreamGenerator;
using ::godot::AudioStreamGeneratorPlayback;
using ::godot::AudioStreamInteractive;
using ::godot::AudioStreamMP3;
using ::godot::AudioStreamMicrophone;
using ::godot::AudioStreamOggVorbis;
using ::godot::AudioStreamPlayback;
using ::godot::AudioStreamPlaybackInteractive;
using ::godot::AudioStreamPlaybackOggVorbis;
using ::godot::AudioStreamPlaybackPlaylist;
using ::godot::AudioStreamPlaybackPolyphonic;
using ::godot::AudioStreamPlaybackResampled;
using ::godot::AudioStreamPlaybackSynchronized;
using ::godot::AudioStreamPlayer2D;
using ::godot::AudioStreamPlayer3D;
using ::godot::AudioStreamPlayer;
using ::godot::AudioStreamPlaylist;
using ::godot::AudioStreamPolyphonic;
using ::godot::AudioStreamRandomizer;
using ::godot::AudioStreamSynchronized;
using ::godot::AudioStreamWAV;
using ::godot::AwaitTweener;
using ::godot::BackBufferCopy;
using ::godot::BaseButton;
using ::godot::BaseMaterial3D;
using ::godot::Basis;
using ::godot::BitField;
using ::godot::BitMap;
using ::godot::BlitMaterial;
using ::godot::Bone2D;
using ::godot::BoneAttachment3D;
using ::godot::BoneConstraint3D;
using ::godot::BoneMap;
using ::godot::BoneSpaceAdjuster3D;
using ::godot::BoneTwistDisperser3D;
using ::godot::BoxContainer;
using ::godot::BoxMesh;
using ::godot::BoxOccluder3D;
using ::godot::BoxShape3D;
using ::godot::BuildIndexSequence;
using ::godot::Button;
using ::godot::ButtonGroup;
using ::godot::CCDIK3D;
using ::godot::CLAMP;
using ::godot::CMP_EPSILON2;
using ::godot::CMP_EPSILON;
using ::godot::CMP_NORMALIZE_TOLERANCE;
using ::godot::CMP_POINT_IN_PLANE_EPSILON;
using ::godot::CPUParticles2D;
using ::godot::CPUParticles3D;
using ::godot::CSGBox3D;
using ::godot::CSGCombiner3D;
using ::godot::CSGCylinder3D;
using ::godot::CSGMesh3D;
using ::godot::CSGPolygon3D;
using ::godot::CSGPrimitive3D;
using ::godot::CSGShape3D;
using ::godot::CSGSphere3D;
using ::godot::CSGTorus3D;
using ::godot::Callable;
using ::godot::CallableCustom;
using ::godot::CallableCustomBase;
using ::godot::CallableCustomMethodPointer;
using ::godot::CallableCustomMethodPointerBase;
using ::godot::CallableCustomMethodPointerRet;
using ::godot::CallableCustomMethodPointerRetC;
using ::godot::CallableCustomStaticMethodPointer;
using ::godot::CallableCustomStaticMethodPointerRet;
using ::godot::CallbackTweener;
using ::godot::Camera2D;
using ::godot::Camera3D;
using ::godot::CameraAttributes;
using ::godot::CameraAttributesPhysical;
using ::godot::CameraAttributesPractical;
using ::godot::CameraFeed;
using ::godot::CameraServer;
using ::godot::CameraTexture;
using ::godot::CanvasGroup;
using ::godot::CanvasItem;
using ::godot::CanvasItemMaterial;
using ::godot::CanvasLayer;
using ::godot::CanvasModulate;
using ::godot::CanvasTexture;
using ::godot::CapsuleMesh;
using ::godot::CapsuleShape2D;
using ::godot::CapsuleShape3D;
using ::godot::CaretInfo;
using ::godot::CenterContainer;
using ::godot::ChainIK3D;
using ::godot::Char16String;
using ::godot::Char32String;
using ::godot::CharFXTransform;
using ::godot::CharProxy;
using ::godot::CharRange;
using ::godot::CharString;
using ::godot::CharStringT;
using ::godot::CharWideString;
using ::godot::CharacterBody2D;
using ::godot::CharacterBody3D;
using ::godot::CheckBox;
using ::godot::CheckButton;
using ::godot::CircleShape2D;
using ::godot::ClassDB;
using ::godot::ClassDBSingleton;
using ::godot::ClockDirection;
using ::godot::CodeEdit;
using ::godot::CodeHighlighter;
using ::godot::CollisionObject2D;
using ::godot::CollisionObject3D;
using ::godot::CollisionPolygon2D;
using ::godot::CollisionPolygon3D;
using ::godot::CollisionShape2D;
using ::godot::CollisionShape3D;
using ::godot::Color;
using ::godot::ColorPalette;
using ::godot::ColorPicker;
using ::godot::ColorPickerButton;
using ::godot::ColorRect;
using ::godot::Comparator;
using ::godot::Compositor;
using ::godot::CompositorEffect;
using ::godot::CompressedCubemap;
using ::godot::CompressedCubemapArray;
using ::godot::CompressedTexture2D;
using ::godot::CompressedTexture2DArray;
using ::godot::CompressedTexture3D;
using ::godot::CompressedTextureLayered;
using ::godot::ConcavePolygonShape2D;
using ::godot::ConcavePolygonShape3D;
using ::godot::ConeTwistJoint3D;
using ::godot::ConfigFile;
using ::godot::ConfirmationDialog;
using ::godot::Container;
using ::godot::Control;
using ::godot::ConvertTransformModifier3D;
using ::godot::ConvexPolygonShape2D;
using ::godot::ConvexPolygonShape3D;
using ::godot::CopyTransformModifier3D;
using ::godot::Corner;
using ::godot::CowData;
using ::godot::Crypto;
using ::godot::CryptoKey;
using ::godot::Cubemap;
using ::godot::CubemapArray;
using ::godot::Curve2D;
using ::godot::Curve3D;
using ::godot::Curve;
using ::godot::CurveTexture;
using ::godot::CurveXYZTexture;
using ::godot::CylinderMesh;
using ::godot::CylinderShape3D;
using ::godot::DPITexture;
using ::godot::DTLSServer;
using ::godot::D_METHOD;
using ::godot::DampedSpringJoint2D;
using ::godot::Decal;
using ::godot::DefaultAllocator;
using ::godot::DefaultTypedAllocator;
using ::godot::Dictionary;
using ::godot::DirAccess;
using ::godot::DirectionalLight2D;
using ::godot::DirectionalLight3D;
using ::godot::DisplayServer;
using ::godot::DrawableTexture2D;
using ::godot::ENetConnection;
using ::godot::ENetMultiplayerPeer;
using ::godot::ENetPacketPeer;
using ::godot::EditorCommandPalette;
using ::godot::EditorContextMenuPlugin;
using ::godot::EditorDebuggerPlugin;
using ::godot::EditorDebuggerSession;
using ::godot::EditorDock;
using ::godot::EditorExportPlatform;
using ::godot::EditorExportPlatformAndroid;
using ::godot::EditorExportPlatformAppleEmbedded;
using ::godot::EditorExportPlatformExtension;
using ::godot::EditorExportPlatformIOS;
using ::godot::EditorExportPlatformLinuxBSD;
using ::godot::EditorExportPlatformMacOS;
using ::godot::EditorExportPlatformPC;
using ::godot::EditorExportPlatformVisionOS;
using ::godot::EditorExportPlatformWeb;
using ::godot::EditorExportPlatformWindows;
using ::godot::EditorExportPlugin;
using ::godot::EditorExportPreset;
using ::godot::EditorFeatureProfile;
using ::godot::EditorFileDialog;
using ::godot::EditorFileSystem;
using ::godot::EditorFileSystemDirectory;
using ::godot::EditorFileSystemImportFormatSupportQuery;
using ::godot::EditorImportPlugin;
using ::godot::EditorInspector;
using ::godot::EditorInspectorPlugin;
using ::godot::EditorInterface;
using ::godot::EditorNode3DGizmo;
using ::godot::EditorNode3DGizmoPlugin;
using ::godot::EditorPaths;
using ::godot::EditorPlugin;
using ::godot::EditorPlugins;
using ::godot::EditorProperty;
using ::godot::EditorResourceConversionPlugin;
using ::godot::EditorResourcePicker;
using ::godot::EditorResourcePreview;
using ::godot::EditorResourcePreviewGenerator;
using ::godot::EditorResourceTooltipPlugin;
using ::godot::EditorSceneFormatImporter;
using ::godot::EditorSceneFormatImporterBlend;
using ::godot::EditorSceneFormatImporterFBX2GLTF;
using ::godot::EditorSceneFormatImporterGLTF;
using ::godot::EditorSceneFormatImporterUFBX;
using ::godot::EditorScenePostImport;
using ::godot::EditorScenePostImportPlugin;
using ::godot::EditorScript;
using ::godot::EditorScriptPicker;
using ::godot::EditorSelection;
using ::godot::EditorSettings;
using ::godot::EditorSpinSlider;
using ::godot::EditorSyntaxHighlighter;
using ::godot::EditorToaster;
using ::godot::EditorTranslationParserPlugin;
using ::godot::EditorUndoRedoManager;
using ::godot::EditorVCSInterface;
using ::godot::EnableIf;
using ::godot::EncodedObjectAsID;
using ::godot::Engine;
using ::godot::EngineDebugger;
using ::godot::EngineProfiler;
using ::godot::Environment;
using ::godot::Error;
using ::godot::EulerOrder;
using ::godot::Expression;
using ::godot::ExternalTexture;
using ::godot::FABRIK3D;
using ::godot::FBXDocument;
using ::godot::FBXState;
using ::godot::FastNoiseLite;
using ::godot::FileAccess;
using ::godot::FileDialog;
using ::godot::FileSystemDock;
using ::godot::FlowContainer;
using ::godot::FogMaterial;
using ::godot::FogVolume;
using ::godot::FoldableContainer;
using ::godot::FoldableGroup;
using ::godot::Font;
using ::godot::FontFile;
using ::godot::FontVariation;
using ::godot::FramebufferCacheRD;
using ::godot::FunctionsAreSame;
using ::godot::FuzzySearch;
using ::godot::FuzzySearchMatch;
using ::godot::GDExtension;
using ::godot::GDExtensionBinding;
using ::godot::GDExtensionManager;
using ::godot::GDScript;
using ::godot::GDScriptLanguageProtocol;
using ::godot::GDScriptSyntaxHighlighter;
using ::godot::GDScriptTextDocument;
using ::godot::GDScriptWorkspace;
using ::godot::GLTFAccessor;
using ::godot::GLTFAnimation;
using ::godot::GLTFBufferView;
using ::godot::GLTFCamera;
using ::godot::GLTFDocument;
using ::godot::GLTFDocumentExtension;
using ::godot::GLTFDocumentExtensionConvertImporterMesh;
using ::godot::GLTFLight;
using ::godot::GLTFMesh;
using ::godot::GLTFNode;
using ::godot::GLTFObjectModelProperty;
using ::godot::GLTFPhysicsBody;
using ::godot::GLTFPhysicsShape;
using ::godot::GLTFSkeleton;
using ::godot::GLTFSkin;
using ::godot::GLTFSpecGloss;
using ::godot::GLTFState;
using ::godot::GLTFTexture;
using ::godot::GLTFTextureSampler;
using ::godot::GPUParticles2D;
using ::godot::GPUParticles3D;
using ::godot::GPUParticlesAttractor3D;
using ::godot::GPUParticlesAttractorBox3D;
using ::godot::GPUParticlesAttractorSphere3D;
using ::godot::GPUParticlesAttractorVectorField3D;
using ::godot::GPUParticlesCollision3D;
using ::godot::GPUParticlesCollisionBox3D;
using ::godot::GPUParticlesCollisionHeightField3D;
using ::godot::GPUParticlesCollisionSDF3D;
using ::godot::GPUParticlesCollisionSphere3D;
using ::godot::Generic6DOFJoint3D;
using ::godot::Geometry2D;
using ::godot::Geometry3D;
using ::godot::GeometryInstance3D;
using ::godot::GetTypeInfo;
using ::godot::Glyph;
using ::godot::GodotInstance;
using ::godot::GodotObject;
using ::godot::Gradient;
using ::godot::GradientTexture1D;
using ::godot::GradientTexture2D;
using ::godot::GraphEdit;
using ::godot::GraphElement;
using ::godot::GraphFrame;
using ::godot::GraphNode;
using ::godot::GridContainer;
using ::godot::GridMap;
using ::godot::GridMapEditorPlugin;
using ::godot::GrooveJoint2D;
using ::godot::HBoxContainer;
using ::godot::HFlowContainer;
using ::godot::HMACContext;
using ::godot::HScrollBar;
using ::godot::HSeparator;
using ::godot::HSlider;
using ::godot::HSplitContainer;
using ::godot::HTTPClient;
using ::godot::HTTPRequest;
using ::godot::HashHasher;
using ::godot::HashMap;
using ::godot::HashMapComparatorDefault;
using ::godot::HashMapElement;
using ::godot::HashMapHasherDefault;
using ::godot::HashSet;
using ::godot::HashableHasher;
using ::godot::HashingContext;
using ::godot::HeightMapShape3D;
using ::godot::HingeJoint3D;
using ::godot::HorizontalAlignment;
using ::godot::IKModifier3D;
using ::godot::IP;
using ::godot::Image;
using ::godot::ImageFormatLoader;
using ::godot::ImageFormatLoaderExtension;
using ::godot::ImageTexture3D;
using ::godot::ImageTexture;
using ::godot::ImageTextureLayered;
using ::godot::ImmediateMesh;
using ::godot::ImporterMesh;
using ::godot::ImporterMeshInstance3D;
using ::godot::IndexSequence;
using ::godot::InlineAlignment;
using ::godot::Input;
using ::godot::InputEvent;
using ::godot::InputEventAction;
using ::godot::InputEventFromWindow;
using ::godot::InputEventGesture;
using ::godot::InputEventJoypadButton;
using ::godot::InputEventJoypadMotion;
using ::godot::InputEventKey;
using ::godot::InputEventMIDI;
using ::godot::InputEventMagnifyGesture;
using ::godot::InputEventMouse;
using ::godot::InputEventMouseButton;
using ::godot::InputEventMouseMotion;
using ::godot::InputEventPanGesture;
using ::godot::InputEventScreenDrag;
using ::godot::InputEventScreenTouch;
using ::godot::InputEventShortcut;
using ::godot::InputEventWithModifiers;
using ::godot::InputMap;
using ::godot::InstancePlaceholder;
using ::godot::IntervalTweener;
using ::godot::ItemList;
using ::godot::IterateIK3D;
using ::godot::JNISingleton;
using ::godot::JSON;
using ::godot::JSONRPC;
using ::godot::JacobianIK3D;
using ::godot::JavaClass;
using ::godot::JavaClassWrapper;
using ::godot::JavaObject;
using ::godot::JavaScriptBridge;
using ::godot::JavaScriptObject;
using ::godot::Joint2D;
using ::godot::Joint3D;
using ::godot::JointLimitation3D;
using ::godot::JointLimitationCone3D;
using ::godot::JoyAxis;
using ::godot::JoyButton;
using ::godot::Key;
using ::godot::KeyLocation;
using ::godot::KeyModifierMask;
using ::godot::KeyValue;
using ::godot::KeyValueSort;
using ::godot::KinematicCollision2D;
using ::godot::KinematicCollision3D;
using ::godot::Label3D;
using ::godot::Label;
using ::godot::LabelSettings;
using ::godot::Light2D;
using ::godot::Light3D;
using ::godot::LightOccluder2D;
using ::godot::LightmapGI;
using ::godot::LightmapGIData;
using ::godot::LightmapProbe;
using ::godot::Lightmapper;
using ::godot::LightmapperRD;
using ::godot::LimitAngularVelocityModifier3D;
using ::godot::Line2D;
using ::godot::LineBase3D;
using ::godot::LineEdit;
using ::godot::LinkButton;
using ::godot::List;
using ::godot::LocalVector;
using ::godot::Logger;
using ::godot::LookAtModifier3D;
using ::godot::MAX;
using ::godot::MIDIMessage;
using ::godot::MIN;
using ::godot::MainLoop;
using ::godot::MarginContainer;
using ::godot::Marker2D;
using ::godot::Marker3D;
using ::godot::Marshalls;
using ::godot::Material;
using ::godot::MenuBar;
using ::godot::MenuButton;
using ::godot::Mesh;
using ::godot::MeshConvexDecompositionSettings;
using ::godot::MeshDataTool;
using ::godot::MeshInstance2D;
using ::godot::MeshInstance3D;
using ::godot::MeshLibrary;
using ::godot::MeshTexture;
using ::godot::MethodBind;
using ::godot::MethodBindT;
using ::godot::MethodBindTC;
using ::godot::MethodBindTR;
using ::godot::MethodBindTRC;
using ::godot::MethodBindTRS;
using ::godot::MethodBindTS;
using ::godot::MethodBindVarArgBase;
using ::godot::MethodBindVarArgT;
using ::godot::MethodBindVarArgTR;
using ::godot::MethodDefinition;
using ::godot::MethodFlags;
using ::godot::MethodInfo;
using ::godot::MethodTweener;
using ::godot::MissingNode;
using ::godot::MissingResource;
using ::godot::MobileVRInterface;
using ::godot::ModifierBoneTarget3D;
using ::godot::ModuleInitializationLevel;
using ::godot::MouseButton;
using ::godot::MouseButtonMask;
using ::godot::MovieWriter;
using ::godot::MultiMesh;
using ::godot::MultiMeshInstance2D;
using ::godot::MultiMeshInstance3D;
using ::godot::MultiplayerAPI;
using ::godot::MultiplayerAPIExtension;
using ::godot::MultiplayerPeer;
using ::godot::MultiplayerPeerExtension;
using ::godot::MultiplayerSpawner;
using ::godot::MultiplayerSynchronizer;
using ::godot::NativeMenu;
using ::godot::NavigationAgent2D;
using ::godot::NavigationAgent3D;
using ::godot::NavigationLink2D;
using ::godot::NavigationLink3D;
using ::godot::NavigationMesh;
using ::godot::NavigationMeshGenerator;
using ::godot::NavigationMeshSourceGeometryData2D;
using ::godot::NavigationMeshSourceGeometryData3D;
using ::godot::NavigationObstacle2D;
using ::godot::NavigationObstacle3D;
using ::godot::NavigationPathQueryParameters2D;
using ::godot::NavigationPathQueryParameters3D;
using ::godot::NavigationPathQueryResult2D;
using ::godot::NavigationPathQueryResult3D;
using ::godot::NavigationPolygon;
using ::godot::NavigationRegion2D;
using ::godot::NavigationRegion3D;
using ::godot::NavigationServer2D;
using ::godot::NavigationServer2DManager;
using ::godot::NavigationServer3D;
using ::godot::NavigationServer3DManager;
using ::godot::NinePatchRect;
using ::godot::Node2D;
using ::godot::Node3D;
using ::godot::Node3DGizmo;
using ::godot::Node;
using ::godot::NodePath;
using ::godot::Noise;
using ::godot::NoiseTexture2D;
using ::godot::NoiseTexture3D;
using ::godot::ORMMaterial3D;
using ::godot::OS;
using ::godot::Object;
using ::godot::ObjectDB;
using ::godot::ObjectID;
using ::godot::Occluder3D;
using ::godot::OccluderInstance3D;
using ::godot::OccluderPolygon2D;
using ::godot::OfflineMultiplayerPeer;
using ::godot::OggPacketSequence;
using ::godot::OggPacketSequencePlayback;
using ::godot::OmniLight3D;
using ::godot::OpenXRAPIExtension;
using ::godot::OpenXRAction;
using ::godot::OpenXRActionBindingModifier;
using ::godot::OpenXRActionMap;
using ::godot::OpenXRActionSet;
using ::godot::OpenXRAnalogThresholdModifier;
using ::godot::OpenXRAnchorTracker;
using ::godot::OpenXRAndroidThreadSettingsExtension;
using ::godot::OpenXRBindingModifier;
using ::godot::OpenXRBindingModifierEditor;
using ::godot::OpenXRCompositionLayer;
using ::godot::OpenXRCompositionLayerCylinder;
using ::godot::OpenXRCompositionLayerEquirect;
using ::godot::OpenXRCompositionLayerQuad;
using ::godot::OpenXRDpadBindingModifier;
using ::godot::OpenXRExtensionWrapper;
using ::godot::OpenXRExtensionWrapperExtension;
using ::godot::OpenXRFoveatedInsetViewport;
using ::godot::OpenXRFrameSynthesisExtension;
using ::godot::OpenXRFutureExtension;
using ::godot::OpenXRFutureResult;
using ::godot::OpenXRHand;
using ::godot::OpenXRHapticBase;
using ::godot::OpenXRHapticVibration;
using ::godot::OpenXRIPBinding;
using ::godot::OpenXRIPBindingModifier;
using ::godot::OpenXRInteractionProfile;
using ::godot::OpenXRInteractionProfileEditor;
using ::godot::OpenXRInteractionProfileEditorBase;
using ::godot::OpenXRInteractionProfileMetadata;
using ::godot::OpenXRInterface;
using ::godot::OpenXRMarkerTracker;
using ::godot::OpenXRPlaneTracker;
using ::godot::OpenXRRenderModel;
using ::godot::OpenXRRenderModelExtension;
using ::godot::OpenXRRenderModelManager;
using ::godot::OpenXRSpatialAnchorCapability;
using ::godot::OpenXRSpatialCapabilityConfigurationAnchor;
using ::godot::OpenXRSpatialCapabilityConfigurationAprilTag;
using ::godot::OpenXRSpatialCapabilityConfigurationAruco;
using ::godot::OpenXRSpatialCapabilityConfigurationBaseHeader;
using ::godot::OpenXRSpatialCapabilityConfigurationMicroQrCode;
using ::godot::OpenXRSpatialCapabilityConfigurationPlaneTracking;
using ::godot::OpenXRSpatialCapabilityConfigurationQrCode;
using ::godot::OpenXRSpatialComponentAnchorList;
using ::godot::OpenXRSpatialComponentBounded2DList;
using ::godot::OpenXRSpatialComponentBounded3DList;
using ::godot::OpenXRSpatialComponentData;
using ::godot::OpenXRSpatialComponentMarkerList;
using ::godot::OpenXRSpatialComponentMesh2DList;
using ::godot::OpenXRSpatialComponentMesh3DList;
using ::godot::OpenXRSpatialComponentParentList;
using ::godot::OpenXRSpatialComponentPersistenceList;
using ::godot::OpenXRSpatialComponentPlaneAlignmentList;
using ::godot::OpenXRSpatialComponentPlaneSemanticLabelList;
using ::godot::OpenXRSpatialComponentPolygon2DList;
using ::godot::OpenXRSpatialContainerExtension;
using ::godot::OpenXRSpatialContainerSelfRenderingExtension;
using ::godot::OpenXRSpatialContainerState;
using ::godot::OpenXRSpatialContextPersistenceConfig;
using ::godot::OpenXRSpatialEntityExtension;
using ::godot::OpenXRSpatialEntityTracker;
using ::godot::OpenXRSpatialMarkerTrackingCapability;
using ::godot::OpenXRSpatialPlaneTrackingCapability;
using ::godot::OpenXRSpatialQueryResultData;
using ::godot::OpenXRStructureBase;
using ::godot::OpenXRVisibilityMask;
using ::godot::OptimizedTranslation;
using ::godot::OptionButton;
using ::godot::Orientation;
using ::godot::PCKPacker;
using ::godot::PackedByteArray;
using ::godot::PackedColorArray;
using ::godot::PackedDataContainer;
using ::godot::PackedDataContainerRef;
using ::godot::PackedFloat32Array;
using ::godot::PackedFloat64Array;
using ::godot::PackedInt32Array;
using ::godot::PackedInt64Array;
using ::godot::PackedRealArray;
using ::godot::PackedScene;
using ::godot::PackedStringArray;
using ::godot::PackedVector2Array;
using ::godot::PackedVector3Array;
using ::godot::PackedVector4Array;
using ::godot::PacketPeer;
using ::godot::PacketPeerDTLS;
using ::godot::PacketPeerExtension;
using ::godot::PacketPeerStream;
using ::godot::PacketPeerUDP;
using ::godot::Pair;
using ::godot::PairSort;
using ::godot::Panel;
using ::godot::PanelContainer;
using ::godot::PanoramaSkyMaterial;
using ::godot::Parallax2D;
using ::godot::ParallaxBackground;
using ::godot::ParallaxLayer;
using ::godot::ParticleProcessMaterial;
using ::godot::Path2D;
using ::godot::Path3D;
using ::godot::PathFollow2D;
using ::godot::PathFollow3D;
using ::godot::Performance;
using ::godot::PhysicalBone2D;
using ::godot::PhysicalBone3D;
using ::godot::PhysicalBoneSimulator3D;
using ::godot::PhysicalSkyMaterial;
using ::godot::PhysicsBody2D;
using ::godot::PhysicsBody3D;
using ::godot::PhysicsCastMotionResult2D;
using ::godot::PhysicsCastMotionResult3D;
using ::godot::PhysicsCollideShapeResult2D;
using ::godot::PhysicsCollideShapeResult3D;
using ::godot::PhysicsDirectBodyState2D;
using ::godot::PhysicsDirectBodyState2DExtension;
using ::godot::PhysicsDirectBodyState3D;
using ::godot::PhysicsDirectBodyState3DExtension;
using ::godot::PhysicsDirectSpaceState2D;
using ::godot::PhysicsDirectSpaceState2DExtension;
using ::godot::PhysicsDirectSpaceState3D;
using ::godot::PhysicsDirectSpaceState3DExtension;
using ::godot::PhysicsGetRestInfoResult2D;
using ::godot::PhysicsGetRestInfoResult3D;
using ::godot::PhysicsIntersectPointResult2D;
using ::godot::PhysicsIntersectPointResult3D;
using ::godot::PhysicsIntersectRayResult2D;
using ::godot::PhysicsIntersectRayResult3D;
using ::godot::PhysicsIntersectShapeResult2D;
using ::godot::PhysicsIntersectShapeResult3D;
using ::godot::PhysicsMaterial;
using ::godot::PhysicsPointQueryParameters2D;
using ::godot::PhysicsPointQueryParameters3D;
using ::godot::PhysicsRayQueryParameters2D;
using ::godot::PhysicsRayQueryParameters3D;
using ::godot::PhysicsServer2D;
using ::godot::PhysicsServer2DExtension;
using ::godot::PhysicsServer2DExtensionMotionResult;
using ::godot::PhysicsServer2DExtensionRayResult;
using ::godot::PhysicsServer2DExtensionShapeRestInfo;
using ::godot::PhysicsServer2DExtensionShapeResult;
using ::godot::PhysicsServer2DManager;
using ::godot::PhysicsServer3D;
using ::godot::PhysicsServer3DExtension;
using ::godot::PhysicsServer3DExtensionMotionCollision;
using ::godot::PhysicsServer3DExtensionMotionResult;
using ::godot::PhysicsServer3DExtensionRayResult;
using ::godot::PhysicsServer3DExtensionShapeRestInfo;
using ::godot::PhysicsServer3DExtensionShapeResult;
using ::godot::PhysicsServer3DManager;
using ::godot::PhysicsServer3DRenderingServerHandler;
using ::godot::PhysicsShapeQueryParameters2D;
using ::godot::PhysicsShapeQueryParameters3D;
using ::godot::PhysicsTestMotionParameters2D;
using ::godot::PhysicsTestMotionParameters3D;
using ::godot::PhysicsTestMotionResult2D;
using ::godot::PhysicsTestMotionResult3D;
using ::godot::PinJoint2D;
using ::godot::PinJoint3D;
using ::godot::PlaceholderCubemap;
using ::godot::PlaceholderCubemapArray;
using ::godot::PlaceholderMaterial;
using ::godot::PlaceholderMesh;
using ::godot::PlaceholderTexture2D;
using ::godot::PlaceholderTexture2DArray;
using ::godot::PlaceholderTexture3D;
using ::godot::PlaceholderTextureLayered;
using ::godot::Plane;
using ::godot::PlaneMesh;
using ::godot::Point2;
using ::godot::Point2i;
using ::godot::PointLight2D;
using ::godot::PointMesh;
using ::godot::Polygon2D;
using ::godot::PolygonOccluder3D;
using ::godot::PolygonPathFinder;
using ::godot::Popup;
using ::godot::PopupMenu;
using ::godot::PopupPanel;
using ::godot::PortableCompressedTexture2D;
using ::godot::PrimitiveMesh;
using ::godot::PrismMesh;
using ::godot::ProceduralSkyMaterial;
using ::godot::ProgressBar;
using ::godot::ProjectSettings;
using ::godot::Projection;
using ::godot::PropertyHint;
using ::godot::PropertyInfo;
using ::godot::PropertyTweener;
using ::godot::PropertyUsageFlags;
using ::godot::PtrToArg;
using ::godot::QuadMesh;
using ::godot::QuadOccluder3D;
using ::godot::Quaternion;
using ::godot::RDAccelerationStructureGeometry;
using ::godot::RDAccelerationStructureInstance;
using ::godot::RDAttachmentFormat;
using ::godot::RDFramebufferPass;
using ::godot::RDHitGroup;
using ::godot::RDPipelineColorBlendState;
using ::godot::RDPipelineColorBlendStateAttachment;
using ::godot::RDPipelineDepthStencilState;
using ::godot::RDPipelineMultisampleState;
using ::godot::RDPipelineRasterizationState;
using ::godot::RDPipelineShader;
using ::godot::RDPipelineSpecializationConstant;
using ::godot::RDSamplerState;
using ::godot::RDShaderFile;
using ::godot::RDShaderSPIRV;
using ::godot::RDShaderSource;
using ::godot::RDTextureFormat;
using ::godot::RDTextureView;
using ::godot::RDUniform;
using ::godot::RDVertexAttribute;
using ::godot::RID;
using ::godot::RandomNumberGenerator;
using ::godot::Range;
using ::godot::RayCast2D;
using ::godot::RayCast3D;
using ::godot::Rect2;
using ::godot::Rect2i;
using ::godot::RectangleShape2D;
using ::godot::Ref;
using ::godot::RefCounted;
using ::godot::ReferenceRect;
using ::godot::ReflectionProbe;
using ::godot::RegEx;
using ::godot::RegExMatch;
using ::godot::RemoteTransform2D;
using ::godot::RemoteTransform3D;
using ::godot::RenderData;
using ::godot::RenderDataExtension;
using ::godot::RenderDataRD;
using ::godot::RenderSceneBuffers;
using ::godot::RenderSceneBuffersConfiguration;
using ::godot::RenderSceneBuffersExtension;
using ::godot::RenderSceneBuffersRD;
using ::godot::RenderSceneData;
using ::godot::RenderSceneDataExtension;
using ::godot::RenderSceneDataRD;
using ::godot::RenderingDevice;
using ::godot::RenderingServer;
using ::godot::Resource;
using ::godot::ResourceFormatLoader;
using ::godot::ResourceFormatSaver;
using ::godot::ResourceImporter;
using ::godot::ResourceImporterBMFont;
using ::godot::ResourceImporterBitMap;
using ::godot::ResourceImporterCSVTranslation;
using ::godot::ResourceImporterDynamicFont;
using ::godot::ResourceImporterImage;
using ::godot::ResourceImporterImageFont;
using ::godot::ResourceImporterLayeredTexture;
using ::godot::ResourceImporterMP3;
using ::godot::ResourceImporterOBJ;
using ::godot::ResourceImporterOggVorbis;
using ::godot::ResourceImporterSVG;
using ::godot::ResourceImporterScene;
using ::godot::ResourceImporterShaderFile;
using ::godot::ResourceImporterStreamedTexture;
using ::godot::ResourceImporterTexture;
using ::godot::ResourceImporterTextureAtlas;
using ::godot::ResourceImporterWAV;
using ::godot::ResourceLoader;
using ::godot::ResourcePreloader;
using ::godot::ResourceSaver;
using ::godot::ResourceUID;
using ::godot::RetargetModifier3D;
using ::godot::RibbonTrailMesh;
using ::godot::RichTextEffect;
using ::godot::RichTextLabel;
using ::godot::RigidBody2D;
using ::godot::RigidBody3D;
using ::godot::RootMotionView;
using ::godot::SIGN;
using ::godot::SafeFlag;
using ::godot::SafeNumeric;
using ::godot::SafeRefCount;
using ::godot::SceneMultiplayer;
using ::godot::ScenePaint2DEditor;
using ::godot::SceneReplicationConfig;
using ::godot::SceneState;
using ::godot::SceneTree;
using ::godot::SceneTreeTimer;
using ::godot::Script;
using ::godot::ScriptBacktrace;
using ::godot::ScriptCreateDialog;
using ::godot::ScriptEditor;
using ::godot::ScriptEditorBase;
using ::godot::ScriptExtension;
using ::godot::ScriptLanguage;
using ::godot::ScriptLanguageExtension;
using ::godot::ScriptLanguageExtensionProfilingInfo;
using ::godot::ScrollBar;
using ::godot::ScrollContainer;
using ::godot::SegmentShape2D;
using ::godot::Semaphore;
using ::godot::SeparationRayShape2D;
using ::godot::SeparationRayShape3D;
using ::godot::Separator;
using ::godot::Shader;
using ::godot::ShaderGlobalsOverride;
using ::godot::ShaderInclude;
using ::godot::ShaderIncludeDB;
using ::godot::ShaderMaterial;
using ::godot::Shape2D;
using ::godot::Shape3D;
using ::godot::ShapeCast2D;
using ::godot::ShapeCast3D;
using ::godot::Shortcut;
using ::godot::Side;
using ::godot::Signal;
using ::godot::Size2;
using ::godot::Size2i;
using ::godot::Skeleton2D;
using ::godot::Skeleton3D;
using ::godot::SkeletonIK3D;
using ::godot::SkeletonModification2D;
using ::godot::SkeletonModification2DCCDIK;
using ::godot::SkeletonModification2DFABRIK;
using ::godot::SkeletonModification2DJiggle;
using ::godot::SkeletonModification2DLookAt;
using ::godot::SkeletonModification2DPhysicalBones;
using ::godot::SkeletonModification2DStackHolder;
using ::godot::SkeletonModification2DTwoBoneIK;
using ::godot::SkeletonModificationStack2D;
using ::godot::SkeletonModifier3D;
using ::godot::SkeletonProfile;
using ::godot::SkeletonProfileHumanoid;
using ::godot::Skin;
using ::godot::SkinReference;
using ::godot::Sky;
using ::godot::Slider;
using ::godot::SliderJoint3D;
using ::godot::SocketServer;
using ::godot::SoftBody3D;
using ::godot::SortArray;
using ::godot::SortList;
using ::godot::Span;
using ::godot::SphereMesh;
using ::godot::SphereOccluder3D;
using ::godot::SphereShape3D;
using ::godot::SpinBox;
using ::godot::SplineIK3D;
using ::godot::SplitContainer;
using ::godot::SpotLight3D;
using ::godot::SpringArm3D;
using ::godot::SpringBoneCollision3D;
using ::godot::SpringBoneCollisionCapsule3D;
using ::godot::SpringBoneCollisionPlane3D;
using ::godot::SpringBoneCollisionSphere3D;
using ::godot::SpringBoneSimulator3D;
using ::godot::Sprite2D;
using ::godot::Sprite3D;
using ::godot::SpriteBase3D;
using ::godot::SpriteFrames;
using ::godot::StandardMaterial3D;
using ::godot::StaticBody2D;
using ::godot::StaticBody3D;
using ::godot::StatusIndicator;
using ::godot::StreamPeer;
using ::godot::StreamPeerBuffer;
using ::godot::StreamPeerExtension;
using ::godot::StreamPeerGZIP;
using ::godot::StreamPeerSocket;
using ::godot::StreamPeerTCP;
using ::godot::StreamPeerTLS;
using ::godot::StreamPeerUDS;
using ::godot::StreamedTexture2D;
using ::godot::String;
using ::godot::StringName;
using ::godot::StyleBox;
using ::godot::StyleBoxEmpty;
using ::godot::StyleBoxFlat;
using ::godot::StyleBoxLine;
using ::godot::StyleBoxTexture;
using ::godot::SubViewport;
using ::godot::SubViewportContainer;
using ::godot::SubtweenTweener;
using ::godot::SurfaceTool;
using ::godot::SyntaxHighlighter;
using ::godot::SystemFont;
using ::godot::TCPServer;
using ::godot::TLSOptions;
using ::godot::TabBar;
using ::godot::TabContainer;
using ::godot::TextEdit;
using ::godot::TextLine;
using ::godot::TextMesh;
using ::godot::TextParagraph;
using ::godot::TextServer;
using ::godot::TextServerAdvanced;
using ::godot::TextServerDummy;
using ::godot::TextServerExtension;
using ::godot::TextServerManager;
using ::godot::Texture2D;
using ::godot::Texture2DArray;
using ::godot::Texture2DArrayRD;
using ::godot::Texture2DRD;
using ::godot::Texture3D;
using ::godot::Texture3DRD;
using ::godot::Texture;
using ::godot::TextureButton;
using ::godot::TextureCubemapArrayRD;
using ::godot::TextureCubemapRD;
using ::godot::TextureLayered;
using ::godot::TextureLayeredRD;
using ::godot::TextureProgressBar;
using ::godot::TextureRect;
using ::godot::TextureStreaming;
using ::godot::Theme;
using ::godot::ThemeDB;
using ::godot::Thread;
using ::godot::TightLocalVector;
using ::godot::TileData;
using ::godot::TileMap;
using ::godot::TileMapLayer;
using ::godot::TileMapPattern;
using ::godot::TileSet;
using ::godot::TileSetAtlasSource;
using ::godot::TileSetScenesCollectionSource;
using ::godot::TileSetSource;
using ::godot::Time;
using ::godot::Timer;
using ::godot::TorusMesh;
using ::godot::TouchScreenButton;
using ::godot::Trail3D;
using ::godot::Transform2D;
using ::godot::Transform3D;
using ::godot::Translation;
using ::godot::TranslationDomain;
using ::godot::TranslationServer;
using ::godot::Tree;
using ::godot::TreeItem;
using ::godot::TriangleMesh;
using ::godot::TubeTrailMesh;
using ::godot::Tween;
using ::godot::Tweener;
using ::godot::TwoBoneIK3D;
using ::godot::TypeInherits;
using ::godot::TypedArray;
using ::godot::TypedDictionary;
using ::godot::TypesAreSame;
using ::godot::UDPServer;
using ::godot::UDSServer;
using ::godot::UNIT_EPSILON;
using ::godot::UPNP;
using ::godot::UPNPDevice;
using ::godot::UndoRedo;
using ::godot::UniformSetCacheRD;
using ::godot::UtilityFunctions;
using ::godot::VBoxContainer;
using ::godot::VFlowContainer;
using ::godot::VScrollBar;
using ::godot::VSeparator;
using ::godot::VSlider;
using ::godot::VSplitContainer;
using ::godot::Variant;
using ::godot::VariantCaster;
using ::godot::VariantCasterAndValidate;
using ::godot::VariantComparator;
using ::godot::VariantDefaultInitializer;
using ::godot::VariantGetInternalPtr;
using ::godot::VariantHasher;
using ::godot::VariantInternal;
using ::godot::VariantInternalAccessor;
using ::godot::VariantObjectClassChecker;
using ::godot::Vector2;
using ::godot::Vector2i;
using ::godot::Vector3;
using ::godot::Vector3i;
using ::godot::Vector4;
using ::godot::Vector4i;
using ::godot::Vector;
using ::godot::VectorWriteProxy;
using ::godot::VehicleBody3D;
using ::godot::VehicleWheel3D;
using ::godot::VerticalAlignment;
using ::godot::VideoStream;
using ::godot::VideoStreamPlayback;
using ::godot::VideoStreamPlayer;
using ::godot::VideoStreamTheora;
using ::godot::Viewport;
using ::godot::ViewportTexture;
using ::godot::VirtualJoystick;
using ::godot::VisibleOnScreenEnabler2D;
using ::godot::VisibleOnScreenEnabler3D;
using ::godot::VisibleOnScreenNotifier2D;
using ::godot::VisibleOnScreenNotifier3D;
using ::godot::VisualInstance3D;
using ::godot::VisualShader;
using ::godot::VisualShaderGroup;
using ::godot::VisualShaderNode;
using ::godot::VisualShaderNodeBillboard;
using ::godot::VisualShaderNodeBooleanConstant;
using ::godot::VisualShaderNodeBooleanParameter;
using ::godot::VisualShaderNodeClamp;
using ::godot::VisualShaderNodeColorConstant;
using ::godot::VisualShaderNodeColorFunc;
using ::godot::VisualShaderNodeColorOp;
using ::godot::VisualShaderNodeColorParameter;
using ::godot::VisualShaderNodeComment;
using ::godot::VisualShaderNodeCompare;
using ::godot::VisualShaderNodeConstant;
using ::godot::VisualShaderNodeCubemap;
using ::godot::VisualShaderNodeCubemapParameter;
using ::godot::VisualShaderNodeCurveTexture;
using ::godot::VisualShaderNodeCurveXYZTexture;
using ::godot::VisualShaderNodeCustom;
using ::godot::VisualShaderNodeDerivativeFunc;
using ::godot::VisualShaderNodeDeterminant;
using ::godot::VisualShaderNodeDistanceFade;
using ::godot::VisualShaderNodeDotProduct;
using ::godot::VisualShaderNodeExpression;
using ::godot::VisualShaderNodeFaceForward;
using ::godot::VisualShaderNodeFloatConstant;
using ::godot::VisualShaderNodeFloatFunc;
using ::godot::VisualShaderNodeFloatOp;
using ::godot::VisualShaderNodeFloatParameter;
using ::godot::VisualShaderNodeFrame;
using ::godot::VisualShaderNodeFresnel;
using ::godot::VisualShaderNodeGlobalExpression;
using ::godot::VisualShaderNodeGroup;
using ::godot::VisualShaderNodeGroupBase;
using ::godot::VisualShaderNodeGroupInput;
using ::godot::VisualShaderNodeGroupOutput;
using ::godot::VisualShaderNodeIf;
using ::godot::VisualShaderNodeInput;
using ::godot::VisualShaderNodeIntConstant;
using ::godot::VisualShaderNodeIntFunc;
using ::godot::VisualShaderNodeIntOp;
using ::godot::VisualShaderNodeIntParameter;
using ::godot::VisualShaderNodeIs;
using ::godot::VisualShaderNodeLinearSceneDepth;
using ::godot::VisualShaderNodeMix;
using ::godot::VisualShaderNodeMultiplyAdd;
using ::godot::VisualShaderNodeOuterProduct;
using ::godot::VisualShaderNodeOutput;
using ::godot::VisualShaderNodeParameter;
using ::godot::VisualShaderNodeParameterRef;
using ::godot::VisualShaderNodeParticleAccelerator;
using ::godot::VisualShaderNodeParticleBoxEmitter;
using ::godot::VisualShaderNodeParticleConeVelocity;
using ::godot::VisualShaderNodeParticleEmit;
using ::godot::VisualShaderNodeParticleEmitter;
using ::godot::VisualShaderNodeParticleMeshEmitter;
using ::godot::VisualShaderNodeParticleMultiplyByAxisAngle;
using ::godot::VisualShaderNodeParticleOutput;
using ::godot::VisualShaderNodeParticleRandomness;
using ::godot::VisualShaderNodeParticleRingEmitter;
using ::godot::VisualShaderNodeParticleSphereEmitter;
using ::godot::VisualShaderNodeProximityFade;
using ::godot::VisualShaderNodeRandomRange;
using ::godot::VisualShaderNodeRemap;
using ::godot::VisualShaderNodeReroute;
using ::godot::VisualShaderNodeResizableBase;
using ::godot::VisualShaderNodeRotationByAxis;
using ::godot::VisualShaderNodeSDFRaymarch;
using ::godot::VisualShaderNodeSDFToScreenUV;
using ::godot::VisualShaderNodeSample3D;
using ::godot::VisualShaderNodeScreenNormalWorldSpace;
using ::godot::VisualShaderNodeScreenUVToSDF;
using ::godot::VisualShaderNodeSmoothStep;
using ::godot::VisualShaderNodeStep;
using ::godot::VisualShaderNodeSwitch;
using ::godot::VisualShaderNodeTexture2DArray;
using ::godot::VisualShaderNodeTexture2DArrayParameter;
using ::godot::VisualShaderNodeTexture2DParameter;
using ::godot::VisualShaderNodeTexture3D;
using ::godot::VisualShaderNodeTexture3DParameter;
using ::godot::VisualShaderNodeTexture;
using ::godot::VisualShaderNodeTextureParameter;
using ::godot::VisualShaderNodeTextureParameterTriplanar;
using ::godot::VisualShaderNodeTextureSDF;
using ::godot::VisualShaderNodeTextureSDFNormal;
using ::godot::VisualShaderNodeTransformCompose;
using ::godot::VisualShaderNodeTransformConstant;
using ::godot::VisualShaderNodeTransformDecompose;
using ::godot::VisualShaderNodeTransformFunc;
using ::godot::VisualShaderNodeTransformOp;
using ::godot::VisualShaderNodeTransformParameter;
using ::godot::VisualShaderNodeTransformVecMult;
using ::godot::VisualShaderNodeUIntConstant;
using ::godot::VisualShaderNodeUIntFunc;
using ::godot::VisualShaderNodeUIntOp;
using ::godot::VisualShaderNodeUIntParameter;
using ::godot::VisualShaderNodeUVFunc;
using ::godot::VisualShaderNodeUVPolarCoord;
using ::godot::VisualShaderNodeVarying;
using ::godot::VisualShaderNodeVaryingGetter;
using ::godot::VisualShaderNodeVaryingSetter;
using ::godot::VisualShaderNodeVec2Constant;
using ::godot::VisualShaderNodeVec2Parameter;
using ::godot::VisualShaderNodeVec3Constant;
using ::godot::VisualShaderNodeVec3Parameter;
using ::godot::VisualShaderNodeVec4Constant;
using ::godot::VisualShaderNodeVec4Parameter;
using ::godot::VisualShaderNodeVectorBase;
using ::godot::VisualShaderNodeVectorCompose;
using ::godot::VisualShaderNodeVectorDecompose;
using ::godot::VisualShaderNodeVectorDistance;
using ::godot::VisualShaderNodeVectorFunc;
using ::godot::VisualShaderNodeVectorLen;
using ::godot::VisualShaderNodeVectorOp;
using ::godot::VisualShaderNodeVectorRefract;
using ::godot::VisualShaderNodeWorldPositionFromDepth;
using ::godot::VoxelGI;
using ::godot::VoxelGIData;
using ::godot::WeakRef;
using ::godot::WebRTCDataChannel;
using ::godot::WebRTCDataChannelExtension;
using ::godot::WebRTCMultiplayerPeer;
using ::godot::WebRTCPeerConnection;
using ::godot::WebRTCPeerConnectionExtension;
using ::godot::WebSocketMultiplayerPeer;
using ::godot::WebSocketPeer;
using ::godot::WebXRInterface;
using ::godot::Window;
using ::godot::WorkerThreadPool;
using ::godot::World2D;
using ::godot::World3D;
using ::godot::WorldBoundaryShape2D;
using ::godot::WorldBoundaryShape3D;
using ::godot::WorldEnvironment;
using ::godot::Wrapped;
using ::godot::X509Certificate;
using ::godot::XMLParser;
using ::godot::XRAnchor3D;
using ::godot::XRBodyModifier3D;
using ::godot::XRBodyTracker;
using ::godot::XRCamera3D;
using ::godot::XRController3D;
using ::godot::XRControllerTracker;
using ::godot::XRFaceModifier3D;
using ::godot::XRFaceTracker;
using ::godot::XRHandModifier3D;
using ::godot::XRHandTracker;
using ::godot::XRInterface;
using ::godot::XRInterfaceExtension;
using ::godot::XRNode3D;
using ::godot::XROrigin3D;
using ::godot::XRPose;
using ::godot::XRPositionalTracker;
using ::godot::XRServer;
using ::godot::XRTracker;
using ::godot::XRVRS;
using ::godot::ZIPPacker;
using ::godot::ZIPReader;
using ::godot::_GlobalLock;
using ::godot::_GlobalNil;
using ::godot::_GlobalNilClass;
using ::godot::_err_flush_stdout;
using ::godot::_err_print_error;
using ::godot::_err_print_index_error;
using ::godot::_gde_UnexistingClass;
using ::godot::_gde_constant_get_bitfield_name;
using ::godot::_gde_constant_get_enum_name;
using ::godot::_get_element_count_ptr;
using ::godot::_global_lock;
using ::godot::_global_unlock;
using ::godot::_post_initialize;
using ::godot::_pre_initialize;
using ::godot::are_spans_equal;
using ::godot::call_get_argument_metadata;
using ::godot::call_get_argument_metadata_helper;
using ::godot::call_get_argument_type;
using ::godot::call_get_argument_type_helper;
using ::godot::call_get_argument_type_info;
using ::godot::call_get_argument_type_info_helper;
using ::godot::call_with_ptr_args;
using ::godot::call_with_ptr_args_helper;
using ::godot::call_with_ptr_args_ret_helper;
using ::godot::call_with_ptr_args_retc_helper;
using ::godot::call_with_ptr_args_static_method;
using ::godot::call_with_ptr_args_static_method_helper;
using ::godot::call_with_ptr_args_static_method_ret;
using ::godot::call_with_ptr_args_static_method_ret_helper;
using ::godot::call_with_ptr_argsc_helper;
using ::godot::call_with_variant_args;
using ::godot::call_with_variant_args_dv;
using ::godot::call_with_variant_args_helper;
using ::godot::call_with_variant_args_ret;
using ::godot::call_with_variant_args_ret_dv;
using ::godot::call_with_variant_args_ret_helper;
using ::godot::call_with_variant_args_retc;
using ::godot::call_with_variant_args_retc_dv;
using ::godot::call_with_variant_args_retc_helper;
using ::godot::call_with_variant_args_static;
using ::godot::call_with_variant_args_static_dv;
using ::godot::call_with_variant_args_static_ret;
using ::godot::call_with_variant_args_static_ret_dv;
using ::godot::call_with_variant_argsc_dv;
using ::godot::call_with_variant_argsc_helper;
using ::godot::can_set_variant_internal_value;
using ::godot::copy_arr_placement;
using ::godot::create_custom_callable_function_pointer;
using ::godot::create_custom_callable_static_function_pointer;
using ::godot::create_method_bind;
using ::godot::create_static_method_bind;
using ::godot::create_vararg_method_bind;
using ::godot::destruct_arr_placement;
using ::godot::enum_qualified_name_to_class_info_name;
using ::godot::hash64_murmur3_64;
using ::godot::hash_djb2;
using ::godot::hash_djb2_buffer;
using ::godot::hash_djb2_one_32;
using ::godot::hash_djb2_one_64;
using ::godot::hash_djb2_one_float;
using ::godot::hash_djb2_one_float_64;
using ::godot::hash_fmix32;
using ::godot::hash_murmur3_buffer;
using ::godot::hash_murmur3_one_32;
using ::godot::hash_murmur3_one_64;
using ::godot::hash_murmur3_one_double;
using ::godot::hash_murmur3_one_float;
using ::godot::hash_murmur3_one_real;
using ::godot::hash_one_uint64;
using ::godot::hash_rotl32;
using ::godot::hash_table_size_primes;
using ::godot::hash_table_size_primes_inv;
using ::godot::is_ascii_alphabet_char;
using ::godot::is_ascii_alphanumeric_char;
using ::godot::is_ascii_identifier_char;
using ::godot::is_ascii_lower_case;
using ::godot::is_ascii_upper_case;
using ::godot::is_binary_digit;
using ::godot::is_control;
using ::godot::is_digit;
using ::godot::is_fully_defined;
using ::godot::is_fully_defined_v;
using ::godot::is_hex_digit;
using ::godot::is_linebreak;
using ::godot::is_print_verbose_enabled;
using ::godot::is_punct;
using ::godot::is_symbol;
using ::godot::is_underscore;
using ::godot::is_unicode_identifier_continue;
using ::godot::is_unicode_identifier_start;
using ::godot::is_unicode_letter;
using ::godot::is_unicode_lower_case;
using ::godot::is_unicode_upper_case;
using ::godot::is_whitespace;
using ::godot::is_zero_constructible;
using ::godot::is_zero_constructible_v;
using ::godot::itos;
using ::godot::lowercase_letter;
using ::godot::memarr_len;
using ::godot::memdelete;
using ::godot::memdelete_allocator;
using ::godot::memdelete_arr;
using ::godot::memnew_arr_placement;
using ::godot::memnew_arr_template;
using ::godot::memnew_result;
using ::godot::memnew_result_t;
using ::godot::operator!=;
using ::godot::operator*;
using ::godot::operator+;
using ::godot::operator==;
using ::godot::postinitialize_handler;
using ::godot::print_error;
using ::godot::print_line;
using ::godot::print_line_rich;
using ::godot::print_verbose;
using ::godot::real_t;
using ::godot::rtos;
using ::godot::rtoss;
using ::godot::snarray;
using ::godot::snarray_add_str;
using ::godot::std_size;
using ::godot::uitos;
using ::godot::unicode_letter;
using ::godot::uppercase_letter;
using ::godot::vec3_cross;
using ::godot::vec3_dot;
using ::godot::vformat;
using ::godot::xid_continue;
using ::godot::xid_start;
using enum ::godot::ClockDirection;
using enum ::godot::Corner;
using enum ::godot::Error;
using enum ::godot::EulerOrder;
using enum ::godot::HorizontalAlignment;
using enum ::godot::InlineAlignment;
using enum ::godot::JoyAxis;
using enum ::godot::JoyButton;
using enum ::godot::Key;
using enum ::godot::KeyLocation;
using enum ::godot::KeyModifierMask;
using enum ::godot::MIDIMessage;
using enum ::godot::MethodFlags;
using enum ::godot::ModuleInitializationLevel;
using enum ::godot::MouseButton;
using enum ::godot::MouseButtonMask;
using enum ::godot::Orientation;
using enum ::godot::PropertyHint;
using enum ::godot::PropertyUsageFlags;
using enum ::godot::Side;
using enum ::godot::VerticalAlignment;
}

export namespace godot::CoreBind {
using ::godot::CoreBind::Mutex;
}

export namespace godot::Math {
using ::godot::Math::E;
using ::godot::Math::INF;
using ::godot::Math::LN2;
using ::godot::Math::NaN;
using ::godot::Math::PI;
using ::godot::Math::SQRT12;
using ::godot::Math::SQRT13;
using ::godot::Math::SQRT2;
using ::godot::Math::SQRT3;
using ::godot::Math::TAU;
using ::godot::Math::abs;
using ::godot::Math::acos;
using ::godot::Math::acosh;
using ::godot::Math::angle_difference;
using ::godot::Math::asin;
using ::godot::Math::asinh;
using ::godot::Math::atan2;
using ::godot::Math::atan;
using ::godot::Math::atanh;
using ::godot::Math::bezier_derivative;
using ::godot::Math::bezier_interpolate;
using ::godot::Math::ceil;
using ::godot::Math::clamp;
using ::godot::Math::closest_power_of_2;
using ::godot::Math::cos;
using ::godot::Math::cosh;
using ::godot::Math::cubic_interpolate;
using ::godot::Math::cubic_interpolate_angle;
using ::godot::Math::cubic_interpolate_angle_in_time;
using ::godot::Math::cubic_interpolate_in_time;
using ::godot::Math::db_to_linear;
using ::godot::Math::deg_to_rad;
using ::godot::Math::division_no_overflow;
using ::godot::Math::division_round_up;
using ::godot::Math::exp;
using ::godot::Math::fast_ftoi;
using ::godot::Math::floor;
using ::godot::Math::floor_log2;
using ::godot::Math::fmod;
using ::godot::Math::fposmod;
using ::godot::Math::fposmodp;
using ::godot::Math::fract;
using ::godot::Math::get_num_bits;
using ::godot::Math::get_shift_from_power_of_2;
using ::godot::Math::half_to_float;
using ::godot::Math::halfbits_to_floatbits;
using ::godot::Math::halfptr_to_float;
using ::godot::Math::inverse_lerp;
using ::godot::Math::is_equal_approx;
using ::godot::Math::is_finite;
using ::godot::Math::is_inf;
using ::godot::Math::is_nan;
using ::godot::Math::is_power_of_2;
using ::godot::Math::is_same;
using ::godot::Math::is_zero_approx;
using ::godot::Math::lerp;
using ::godot::Math::lerp_angle;
using ::godot::Math::linear_to_db;
using ::godot::Math::log1p;
using ::godot::Math::log2;
using ::godot::Math::log;
using ::godot::Math::make_half_float;
using ::godot::Math::max;
using ::godot::Math::min;
using ::godot::Math::modf;
using ::godot::Math::modulo_no_overflow;
using ::godot::Math::move_toward;
using ::godot::Math::nearest_power_of_2_templated;
using ::godot::Math::nearest_shift;
using ::godot::Math::next_power_of_2;
using ::godot::Math::pingpong;
using ::godot::Math::posmod;
using ::godot::Math::pow;
using ::godot::Math::previous_power_of_2;
using ::godot::Math::rad_to_deg;
using ::godot::Math::remap;
using ::godot::Math::rotate_toward;
using ::godot::Math::round;
using ::godot::Math::sign;
using ::godot::Math::sin;
using ::godot::Math::sinc;
using ::godot::Math::sincn;
using ::godot::Math::sinh;
using ::godot::Math::smoothstep;
using ::godot::Math::snap_scalar;
using ::godot::Math::snap_scalar_separation;
using ::godot::Math::snapped;
using ::godot::Math::sqrt;
using ::godot::Math::tan;
using ::godot::Math::tanh;
using ::godot::Math::wrapf;
using ::godot::Math::wrapi;
}

export namespace godot::Memory {
using ::godot::Memory::DATA_OFFSET;
using ::godot::Memory::ELEMENT_OFFSET;
using ::godot::Memory::SIZE_OFFSET;
using ::godot::Memory::alloc_static;
using ::godot::Memory::alloc_static_zeroed;
using ::godot::Memory::free_static;
using ::godot::Memory::get_aligned_address;
using ::godot::Memory::realloc_static;
}

export namespace godot::gdextension_interface {
using ::godot::gdextension_interface::array_operator_index;
using ::godot::gdextension_interface::array_operator_index_const;
using ::godot::gdextension_interface::array_ref;
using ::godot::gdextension_interface::array_set_typed;
using ::godot::gdextension_interface::callable_custom_create2;
using ::godot::gdextension_interface::callable_custom_create;
using ::godot::gdextension_interface::callable_custom_get_userdata;
using ::godot::gdextension_interface::classdb_construct_object2;
using ::godot::gdextension_interface::classdb_construct_object3;
using ::godot::gdextension_interface::classdb_construct_object;
using ::godot::gdextension_interface::classdb_get_class_tag;
using ::godot::gdextension_interface::classdb_get_method_bind;
using ::godot::gdextension_interface::classdb_register_extension_class2;
using ::godot::gdextension_interface::classdb_register_extension_class3;
using ::godot::gdextension_interface::classdb_register_extension_class4;
using ::godot::gdextension_interface::classdb_register_extension_class5;
using ::godot::gdextension_interface::classdb_register_extension_class6;
using ::godot::gdextension_interface::classdb_register_extension_class;
using ::godot::gdextension_interface::classdb_register_extension_class_integer_constant;
using ::godot::gdextension_interface::classdb_register_extension_class_method;
using ::godot::gdextension_interface::classdb_register_extension_class_property;
using ::godot::gdextension_interface::classdb_register_extension_class_property_group;
using ::godot::gdextension_interface::classdb_register_extension_class_property_indexed;
using ::godot::gdextension_interface::classdb_register_extension_class_property_subgroup;
using ::godot::gdextension_interface::classdb_register_extension_class_signal;
using ::godot::gdextension_interface::classdb_register_extension_class_virtual_method;
using ::godot::gdextension_interface::classdb_unregister_extension_class;
using ::godot::gdextension_interface::dictionary_operator_index;
using ::godot::gdextension_interface::dictionary_operator_index_const;
using ::godot::gdextension_interface::dictionary_set_typed;
using ::godot::gdextension_interface::editor_add_plugin;
using ::godot::gdextension_interface::editor_help_load_xml_from_utf8_chars;
using ::godot::gdextension_interface::editor_help_load_xml_from_utf8_chars_and_len;
using ::godot::gdextension_interface::editor_register_get_classes_used_callback;
using ::godot::gdextension_interface::editor_remove_plugin;
using ::godot::gdextension_interface::file_access_get_buffer;
using ::godot::gdextension_interface::file_access_store_buffer;
using ::godot::gdextension_interface::get_godot_version2;
using ::godot::gdextension_interface::get_godot_version;
using ::godot::gdextension_interface::get_library_path;
using ::godot::gdextension_interface::get_native_struct_size;
using ::godot::gdextension_interface::get_proc_address;
using ::godot::gdextension_interface::get_variant_from_type_constructor;
using ::godot::gdextension_interface::get_variant_to_type_constructor;
using ::godot::gdextension_interface::global_get_singleton;
using ::godot::gdextension_interface::godot_version;
using ::godot::gdextension_interface::image_ptr;
using ::godot::gdextension_interface::image_ptrw;
using ::godot::gdextension_interface::library;
using ::godot::gdextension_interface::mem_alloc2;
using ::godot::gdextension_interface::mem_alloc;
using ::godot::gdextension_interface::mem_free2;
using ::godot::gdextension_interface::mem_free;
using ::godot::gdextension_interface::mem_realloc2;
using ::godot::gdextension_interface::mem_realloc;
using ::godot::gdextension_interface::object_call_script_method;
using ::godot::gdextension_interface::object_cast_to;
using ::godot::gdextension_interface::object_destroy;
using ::godot::gdextension_interface::object_free_instance_binding;
using ::godot::gdextension_interface::object_get_class_name;
using ::godot::gdextension_interface::object_get_instance_binding;
using ::godot::gdextension_interface::object_get_instance_from_id;
using ::godot::gdextension_interface::object_get_instance_id;
using ::godot::gdextension_interface::object_get_script_instance;
using ::godot::gdextension_interface::object_has_script_method;
using ::godot::gdextension_interface::object_method_bind_call;
using ::godot::gdextension_interface::object_method_bind_ptrcall;
using ::godot::gdextension_interface::object_set_instance;
using ::godot::gdextension_interface::object_set_instance_binding;
using ::godot::gdextension_interface::object_set_script_instance;
using ::godot::gdextension_interface::packed_byte_array_operator_index;
using ::godot::gdextension_interface::packed_byte_array_operator_index_const;
using ::godot::gdextension_interface::packed_color_array_operator_index;
using ::godot::gdextension_interface::packed_color_array_operator_index_const;
using ::godot::gdextension_interface::packed_float32_array_operator_index;
using ::godot::gdextension_interface::packed_float32_array_operator_index_const;
using ::godot::gdextension_interface::packed_float64_array_operator_index;
using ::godot::gdextension_interface::packed_float64_array_operator_index_const;
using ::godot::gdextension_interface::packed_int32_array_operator_index;
using ::godot::gdextension_interface::packed_int32_array_operator_index_const;
using ::godot::gdextension_interface::packed_int64_array_operator_index;
using ::godot::gdextension_interface::packed_int64_array_operator_index_const;
using ::godot::gdextension_interface::packed_string_array_operator_index;
using ::godot::gdextension_interface::packed_string_array_operator_index_const;
using ::godot::gdextension_interface::packed_vector2_array_operator_index;
using ::godot::gdextension_interface::packed_vector2_array_operator_index_const;
using ::godot::gdextension_interface::packed_vector3_array_operator_index;
using ::godot::gdextension_interface::packed_vector3_array_operator_index_const;
using ::godot::gdextension_interface::packed_vector4_array_operator_index;
using ::godot::gdextension_interface::packed_vector4_array_operator_index_const;
using ::godot::gdextension_interface::placeholder_script_instance_create;
using ::godot::gdextension_interface::placeholder_script_instance_update;
using ::godot::gdextension_interface::print_error;
using ::godot::gdextension_interface::print_error_with_message;
using ::godot::gdextension_interface::print_script_error;
using ::godot::gdextension_interface::print_script_error_with_message;
using ::godot::gdextension_interface::print_warning;
using ::godot::gdextension_interface::print_warning_with_message;
using ::godot::gdextension_interface::ref_get_object;
using ::godot::gdextension_interface::ref_set_object;
using ::godot::gdextension_interface::register_main_loop_callbacks;
using ::godot::gdextension_interface::script_instance_create2;
using ::godot::gdextension_interface::script_instance_create3;
using ::godot::gdextension_interface::script_instance_create;
using ::godot::gdextension_interface::string_name_new_with_latin1_chars;
using ::godot::gdextension_interface::string_name_new_with_utf8_chars;
using ::godot::gdextension_interface::string_name_new_with_utf8_chars_and_len;
using ::godot::gdextension_interface::string_new_with_latin1_chars;
using ::godot::gdextension_interface::string_new_with_latin1_chars_and_len;
using ::godot::gdextension_interface::string_new_with_utf16_chars;
using ::godot::gdextension_interface::string_new_with_utf16_chars_and_len2;
using ::godot::gdextension_interface::string_new_with_utf16_chars_and_len;
using ::godot::gdextension_interface::string_new_with_utf32_chars;
using ::godot::gdextension_interface::string_new_with_utf32_chars_and_len;
using ::godot::gdextension_interface::string_new_with_utf8_chars;
using ::godot::gdextension_interface::string_new_with_utf8_chars_and_len2;
using ::godot::gdextension_interface::string_new_with_utf8_chars_and_len;
using ::godot::gdextension_interface::string_new_with_wide_chars;
using ::godot::gdextension_interface::string_new_with_wide_chars_and_len;
using ::godot::gdextension_interface::string_operator_index;
using ::godot::gdextension_interface::string_operator_index_const;
using ::godot::gdextension_interface::string_operator_plus_eq_c32str;
using ::godot::gdextension_interface::string_operator_plus_eq_char;
using ::godot::gdextension_interface::string_operator_plus_eq_cstr;
using ::godot::gdextension_interface::string_operator_plus_eq_string;
using ::godot::gdextension_interface::string_operator_plus_eq_wcstr;
using ::godot::gdextension_interface::string_resize;
using ::godot::gdextension_interface::string_to_latin1_chars;
using ::godot::gdextension_interface::string_to_utf16_chars;
using ::godot::gdextension_interface::string_to_utf32_chars;
using ::godot::gdextension_interface::string_to_utf8_chars;
using ::godot::gdextension_interface::string_to_wide_chars;
using ::godot::gdextension_interface::token;
using ::godot::gdextension_interface::variant_booleanize;
using ::godot::gdextension_interface::variant_call;
using ::godot::gdextension_interface::variant_call_static;
using ::godot::gdextension_interface::variant_can_convert;
using ::godot::gdextension_interface::variant_can_convert_strict;
using ::godot::gdextension_interface::variant_construct;
using ::godot::gdextension_interface::variant_destroy;
using ::godot::gdextension_interface::variant_duplicate;
using ::godot::gdextension_interface::variant_evaluate;
using ::godot::gdextension_interface::variant_get;
using ::godot::gdextension_interface::variant_get_constant_value;
using ::godot::gdextension_interface::variant_get_indexed;
using ::godot::gdextension_interface::variant_get_keyed;
using ::godot::gdextension_interface::variant_get_named;
using ::godot::gdextension_interface::variant_get_object_instance_id;
using ::godot::gdextension_interface::variant_get_ptr_builtin_method;
using ::godot::gdextension_interface::variant_get_ptr_constructor;
using ::godot::gdextension_interface::variant_get_ptr_destructor;
using ::godot::gdextension_interface::variant_get_ptr_getter;
using ::godot::gdextension_interface::variant_get_ptr_indexed_getter;
using ::godot::gdextension_interface::variant_get_ptr_indexed_setter;
using ::godot::gdextension_interface::variant_get_ptr_internal_getter;
using ::godot::gdextension_interface::variant_get_ptr_keyed_checker;
using ::godot::gdextension_interface::variant_get_ptr_keyed_getter;
using ::godot::gdextension_interface::variant_get_ptr_keyed_setter;
using ::godot::gdextension_interface::variant_get_ptr_operator_evaluator;
using ::godot::gdextension_interface::variant_get_ptr_setter;
using ::godot::gdextension_interface::variant_get_ptr_utility_function;
using ::godot::gdextension_interface::variant_get_type;
using ::godot::gdextension_interface::variant_get_type_by_name;
using ::godot::gdextension_interface::variant_get_type_name;
using ::godot::gdextension_interface::variant_has_key;
using ::godot::gdextension_interface::variant_has_member;
using ::godot::gdextension_interface::variant_has_method;
using ::godot::gdextension_interface::variant_hash;
using ::godot::gdextension_interface::variant_hash_compare;
using ::godot::gdextension_interface::variant_iter_get;
using ::godot::gdextension_interface::variant_iter_init;
using ::godot::gdextension_interface::variant_iter_next;
using ::godot::gdextension_interface::variant_new_copy;
using ::godot::gdextension_interface::variant_new_nil;
using ::godot::gdextension_interface::variant_recursive_hash;
using ::godot::gdextension_interface::variant_set;
using ::godot::gdextension_interface::variant_set_indexed;
using ::godot::gdextension_interface::variant_set_keyed;
using ::godot::gdextension_interface::variant_set_named;
using ::godot::gdextension_interface::variant_stringify;
using ::godot::gdextension_interface::worker_thread_pool_add_native_group_task;
using ::godot::gdextension_interface::worker_thread_pool_add_native_task;
using ::godot::gdextension_interface::xml_parser_open_buffer;
}

export namespace godot::helpers {
using ::godot::helpers::append_all;
}

export namespace godot::internal {
using ::godot::internal::DocDataRegistration;
using ::godot::internal::EngineClassRegistration;
using ::godot::internal::EngineClassRegistrationCallback;
using ::godot::internal::VariantInternalType;
using ::godot::internal::_call_builtin_constructor;
using ::godot::internal::_call_builtin_method_ptr_no_ret;
using ::godot::internal::_call_builtin_method_ptr_ret;
using ::godot::internal::_call_builtin_method_ptr_ret_obj;
using ::godot::internal::_call_builtin_operator_ptr;
using ::godot::internal::_call_builtin_ptr_getter;
using ::godot::internal::_call_native_mb_no_ret;
using ::godot::internal::_call_native_mb_ret;
using ::godot::internal::_call_native_mb_ret_obj;
using ::godot::internal::_call_utility_no_ret;
using ::godot::internal::_call_utility_ret;
using ::godot::internal::_call_utility_ret_obj;
using ::godot::internal::add_engine_class_registration_callback;
using ::godot::internal::create_c_property_list;
using ::godot::internal::create_callable_from_ccmp;
using ::godot::internal::free_c_property_list;
using ::godot::internal::get_builtin_getter;
using ::godot::internal::get_builtin_method;
using ::godot::internal::get_builtin_setter;
using ::godot::internal::get_method_bind;
using ::godot::internal::get_object_instance_binding;
using ::godot::internal::get_utility_function;
using ::godot::internal::load_gdextension_interface;
using ::godot::internal::register_engine_class;
using ::godot::internal::register_engine_classes;
}
