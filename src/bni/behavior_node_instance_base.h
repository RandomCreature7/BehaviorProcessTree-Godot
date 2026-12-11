#pragma once
#include "behavior_node_data.h"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/variant/signal.hpp"
#include "safe_object.h"
#include <cstddef>


namespace godot {

class BehaviorNodeInstanceBase : public Object {

    GDCLASS(BehaviorNodeInstanceBase, Object);
    public:
    
    BehaviorNodeInstanceBase();
    ~BehaviorNodeInstanceBase();

    //
    bool state;
    void set_state(bool value);
    bool get_state();

    //Data
    Ref<BehaviorNodeData> get_data(); //RVO
    void set_data(const Ref<BehaviorNodeData> &new_data); //Grug: Param no copy into func, same param use

    //Processing 
    Signal process_condition_complete;
    
    //Initialise Data
    virtual void initialise(StorageType storage);
    virtual void propogate_initialisation(StorageType storage);

    //Process
    virtual void process_node(StorageType storage) = 0;
    
    ContextType local_context = {};
    void set_local_context(ContextType new_context);
    ContextType get_local_context();
    
    Signal connection_out_changed;
    SafeObject<BehaviorNodeInstanceBase> connection_out = {};
    
    //Signal deep_connection_changed;
    void on_connection_changed(BehaviorNodeInstanceBase* source_node, int depth);

    BehaviorNodeInstanceBase* get_connection_out();
    void set_connection_out(BehaviorNodeInstanceBase* new_connection_out);

    protected:
    static void _bind_methods();

    Ref<BehaviorNodeData> data = {};
    
    private:
            
};


} //END: namespace godot
