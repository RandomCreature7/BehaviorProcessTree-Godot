#pragma once
#include "behavior_node_instance_base.h"

namespace godot{
class BehaviorNodeSplit : public BehaviorNodeInstanceBase{
    GDCLASS(BehaviorNodeSplit, BehaviorNodeInstanceBase)

    public:
    BehaviorNodeSplit();
    ~BehaviorNodeSplit();

    void process_node(StorageType storage) override;
    void propogate_initialisation(StorageType storage) override;

    protected:
    static void _bind_methods();

    SafeObject<BehaviorNodeInstanceBase> alt_connection_out = {};

    BehaviorNodeInstanceBase* get_alt_connection_out();
    void set_alt_connection_out(BehaviorNodeInstanceBase* node);

    private:
    

};

} //Namespace godot end