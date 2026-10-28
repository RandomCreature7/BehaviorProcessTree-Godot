#include "register_types.h"

//Required
#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

//My includes Include 
#include "bni/behavior_node_multi.h"
#include "bni/behavior_node_sequential.h"
#include "bni/behavior_node_single.h"
#include "godot_cpp/core/class_db.hpp"

#include "behavior_node_data.h"
#include "bni/behavior_node_instance_base.h"
#include "behavior_process_tree.h"

using namespace godot;

void initialize_behavior_process_module(ModuleInitializationLevel p_level){
    if(p_level != MODULE_INITIALIZATION_LEVEL_SCENE){
        return;
    }
    //Data
    GDREGISTER_CLASS(BehaviorNodeData);
    
    //Master Class
    GDREGISTER_ABSTRACT_CLASS(BehaviorNodeInstanceBase)
    
    //Single Data
    GDREGISTER_CLASS(BehaviorNodeSingle);
    
    //Multiple Data
    GDREGISTER_ABSTRACT_CLASS(BehaviorNodeMulti);
    GDREGISTER_CLASS(BehaviorNodeSequential);

    //Tree
    GDREGISTER_CLASS(BehaviorProcessTree);
}

void uninitialize_behavior_process_module(ModuleInitializationLevel p_level){
    if(p_level != MODULE_INITIALIZATION_LEVEL_SCENE){
        return;
    }
}

extern "C" {
    GDExtensionBool GDE_EXPORT behavior_process_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization)
    {
        godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

        init_obj.register_initializer(initialize_behavior_process_module);
        init_obj.register_terminator(uninitialize_behavior_process_module);
        init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

        return init_obj.init();
    }
}