#include "behavior_process_tree.h"
#include "bni/behavior_node_instance_base.h"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/callable.hpp"
#include "godot_cpp/variant/signal.hpp"
#include "godot_cpp/variant/typed_array.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "safe_object.h"
#include <algorithm>
#include <cstddef>

using namespace godot;

#pragma region Bind Methods
void BehaviorProcessTree::_bind_methods(){

    //---------------TimeProcessMode---------------
    ClassDB::bind_method(
        D_METHOD("set_time_process_mode", "mode"), 
        &BehaviorProcessTree::set_time_process_mode
    );

    ClassDB::bind_method(
        D_METHOD("get_time_process_mode"), 
        &BehaviorProcessTree::get_time_process_mode
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "time_process_mode", PROPERTY_HINT_ENUM, "MANUAL:0,PROCESS:1,PHYSICS_PROCESS:2"),
        "set_time_process_mode",
        "get_time_process_mode");

    BIND_ENUM_CONSTANT(MANUAL);
    BIND_ENUM_CONSTANT(PROCESS);
    BIND_ENUM_CONSTANT(PHYSICS_PROCESS);
    //---------------TimeProcessMode---------------

    //---------------Owned Nodes---------------
    ClassDB::bind_method(
        D_METHOD("get_owned_node_at", "index"), 
        &BehaviorProcessTree::get_owned_node_at
    );

    ClassDB::bind_method(
        D_METHOD("erase_node_at", "index"), 
        &BehaviorProcessTree::erase_node_at
    );

    ClassDB::bind_method(
        D_METHOD("erase_node", "node"), 
        &BehaviorProcessTree::erase_node
    );

    ClassDB::bind_method(
        D_METHOD("add_node", "node"), 
        &BehaviorProcessTree::add_node
    );

    ClassDB::bind_method(
        D_METHOD("get_owned_nodes_copy"), 
        &BehaviorProcessTree::get_owned_nodes_copy
    );
    //---------------Owned Nodes---------------

    //---------------Root Node---------------
    ClassDB::bind_method(
        D_METHOD("set_root_node", "new_root"),
        &BehaviorProcessTree::set_root_node
    );

    ClassDB::bind_method(
        D_METHOD("get_root_node"),
        &BehaviorProcessTree::get_root_node
    );
    //---------------Root Node---------------
    
    //---------------End Storage---------------
    ClassDB::bind_method(
        D_METHOD("set_data_storage"),
        &BehaviorProcessTree::set_data_storage
    );

    ClassDB::bind_method(
        D_METHOD("get_data_storage"),
        &BehaviorProcessTree::get_data_storage
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::ARRAY, "data_storage", PROPERTY_HINT_ARRAY_TYPE),
        "set_data_storage",
        "get_data_storage");
    //---------------End Storage---------------

    //---------------SIGNALS---------------
    ADD_SIGNAL(MethodInfo("time_process_mode_changed"));

    //---------------SIGNALS---------------
}
#pragma endregion Bind Methods

#pragma region Construct/Destruct
BehaviorProcessTree::BehaviorProcessTree(){
    root_node = SafeObject<BehaviorNodeInstanceBase>();
    locked_run = SafeObject<BehaviorNodeInstanceBase>();

    //StringName re-use pattern
    static const StringName tpmc_signal_name("time_process_mode_changed");
    time_process_mode_changed = Signal(this, tpmc_signal_name);
}

BehaviorProcessTree::~BehaviorProcessTree(){
    
}

#pragma endregion Construct/Destruct

#pragma region Ownership
BehaviorNodeInstanceBase* BehaviorProcessTree::get_owned_node_at(int index){
    if(owned_node_references.size() > index){
        SafeObject<BehaviorNodeInstanceBase> &_node_instance = owned_node_references.at(index);
        return _node_instance.get_object();
    }
    return nullptr;
    
}

void BehaviorProcessTree::erase_node_at(int index){
    if(owned_node_references.size() > index){
        owned_node_references.erase(owned_node_references.begin() + index);
    }
}

//Cleared object references may cause issues here - reevaluate this asp
void BehaviorProcessTree::erase_node(BehaviorNodeInstanceBase* to_erase){
    std::vector<SafeObject<BehaviorNodeInstanceBase>>::iterator position = 
    std::find_if(
    owned_node_references.begin(), owned_node_references.end(), 
    [to_erase] (const SafeObject<BehaviorNodeInstanceBase> &obj){ return (obj.get_iid() == to_erase->get_instance_id()); }
    );
    
    position->clear();
}

void BehaviorProcessTree::add_node(BehaviorNodeInstanceBase* new_node){
    owned_node_references.emplace_back(new_node);
}

TypedArray<BehaviorNodeInstanceBase> BehaviorProcessTree::get_owned_nodes_copy(){
    TypedArray<BehaviorNodeInstanceBase> r = TypedArray<BehaviorNodeInstanceBase>();

    for (SafeObject<BehaviorNodeInstanceBase> node : owned_node_references){
        r.append(node.get_object());
    }

    return r;
}
#pragma endregion Ownership

#pragma region TreeRoot
void BehaviorProcessTree::set_root_node(BehaviorNodeInstanceBase* const new_root){
    root_node.overwrite(new_root);
}

BehaviorNodeInstanceBase* BehaviorProcessTree::get_root_node(){
    return root_node.get_object();
}
#pragma endregion

#pragma region Process
void BehaviorProcessTree::process_for(double delta){
    if(auto r = root_node.get_object(); r != nullptr){
        r->process_node(delta, data_storage);
    }
    else{UtilityFunctions::print("Root node is null");}
}

void BehaviorProcessTree::_process(double delta){
    if(time_process_mode == PROCESS) process_for(delta);
    
}

void BehaviorProcessTree::_physics_process(double delta){
    if(time_process_mode == PHYSICS_PROCESS) process_for(delta);
    
}

void BehaviorProcessTree::_manual_process(double delta){
    if(time_process_mode == MANUAL) {
        process_for(delta);
    }
}

void BehaviorProcessTree::set_time_process_mode(TimeProcessMode mode){
    time_process_mode = mode;
    time_process_mode_changed.emit(time_process_mode);
}

BehaviorProcessTree::TimeProcessMode BehaviorProcessTree::get_time_process_mode(){
    return time_process_mode;
}
#pragma endregion Process

#pragma region Data Storage
void BehaviorProcessTree::set_data_storage(Array new_storage){
    data_storage = new_storage;
}

Array BehaviorProcessTree::get_data_storage(){
    return data_storage;
}
#pragma endregion Data Storage