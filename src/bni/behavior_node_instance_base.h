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

    //Data
    virtual TypedArray<Ref<BehaviorNodeData>> get_data() = 0; //RVO
    virtual void setup(const TypedArray<Ref<BehaviorNodeData>> &new_data) = 0; //Grug: Param no copy into func, same param use

    //Processing 
    virtual void process_node(double delta, Array storage) = 0;
    Array local_context = {};
    void set_local_context(Array new_context);
    Array get_local_context();
    
    Signal connection_out_changed;
    SafeObject<BehaviorNodeInstanceBase> connection_out = nullptr;
    
    BehaviorNodeInstanceBase* get_connection_out();
    void set_connection_out(BehaviorNodeInstanceBase* new_connection_out);

    protected:
    static void _bind_methods();
    
    private:
            
};


} //END: namespace godot
