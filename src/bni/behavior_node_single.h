#pragma once
#include "behavior_node_instance_base.h"

namespace godot{
class BehaviorNodeSingle : public BehaviorNodeInstanceBase{
    GDCLASS(BehaviorNodeSingle, BehaviorNodeInstanceBase)

    public:
    BehaviorNodeSingle();
    ~BehaviorNodeSingle();

    void process_node(double delta, Array storage) override;
    
    TypedArray<Ref<BehaviorNodeData>> get_data() override;
    void setup(const TypedArray<Ref<BehaviorNodeData>> &new_data) override;

    protected:
    static void _bind_methods();

    Ref<BehaviorNodeData> data = nullptr;

    private:


};

} //Namespace godot end