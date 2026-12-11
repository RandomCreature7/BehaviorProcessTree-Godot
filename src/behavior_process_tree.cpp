#include "behavior_process_tree.h"
#include "bni/behavior_node_instance_base.h"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/callable.hpp"
#include "godot_cpp/variant/signal.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "safe_object.h"
#include <algorithm>
#include <cstddef>

using namespace godot;

#pragma region Bind Methods
void BehaviorProcessTree::_bind_methods(){

    ClassDB::bind_static_method("BehaviorProcessTree",
        D_METHOD("get_tree_key"),
        &BehaviorProcessTree::get_tree_key
    );

    //---------------StepProcessMode---------------
    ClassDB::bind_method(
        D_METHOD("set_step_process_mode", "mode"), 
        &BehaviorProcessTree::set_step_process_mode
    );

    ClassDB::bind_method(
        D_METHOD("get_step_process_mode"), 
        &BehaviorProcessTree::get_step_process_mode
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "step_process_mode", PROPERTY_HINT_ENUM, "MANUAL:0,PROCESS:1,PHYSICS_PROCESS:2"),
        "set_step_process_mode",
        "get_step_process_mode");

    BIND_ENUM_CONSTANT(MANUAL);
    BIND_ENUM_CONSTANT(PROCESS);
    BIND_ENUM_CONSTANT(PHYSICS_PROCESS);
    //-----------------------------------------  

    //---------------Root Node---------------
    ClassDB::bind_method(
        D_METHOD("get_root_node_by_index", "index"),
        &BehaviorProcessTree::get_root_node_by_index
    );

    ClassDB::bind_method(
        D_METHOD("overwrite_root_node", "index", "new_root_node"),
        &BehaviorProcessTree::overwrite_root_node
    );

    ClassDB::bind_method(
        D_METHOD("add_root_node", "new_root_node"),
        &BehaviorProcessTree::add_root_node
    );

    ClassDB::bind_method(
        D_METHOD("removed_root_node", "target_root_node"),
        &BehaviorProcessTree::remove_root_node
    );

    ClassDB::bind_method(
        D_METHOD("removed_root_node_at", "index"),
        &BehaviorProcessTree::remove_root_node_at
    );
    //-------------------------------------
    
    //-------------Initialise--------------
    ClassDB::bind_method(
        D_METHOD("initialise_members"),
        &BehaviorProcessTree::initialise_members
    );

    ClassDB::bind_method(
        D_METHOD("set_initialised", "value"),
        &BehaviorProcessTree::set_initialised
    );

    ClassDB::bind_method(
        D_METHOD("get_initialised"),
        &BehaviorProcessTree::get_initialised
    );

    ADD_PROPERTY(        
        PropertyInfo(Variant::BOOL, "initialised", PROPERTY_HINT_NONE),
        "set_initialised",
        "get_initialised"
    );
    //-------------------------------------


    //---------------Storage---------------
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
    //--------------------------------------

    //---------------SIGNALS---------------
    ADD_SIGNAL(MethodInfo("step_process_mode_changed"));

    //---------------SIGNALS---------------

    //---------------State List---------------
    /*
    ClassDB::bind_method(
        D_METHOD("set_state_list"),
        &BehaviorProcessTree::set_state_list
    );
    
    ClassDB::bind_method(
        D_METHOD("get_state_list"),
        &BehaviorProcessTree::get_state_list
    );
    
    ClassDB::bind_method(
        D_METHOD("build_state_list_members"),
        &BehaviorProcessTree::build_state_list_members
    );
    
    ADD_PROPERTY(
        PropertyInfo(Variant::DICTIONARY, "state_list", PROPERTY_HINT_DICTIONARY_TYPE),
        "set_state_list",
        "get_state_list");
    */
    //---------------State List---------------
}
#pragma endregion Bind Methods

#pragma region Construct/Destruct
BehaviorProcessTree::BehaviorProcessTree(){
    //StringName re-use pattern
    static const StringName spmc_signal_name("step_process_mode_changed");
    step_process_mode_changed = Signal(this, spmc_signal_name);


    data_storage.get_or_add(get_tree_key(), this);
    notify_property_list_changed();
}

BehaviorProcessTree::~BehaviorProcessTree(){
    
}

#pragma endregion Construct/Destruct

#pragma region Key Getter
StringName BehaviorProcessTree::get_tree_key(){
    static const StringName key("PROCESS_TREE_KEY");
    return key;
}
#pragma endregion

#pragma region Tree Roots
BehaviorNodeInstanceBase* BehaviorProcessTree::get_root_node_by_index(int index){
    if(root_nodes.size() > index){
        return root_nodes.at(index).get_object();
    }
    return nullptr;
}

void BehaviorProcessTree::overwrite_root_node(int index, BehaviorNodeInstanceBase* new_root_node){
    if(index < root_nodes.size()){
        auto &node = root_nodes.at(index);

        auto con_change_call = callable_mp(this, &BehaviorProcessTree::on_connection_change_detected);
        
        //Cleanup
        if(!node.is_null()){
            auto rn = node.get_object();

            rn->connection_out_changed.disconnect(con_change_call);
            
        }

        root_nodes.at(index).overwrite(new_root_node);
        
        //Attach Signals 
        new_root_node->connection_out_changed.connect(con_change_call);
        
        initialised = false;
    }
}

void BehaviorProcessTree::add_root_node(BehaviorNodeInstanceBase* new_root_node){
    std::vector<SafeObject<BehaviorNodeInstanceBase>>::iterator position = 
    std::find_if(
    root_nodes.begin(),
    root_nodes.end(),
    [new_root_node] (const SafeObject<BehaviorNodeInstanceBase> &obj){ return (obj.get_iid() == new_root_node->get_instance_id()); }
    );
    if(position == root_nodes.end()){
        root_nodes.emplace_back(new_root_node);
        new_root_node->connection_out_changed.connect(callable_mp(this, &BehaviorProcessTree::on_connection_change_detected));

        initialised = false;
    }
    else{
        UtilityFunctions::print("Node: ", new_root_node, " already exists as root in tree");
    }
}

void BehaviorProcessTree::remove_root_node(BehaviorNodeInstanceBase* target_root_node){
    std::vector<SafeObject<BehaviorNodeInstanceBase>>::iterator position = 
    std::find_if(
    root_nodes.begin(),
    root_nodes.end(),
    [target_root_node] (const SafeObject<BehaviorNodeInstanceBase> &obj){ return (obj.get_iid() == target_root_node->get_instance_id()); }
    );

    if(position != root_nodes.end()){
        root_nodes.erase(position);
        target_root_node->connection_out_changed.disconnect(callable_mp(this, &BehaviorProcessTree::on_connection_change_detected));

        initialised = false;
    }
    else{
        UtilityFunctions::print("Root Node: ", target_root_node, " has not been found");
    }
}

void BehaviorProcessTree::remove_root_node_at(int index){
    if(index < root_nodes.size()){
        auto node = root_nodes.at(index).get_object();
        root_nodes.erase(root_nodes.begin() + index);

        node->connection_out_changed.disconnect(callable_mp(this, &BehaviorProcessTree::on_connection_change_detected));

        initialised = false;
    }
}
#pragma endregion Tree Roots

#pragma region On Connection Changed
void BehaviorProcessTree::on_connection_change_detected(BehaviorNodeInstanceBase* source_node, int depth){
    initialised = false;
    UtilityFunctions::print("Connection out value change detected at source: ", source_node, " with depth: ", depth, ". Tree needs to be reinitialised.");
}
#pragma endregion

#pragma region Initialise
void BehaviorProcessTree::initialise_members(){
    bool final = true;
    int index = 0;
    for (auto &root : root_nodes){
        if(auto raw_root = root.get_object(); raw_root != nullptr){
            raw_root->initialise(data_storage);
        }
        else { 
            UtilityFunctions::print("Root node at index: ", index," is null");
            final = false;
        }
        index++;
    }

    initialised = final;
}
void BehaviorProcessTree::set_initialised(bool value){
    initialised = value;
}
bool BehaviorProcessTree::get_initialised(){
    return initialised;
}
#pragma endregion Initialise

#pragma region Process
void BehaviorProcessTree::process_for(){
    if(!initialised) return;

    int index = 0;
    for (auto &root : root_nodes){
        if(auto raw_root = root.get_object(); raw_root != nullptr){
            raw_root->process_node(data_storage);
        }
        else { UtilityFunctions::print("Root node at index: ", index," is null"); }
        index++;
    }
}

void BehaviorProcessTree::_process(double delta){
    if(time_process_mode == PROCESS) process_for();
}

void BehaviorProcessTree::_physics_process(double delta){
    if(time_process_mode == PHYSICS_PROCESS) process_for();
}

void BehaviorProcessTree::_manual_process(){
    if(time_process_mode == MANUAL) process_for();
}

void BehaviorProcessTree::set_step_process_mode(StepProcessMode mode){
    time_process_mode = mode;
    step_process_mode_changed.emit(time_process_mode);
}

BehaviorProcessTree::StepProcessMode BehaviorProcessTree::get_step_process_mode(){
    return time_process_mode;
}
#pragma endregion Process

#pragma region Data Storage
void BehaviorProcessTree::set_data_storage(StorageType new_storage){
    data_storage = new_storage;
}

StorageType BehaviorProcessTree::get_data_storage(){
    return data_storage;
}
#pragma endregion Data Storage
