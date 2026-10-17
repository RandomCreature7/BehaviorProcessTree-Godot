class_name SimpleEnemy
extends CharacterBody3D


const SPEED = 5.0
var move_direction: Vector3

@export var detection_comp: DetectionComponent
@export var nav_agent: NavigationAgent3D
#@export var flock_agent: FlockAgent3D

func _ready() -> void:
	pass

func _physics_process(delta: float) -> void:

	var target: Node3D = detection_comp.get_target()
	if(!target):
		return
	
	nav_agent.target_position = target.global_position
	var p: Vector3 = nav_agent.get_next_path_position()

	var direction: Vector3 = (p - global_position).normalized()
		
	if direction:
		velocity.x = direction.x * SPEED
		velocity.z = direction.z * SPEED
	else:
		velocity.x = move_toward(velocity.x, 0, SPEED)
		velocity.z = move_toward(velocity.z, 0, SPEED)

	move_and_slide()
