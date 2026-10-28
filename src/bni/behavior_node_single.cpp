#include "behavior_node_single.h"

using namespace godot;

void BehaviorNodeSingle::_bind_methods(){

}

#pragma region Construct/Destruct
BehaviorNodeSingle::BehaviorNodeSingle(){

}

BehaviorNodeSingle::~BehaviorNodeSingle(){

}
#pragma endregion Construct/Destruct

#pragma region Processing
void BehaviorNodeSingle::process_node(double delta, Array storage){
    if(data.is_valid()) data->process_function(local_context, storage);
    
    if(auto c = connection_out.get_object(); c != nullptr){
        c->process_node(delta, storage);
    }
} 

#pragma endregion Processing

#pragma region Get/Set Data

TypedArray<Ref<BehaviorNodeData>> BehaviorNodeSingle::get_data(){
    return {data};
}

void BehaviorNodeSingle::setup(const TypedArray<Ref<BehaviorNodeData>> &new_data){
    data = new_data[0];
}

#pragma endregion Get/Set Data