#include "behavior_node_sequential.h"

using namespace godot;

void BehaviorNodeSequential::_bind_methods(){

}

#pragma region Construct/Destruct
BehaviorNodeSequential::BehaviorNodeSequential(){

}

BehaviorNodeSequential::~BehaviorNodeSequential(){

}
#pragma endregion Construct/Destruct

void BehaviorNodeSequential::process_node(double delta, Array storage){
    int i = 0;
    for (Ref<BehaviorNodeData> d : data){
        if(d.is_valid()){
            d->process_function(local_context, storage);
        }
    }
}