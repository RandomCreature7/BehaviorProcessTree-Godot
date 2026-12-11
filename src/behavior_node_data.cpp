#include "behavior_node_data.h"
#include "bni/behavior_node_instance_base.h"
#include <godot_cpp/classes/global_constants.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void BehaviorNodeData::_bind_methods(){

    //-------------------StateName----------------
    ClassDB::bind_method(
        D_METHOD("set_state_name", "name"),
        &BehaviorNodeData::set_state_name
    );

    ClassDB::bind_method(
        D_METHOD("get_state_name"),
        &BehaviorNodeData::get_state_name
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING_NAME, "state_name", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_DEFAULT),
        "set_state_name",
        "get_state_name"
    );
    //---------------------------------------------

    //-------------------Initialise--------------------
    ClassDB::bind_method(
        D_METHOD("set_use_extended_init", "value"), 
        &BehaviorNodeData::set_use_extended_init
    );

    ClassDB::bind_method(
        D_METHOD("get_use_extended_init"), 
        &BehaviorNodeData::get_use_extended_init
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::BOOL, "use_extended_init", PROPERTY_HINT_NONE),
        "set_use_extended_init",
        "get_use_extended_init"
    );

    GDVIRTUAL_BIND(extended_init, "context", "storage");
    //-------------------------------------------------

    //----------------Process Function--------------
    ClassDB::bind_method(
        D_METHOD("process_function", "context", "storage"),
        &BehaviorNodeData::process_function
    );
    
    //------------Virtual process function------------
    GDVIRTUAL_BIND(_virtual_process_function, "context", "storage");

    ClassDB::bind_method(
        D_METHOD("set_use_virtual_process_func", "value"),
        &BehaviorNodeData::set_use_virtual_process_func
    );

    ClassDB::bind_method(
        D_METHOD("get_use_virtual_process_func"),
        &BehaviorNodeData::get_use_virtual_process_func
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::BOOL, "use_virtual_process_func", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_DEFAULT),
        "set_use_virtual_process_func",
        "get_use_virtual_process_func"
    );

    //------------Virtual condition function------------
    GDVIRTUAL_BIND(_virtual_condition_function, "context", "storage");

    ClassDB::bind_method(
        D_METHOD("set_use_virtual_condition_func", "value"),
        &BehaviorNodeData::set_use_virtual_condition_func
    );

    ClassDB::bind_method(
        D_METHOD("get_use_virtual_condition_func"),
        &BehaviorNodeData::get_use_virtual_condition_func
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::BOOL, "use_virtual_condition_func", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_DEFAULT),
        "set_use_virtual_condition_func",
        "get_use_virtual_condition_func"
    );
}

//NOTE: How to create callables from C++ :steamhappy:
//process_function_callable = callable_mp(this, &BehaviorNodeData::default_process_function);

#pragma region Construct/Destruct
BehaviorNodeData::BehaviorNodeData(){
}

BehaviorNodeData::~BehaviorNodeData(){
}
#pragma endregion Construct/Destruct



#pragma region Initialise 
void BehaviorNodeData::set_use_extended_init(bool value){
    use_extended_init = value;
}

bool BehaviorNodeData::get_use_extended_init(){
    return use_extended_init;
}

void BehaviorNodeData::extended_init_wrapper(ContextType context, StorageType storage){
    GDVIRTUAL_CALL(extended_init, context, storage);
}
#pragma endregion Initialise

#pragma region State Name
void BehaviorNodeData::set_state_name(const StringName& name){
    state_name = name;
}
//void BehaviorNodeData::set_state_name(const String& name){
//    state_name = name;}

StringName BehaviorNodeData::get_state_name(){
    return state_name;
}
#pragma endregion State Name

#pragma region Process
bool BehaviorNodeData::process_function(ContextType context, StorageType storage){
    //If condition fails, Dont process
    if(!condition_function(context, storage)) return false;

    //Otherwise Select mode and Process
    if(use_virtual_process_func){
        GDVIRTUAL_CALL(_virtual_process_function, context, storage);        
    }
    else{
        
    }
    return true;
}

void BehaviorNodeData::set_use_virtual_process_func(bool value){
    use_virtual_process_func = value;
}
bool BehaviorNodeData::get_use_virtual_process_func(){
    return use_virtual_process_func;
}

#pragma endregion Process

#pragma region Condition
bool BehaviorNodeData::condition_function(ContextType context, StorageType storage){
    if(use_virtual_condition_func){
        bool ret = false;
        GDVIRTUAL_CALL(_virtual_condition_function, context, storage, ret);
        Object::cast_to<BehaviorNodeInstanceBase>(context[0])->state = ret;
        return ret;
    }
    else{
        Object::cast_to<BehaviorNodeInstanceBase>(context[0])->state = true;
        return true;
    }
}

void BehaviorNodeData::set_use_virtual_condition_func(bool value){
    use_virtual_condition_func = value;
}
bool BehaviorNodeData::get_use_virtual_condition_func(){
    return use_virtual_condition_func;
}
#pragma endregion Condition