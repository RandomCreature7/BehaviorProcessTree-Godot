#include "register_types.h"

//Required
#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

//My includes Include 
#include "behavior_node_base.h"
#include "flock_agent_3d.h"
#include "flock_behavior_server_3d.h"
#include "godot_cpp/core/class_db.hpp"


using namespace godot;

void initialize_flocking_agents_module(ModuleInitializationLevel p_level){
    if(p_level != MODULE_INITIALIZATION_LEVEL_SCENE){
        return;
    }

    GDREGISTER_CLASS(BehaviorNodeBase);
    GDREGISTER_CLASS(FlockAgent3D);
    GDREGISTER_CLASS(FlockBehaviorServer3D);
    GDREGISTER_ABSTRACT_CLASS(BehaviorNodeBase)
}

void uninitialize_flocking_agents_module(ModuleInitializationLevel p_level){
    if(p_level != MODULE_INITIALIZATION_LEVEL_SCENE){
        return;
    }
}

extern "C" {
    GDExtensionBool GDE_EXPORT flocking_agents_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization)
    {
        godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

        init_obj.register_initializer(initialize_flocking_agents_module);
        init_obj.register_terminator(uninitialize_flocking_agents_module);
        init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

        return init_obj.init();
    }
}