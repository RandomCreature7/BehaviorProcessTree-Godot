#include "behavior_node_split.h"

#include "behavior_node_instance_base.h"

using namespace godot;

void BehaviorNodeSplit::_bind_methods(){
    //---------------Connection Out---------------
    ClassDB::bind_method(
        D_METHOD("set_alt_connection_out", "new_alt_connection_out"), 
        &BehaviorNodeSplit::set_alt_connection_out
    );

    ClassDB::bind_method(
        D_METHOD("get_alt_connection_out"), 
        &BehaviorNodeSplit::get_alt_connection_out
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "alt_connection_out", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_DEFAULT),
        "set_alt_connection_out",
        "get_alt_connection_out"
    );
    
    //---------------Connection Out---------------
}

#pragma region Construct/Destruct
BehaviorNodeSplit::BehaviorNodeSplit() : BehaviorNodeInstanceBase(){

}

BehaviorNodeSplit::~BehaviorNodeSplit(){

}
#pragma endregion Construct/Destruct

#pragma region Override Init Propogate 
void BehaviorNodeSplit::propogate_initialisation(StorageType storage){
    if(!connection_out.is_null()){
        connection_out.get_object()->initialise(storage);
    }
    if(!alt_connection_out.is_null()){
        alt_connection_out.get_object()->initialise(storage);
    }
}

#pragma endregion

#pragma region Process
void BehaviorNodeSplit::process_node(StorageType storage){
    bool result = false;
    BehaviorNodeInstanceBase* c = nullptr;

    if(!data.is_valid()){
        UtilityFunctions::print("Data reference for node instance: ", this ," is null.");
        return;
    }

    result = data->process_function(local_context, storage);
    
    if(result) c = connection_out.get_object();
    else c = alt_connection_out.get_object();
    //Get and Cast Reference to tree in storage. Update State list by data state stringname.
    //Object::cast_to<BehaviorProcessTree>(storage[BehaviorProcessTree::get_tree_key()]) ->get_state_list().get_or_add(data->get_state_name(),result);
    
    process_condition_complete.emit(result, data->get_state_name());
    
    if(c != nullptr) c->process_node(storage);
    
}
#pragma endregion Process

#pragma region Alt Connection Out
BehaviorNodeInstanceBase* BehaviorNodeSplit::get_alt_connection_out(){
    return alt_connection_out.get_object();
}
void BehaviorNodeSplit::set_alt_connection_out(BehaviorNodeInstanceBase* node){
    auto on_changed_call = callable_mp(static_cast<BehaviorNodeInstanceBase*>(this), &BehaviorNodeInstanceBase::on_connection_changed);

    //Cleanup signals
    if(!alt_connection_out.is_null()){
        auto c = alt_connection_out.get_object();
        c->connection_out_changed.disconnect(on_changed_call);
    }

    //Local connection out set to target node
    alt_connection_out.overwrite(node);
    
    //Attach signals
    node->connection_out_changed.connect(on_changed_call);

    //Emit Changes
    connection_out_changed.emit(static_cast<BehaviorNodeInstanceBase*>(this), 0);
}
#pragma endregion Alt Connection Out