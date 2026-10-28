#pragma once
#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/core/gdvirtual.gen.inc>

namespace godot {

class BehaviorNodeData : public Resource 
{
    GDCLASS(BehaviorNodeData, Resource);
    public:
        BehaviorNodeData();
        ~BehaviorNodeData();

        virtual void process_function(Array context, Array storage);

        bool use_virtual_process_func = false;
        void set_use_virtual_process_func(bool value);
        bool get_use_virtual_process_func();

        GDVIRTUAL2(_virtual_process_function, Array, Array);
        

        void set_test_text(const String& text);
        String get_test_text();
    
    protected:
        static void _bind_methods();
        String test_text;
    
    private:

};


} //END: namespace godot
