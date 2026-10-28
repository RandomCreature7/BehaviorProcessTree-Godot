#pragma once
#include "behavior_node_instance_base.h"

namespace godot{
class BehaviorNodeMulti : public BehaviorNodeInstanceBase{
    GDCLASS(BehaviorNodeMulti, BehaviorNodeInstanceBase)

    public:
    BehaviorNodeMulti();
    ~BehaviorNodeMulti();

    //Leave this uninmplemented
    //void process_node(double delta) override;
    
    TypedArray<Ref<BehaviorNodeData>> get_data() override;
    void setup(const TypedArray<Ref<BehaviorNodeData>> &new_data) override;

    protected:
    static void _bind_methods();

    TypedArray<Ref<BehaviorNodeData>> data = {};

    private:


};

} //Namespace godot end