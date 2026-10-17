#pragma once

#include "godot_cpp/classes/navigation_agent3d.hpp"
#include "godot_cpp/variant/signal.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include <godot_cpp/classes/Node3D.hpp>

namespace godot
{
    class FlockAgent3D : Node3D
    {
        GDCLASS(FlockAgent3D, Node3D)
        
        enum BehaviorSimulationMode {MANUAL=0, PHYSICS=1, PROCESS=2};
        
        private:

        protected:
            static void _bind_methods();
           
        public:
            FlockAgent3D();
            ~FlockAgent3D();
            
            
            void _ready() override;
            
            void _process(double delta) override;
            void _physics_process(double delta) override;
            
            
            //Behaviour
            void simulate_behavior(double delta);
            
            BehaviorSimulationMode behavior_simulation_mode = PHYSICS;
            Signal behavior_simulation_mode_changed(BehaviorSimulationMode new_mode);
            BehaviorSimulationMode get_behavior_simulation_mode() const;
            void set_behavior_simulation_mode(BehaviorSimulationMode mode);
            //End Behaviour

            //Nav Agent
            int64_t nav_agent_iid = -1;
            NavigationAgent3D* nav_agent = nullptr;
            void attach_nav_agent_3d(NavigationAgent3D* new_nav_agent);
            NavigationAgent3D* detatch_nav_agent_3d();
            void set_navigation_target_position(const Vector3 &target_pos);
    };

} //END: namespace godot