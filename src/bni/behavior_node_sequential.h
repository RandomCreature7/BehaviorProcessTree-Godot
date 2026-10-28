#pragma once
#include "behavior_node_multi.h"

namespace godot{
class BehaviorNodeSequential : public BehaviorNodeMulti{
    GDCLASS(BehaviorNodeSequential, BehaviorNodeMulti)

    public:
    BehaviorNodeSequential();
    ~BehaviorNodeSequential();

    void process_node(double delta, Array storage) override;

    protected:
    static void _bind_methods();

    private:

};

} //Namespace godot end