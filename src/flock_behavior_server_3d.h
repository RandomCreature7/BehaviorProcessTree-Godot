#pragma once

#include <godot_cpp/classes/object.hpp>

namespace godot
{
    class FlockBehaviorServer3D : Object
    {
        GDCLASS(FlockBehaviorServer3D, Object)
        
        private:

        protected:
            static void _bind_methods();

        public:
            FlockBehaviorServer3D();
            ~FlockBehaviorServer3D();
    };

} //END: namespace godot