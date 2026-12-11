#include "behavior_node_single.h"

#include "behavior_process_tree.h"

using namespace godot;

void BehaviorNodeSingle::_bind_methods(){

}

#pragma region Construct/Destruct
//REMEMBER TO INITIALISE BASE TOO
BehaviorNodeSingle::BehaviorNodeSingle() : BehaviorNodeInstanceBase(){

}

BehaviorNodeSingle::~BehaviorNodeSingle(){

}
#pragma endregion Construct/Destruct

#pragma region Processing
void BehaviorNodeSingle::process_node(StorageType storage){
    bool result = false;
    
    if(!data.is_valid()) {
        UtilityFunctions::print("Data reference for node instance: ", this ," is null.");
        return;
    }

    result = data->process_function(local_context, storage);

    process_condition_complete.emit(result, data->get_state_name());

    //Get and Cast Reference to tree in storage. Update State list by data state stringname.
    //Object::cast_to<BehaviorProcessTree>(storage[BehaviorProcessTree::get_tree_key()])->get_state_list().get_or_add(data->get_state_name(),result);

    //Next
    if(auto c = connection_out.get_object(); c != nullptr){
        c->process_node(storage);
    }
} 
#pragma endregion Processing
