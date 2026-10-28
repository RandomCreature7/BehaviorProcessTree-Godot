#include "behavior_node_instance_base.h"
#include "godot_cpp/variant/signal.hpp"
#include "godot_cpp/variant/variant.hpp"
#include <cstddef>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void BehaviorNodeInstanceBase::_bind_methods(){
    
    //---------------Connection Out---------------
    ClassDB::bind_method(
        D_METHOD("set_connection_out", "new_connection_out"), 
        &BehaviorNodeInstanceBase::set_connection_out
    );

    ClassDB::bind_method(
        D_METHOD("get_connection_out"), 
        &BehaviorNodeInstanceBase::get_connection_out
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "connection_out", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_DEFAULT),
        "set_connection_out",
        "get_connection_out"
    );
    
    ADD_SIGNAL(
        MethodInfo(
            "connection_out_changed", 
            PropertyInfo(Variant::INT, "mode")
            )
        );
    //---------------Connection Out---------------
    
    //---------------Data Get/Set---------------
    ClassDB::bind_method(
        D_METHOD("setup", "new_data"),
        &BehaviorNodeInstanceBase::setup
    );

    ClassDB::bind_method(
        D_METHOD("get_data"),
        &BehaviorNodeInstanceBase::get_data
    );
    
    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "data", PROPERTY_HINT_RESOURCE_TYPE, "", PROPERTY_USAGE_DEFAULT),
        "",
        "get_data"
    );
    //---------------Data Get/Set---------------

    //--------------Local Context--------------
    ClassDB::bind_method(
        D_METHOD("set_local_context", "new_context"),
        &BehaviorNodeInstanceBase::set_local_context
    );

    ClassDB::bind_method(
        D_METHOD("get_local_context"),
        &BehaviorNodeInstanceBase::get_local_context
    );
    
    ADD_PROPERTY(
        PropertyInfo(Variant::ARRAY, "local_context", PROPERTY_HINT_ARRAY_TYPE, "", PROPERTY_USAGE_DEFAULT),
        "set_local_context",
        "get_local_context"
    );

    //--------------Local Context--------------
}

#pragma region Construct/Destruct
BehaviorNodeInstanceBase::BehaviorNodeInstanceBase(){
    //StringName Re-use pattern 
    static const StringName signal_name("connection_out_changed");
    connection_out_changed = Signal(this, signal_name);
}

BehaviorNodeInstanceBase::~BehaviorNodeInstanceBase(){

}
#pragma endregion Construct/Destruct

#pragma region Connection
BehaviorNodeInstanceBase* BehaviorNodeInstanceBase::get_connection_out(){
    return connection_out.get_object();
}

void BehaviorNodeInstanceBase::set_connection_out(BehaviorNodeInstanceBase *node){
    //Local connection out set to target node
    connection_out.overwrite(node);
    connection_out_changed.emit(node);
}
#pragma endregion Connection

#pragma region Context

void BehaviorNodeInstanceBase::set_local_context(Array new_context){
    local_context = new_context;
}

Array BehaviorNodeInstanceBase::get_local_context(){
    return local_context;
}

#pragma endregion Context