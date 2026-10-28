#include "behavior_node_multi.h"

using namespace godot;

void BehaviorNodeMulti::_bind_methods(){

}

#pragma region Construct/Destruct
BehaviorNodeMulti::BehaviorNodeMulti(){

}

BehaviorNodeMulti::~BehaviorNodeMulti(){

}
#pragma endregion Construct/Destruct

TypedArray<Ref<BehaviorNodeData>> BehaviorNodeMulti::get_data(){
    return data;
}

void BehaviorNodeMulti::setup(const TypedArray<Ref<BehaviorNodeData>> &new_data){
    data = new_data;
    
}