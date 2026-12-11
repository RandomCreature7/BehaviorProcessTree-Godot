#pragma once
#include "behavior_node_instance_base.h"

namespace godot{
class BehaviorNodeSingle : public BehaviorNodeInstanceBase{
    GDCLASS(BehaviorNodeSingle, BehaviorNodeInstanceBase)

    public:
    BehaviorNodeSingle();
    ~BehaviorNodeSingle();

    void process_node(StorageType storage) override;
    
    protected:
    static void _bind_methods();

    private:


};

} //Namespace godot end