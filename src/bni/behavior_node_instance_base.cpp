#include "behavior_node_instance_base.h"
#include "godot_cpp/variant/signal.hpp"
#include "godot_cpp/variant/variant.hpp"
#include <cstddef>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void BehaviorNodeInstanceBase::_bind_methods(){
    
    ClassDB::bind_method(
        D_METHOD("set_state", "value"),
        &BehaviorNodeInstanceBase::set_state
    );

    ClassDB::bind_method(
        D_METHOD("get_state"),
        &BehaviorNodeInstanceBase::get_state
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::BOOL, "state"),
        "set_state",
        "get_state"
    );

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
            PropertyInfo(Variant::OBJECT, "new_connection")
            )
        );
    ADD_SIGNAL(
        MethodInfo(
            "deep_connection_changed",
            PropertyInfo(Variant::OBJECT, "source_node")
        )
    );
    //-------------------------------------------------

    //---------------Data Get/Set---------------
    ClassDB::bind_method(
        D_METHOD("set_data", "new_data"),
        &BehaviorNodeInstanceBase::set_data
    );

    ClassDB::bind_method(
        D_METHOD("get_data"),
        &BehaviorNodeInstanceBase::get_data
    );
    
    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "data", PROPERTY_HINT_RESOURCE_TYPE, "BehaviorNodeData", PROPERTY_USAGE_DEFAULT),
        "set_data",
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
        PropertyInfo(Variant::DICTIONARY, "local_context", PROPERTY_HINT_DICTIONARY_TYPE),
        "set_local_context",
        "get_local_context"
    );
    //--------------Local Context--------------
}

#pragma region Construct/Destruct
BehaviorNodeInstanceBase::BehaviorNodeInstanceBase(){
    //StringName Re-use pattern 
    static const StringName coc_signal_name("connection_out_changed");
    connection_out_changed = Signal(this, coc_signal_name);
    
    static const StringName process_condition_complete_signal_name("process_condition_complete");
    process_condition_complete = Signal(this, process_condition_complete_signal_name);
}

BehaviorNodeInstanceBase::~BehaviorNodeInstanceBase(){

}
#pragma endregion Construct/Destruct

void BehaviorNodeInstanceBase::set_state(bool value){
    state = value;
}
bool BehaviorNodeInstanceBase::get_state(){
    return state;
}

#pragma region Connection
BehaviorNodeInstanceBase* BehaviorNodeInstanceBase::get_connection_out(){
    return connection_out.get_object();
}

void BehaviorNodeInstanceBase::set_connection_out(BehaviorNodeInstanceBase *node){
    auto on_changed_call = callable_mp(this, &BehaviorNodeInstanceBase::on_connection_changed);

    //Cleanup signals
    if(!connection_out.is_null()){
        auto c = connection_out.get_object();
        c->connection_out_changed.disconnect(on_changed_call);
    }

    //Local connection out set to target node
    connection_out.overwrite(node);
    
    //Attach signals
    node->connection_out_changed.connect(on_changed_call);

    //Emit Changes
    connection_out_changed.emit(this, 0);
}

void BehaviorNodeInstanceBase::on_connection_changed(BehaviorNodeInstanceBase* source_node, int depth){
    connection_out_changed.emit(source_node, ++depth);
}
#pragma endregion Connection

#pragma region Initialise 
void BehaviorNodeInstanceBase::initialise(StorageType storage){
    local_context = {this};
    if(data->use_extended_init == true){
        data->extended_init_wrapper(local_context, storage);
    }
    propogate_initialisation(storage);
}

void BehaviorNodeInstanceBase::propogate_initialisation(StorageType storage){
    if(!connection_out.is_null()){
        connection_out.get_object()->initialise(storage);
    }
}
#pragma endregion Initialise

#pragma region Context
void BehaviorNodeInstanceBase::set_local_context(ContextType new_context){
    local_context = new_context;
}

ContextType BehaviorNodeInstanceBase::get_local_context(){
    return local_context;
}
#pragma endregion Context

#pragma region Get/Set Data
Ref<BehaviorNodeData> BehaviorNodeInstanceBase::get_data(){
    return data;
}

void BehaviorNodeInstanceBase::set_data(const Ref<BehaviorNodeData> &new_data){
    data = new_data;
}
#pragma endregion Get/Set Data