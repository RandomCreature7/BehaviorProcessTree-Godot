#pragma once

#include "bni/behavior_node_instance_base.h"
#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/variant/callable.hpp"
#include "godot_cpp/variant/signal.hpp"
#include "safe_object.h"
#include <vector>

namespace godot {

class BehaviorProcessTree : public Node 
{    
    GDCLASS(BehaviorProcessTree, Node);
            
    public:
    static StringName get_tree_key();

    enum StepProcessMode {MANUAL = 0, PROCESS = 1, PHYSICS_PROCESS = 2};

    BehaviorProcessTree();
    ~BehaviorProcessTree();

    //Process
    void _process(double delta) override;
    void _physics_process(double delta) override;
    void _manual_process();

    //Root Nodes
    BehaviorNodeInstanceBase* get_root_node_by_index(int index);
    void overwrite_root_node(int index, BehaviorNodeInstanceBase* new_root_node);
    void add_root_node(BehaviorNodeInstanceBase* new_root_node);
    void remove_root_node(BehaviorNodeInstanceBase* target_root_node);
    void remove_root_node_at(int index);

    

    //Signal
    Signal step_process_mode_changed;

    //State
    StepProcessMode get_step_process_mode();
    void set_step_process_mode(StepProcessMode mode);

    //data Storage
    void set_data_storage(StorageType new_storage);
    StorageType get_data_storage();
    
    //Init & Valid
    void initialise_members();
    bool initialised = false;
    void set_initialised(bool value);
    bool get_initialised();
    
    protected:
    static void _bind_methods();

    void on_connection_change_detected(BehaviorNodeInstanceBase* source_node, int depth);

    void process_for();

    std::vector<SafeObject<BehaviorNodeInstanceBase>> root_nodes = {};
    StorageType data_storage = {};
    StepProcessMode time_process_mode = MANUAL;

    private:
            
};
} //END: namespace godot

VARIANT_ENUM_CAST(BehaviorProcessTree::StepProcessMode);