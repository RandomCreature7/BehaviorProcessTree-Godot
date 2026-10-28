#pragma once

#include "bni/behavior_node_instance_base.h"
#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/variant/callable.hpp"
#include "godot_cpp/variant/signal.hpp"
#include "godot_cpp/variant/typed_array.hpp"
#include "safe_object.h"
#include <vector>

namespace godot {

class BehaviorProcessTree : public Node 
{    
    GDCLASS(BehaviorProcessTree, Node);
            
    public:
    enum TimeProcessMode {MANUAL = 0, PROCESS = 1, PHYSICS_PROCESS = 2};

    BehaviorProcessTree();
    ~BehaviorProcessTree();

    void _process(double delta) override;
    void _physics_process(double delta) override;
    void _manual_process(double delta);

    //Ownership
    BehaviorNodeInstanceBase* get_owned_node_at(int index);
    void erase_node_at(int index);
    void erase_node(BehaviorNodeInstanceBase* to_erase);
    void add_node(BehaviorNodeInstanceBase* new_node);

    TypedArray<BehaviorNodeInstanceBase> get_owned_nodes_copy();

    //Change to subclass RootNode mayhaps
    BehaviorNodeInstanceBase* get_root_node();
    void set_root_node(BehaviorNodeInstanceBase* const new_root);

    //Signal
    Signal time_process_mode_changed;

    //State
    TimeProcessMode get_time_process_mode();
    void set_time_process_mode(TimeProcessMode mode);

    //data Storage
    void set_data_storage(Array new_storage);
    Array get_data_storage();
    
    protected:
    static void _bind_methods();

    void process_for(double delta);

    std::vector<SafeObject<BehaviorNodeInstanceBase>> owned_node_references = {};
    SafeObject<BehaviorNodeInstanceBase> root_node = NULL;  
    Array data_storage = {};
    SafeObject<BehaviorNodeInstanceBase> locked_run = NULL;
    TimeProcessMode time_process_mode = MANUAL;
    
    private:
            
};
} //END: namespace godot

VARIANT_ENUM_CAST(BehaviorProcessTree::TimeProcessMode);