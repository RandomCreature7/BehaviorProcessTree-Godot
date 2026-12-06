#pragma once
#include "godot_cpp/variant/typed_dictionary.hpp"
#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/core/gdvirtual.gen.inc>

namespace godot {

using StorageType = TypedDictionary<StringName, Variant>;
using ContextType = Array;

class BehaviorNodeData : public Resource 
{
    GDCLASS(BehaviorNodeData, Resource);
    public:
        BehaviorNodeData();
        ~BehaviorNodeData();

        //---------Extended INIT stuff----------
        bool use_extended_init = false;
        void set_use_extended_init(bool value);
        bool get_use_extended_init();
        void extended_init_wrapper(ContextType context, StorageType storage);
        GDVIRTUAL2(extended_init, ContextType, StorageType);
        //---------------------------------------
        
        //------------Process Function Stuff------------
        virtual bool process_function(ContextType context, StorageType storage);

        bool use_virtual_process_func = false;
        void set_use_virtual_process_func(bool value);
        bool get_use_virtual_process_func();
        GDVIRTUAL2(_virtual_process_function, ContextType, StorageType);
        //------------------------------------------

        //------------Condition Function Stuff------------
        virtual bool condition_function(ContextType context, StorageType storage);
                
        bool use_virtual_condition_func = false;
        void set_use_virtual_condition_func(bool value);
        bool get_use_virtual_condition_func();
        

        GDVIRTUAL2R(bool, _virtual_condition_function, ContextType, StorageType);
        //------------------------------------------

        //void set_state_name(const String& name);
        void set_state_name(const StringName& name);
        StringName get_state_name();
    
    protected:
        static void _bind_methods();
        StringName state_name;
    
    private:

};


} //END: namespace godot
