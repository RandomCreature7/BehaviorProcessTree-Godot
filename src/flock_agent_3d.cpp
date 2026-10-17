#include "flock_agent_3d.h"
#include "godot_cpp/classes/navigation_agent3d.hpp"
#include "godot_cpp/variant/string.hpp"
#include "godot_cpp/variant/utility_functions.hpp"
#include <cstddef>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

#pragma region Construct/Destruct
FlockAgent3D::FlockAgent3D(){

}

FlockAgent3D::~FlockAgent3D(){

}

#pragma endregion

#pragma region Engine Callbacks
void FlockAgent3D::_process(double delta){
    if(behavior_simulation_mode == PROCESS) simulate_behavior(delta);

}

void FlockAgent3D::_physics_process(double delta){
    if(behavior_simulation_mode == PHYSICS) simulate_behavior(delta);

}

#pragma endregion Engine Callbacks

#pragma region Behavior
void FlockAgent3D::simulate_behavior(double delta){
    UtilityFunctions::print("Simulating Behaviour for: ", delta, " seconds.");

}

FlockAgent3D::BehaviorSimulationMode FlockAgent3D::get_behavior_simulation_mode() const{
    return behavior_simulation_mode;
}

void FlockAgent3D::set_behavior_simulation_mode(BehaviorSimulationMode mode){
    behavior_simulation_mode = mode;
    behavior_simulation_mode_changed(mode).emit();
}
#pragma endregion Behavior

#pragma region NavAgent
void FlockAgent3D::attach_nav_agent_3d(NavigationAgent3D* new_nav_agent){
    nav_agent = new_nav_agent;
    nav_agent_iid = nav_agent->get_instance_id();
}

NavigationAgent3D* FlockAgent3D::detatch_nav_agent_3d(){
    if(!UtilityFunctions::is_instance_id_valid(nav_agent_iid)){
        return nullptr;
    }
    
    NavigationAgent3D* n = nav_agent;
    
    nav_agent = nullptr;
    return n;
}

void FlockAgent3D::set_navigation_target_position(const Vector3 &target_pos){
    if(nav_agent == nullptr){
        return;
    }

    nav_agent->set_target_position(target_pos);
    UtilityFunctions::print("Target Position: ", target_pos);
}
#pragma endregion NavAgent

#pragma region Bind Methods
void FlockAgent3D::_bind_methods(){
    ClassDB::bind_method(D_METHOD("simulate_behavior", "delta"), &FlockAgent3D::simulate_behavior);

}
#pragma endregion Bind Methods