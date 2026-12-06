class_name SimpleCharacter
extends CharacterBody3D

var speed: float = 7.5
var direction: Vector3

@export var detection_comp: DetectionComponent
@export var nav_agent: NavigationAgent3D

@export var wander_change_timer: Timer
var wander_cycles: int = 0

@export var reset_chase_delay: Timer

@export var satisfy_delay: Timer

var satisfied: bool = false 

var return_to_origin: bool = false

var target: Node3D = null

func _ready() -> void:
	wander_change_timer.one_shot = true
	reset_chase_delay.one_shot = true
	satisfy_delay.one_shot = true
	
	satisfy_delay.timeout.connect(wander_change_timer.stop)
	satisfy_delay.timeout.connect(func()->void: satisfied = false)
	reset_chase_delay.timeout.connect(func()->void: return_to_origin = true)
	
func _physics_process(_delta: float) -> void:
	if direction:
		velocity.x = direction.x * speed
		velocity.z = direction.z * speed
	else:
		velocity.x = move_toward(velocity.x, 0, speed)
		velocity.z = move_toward(velocity.z, 0, speed)
	move_and_slide()
	direction = Vector3.ZERO

func do_wander()->void:
	if(wander_change_timer.is_stopped()):
		wander_change_timer.start(1.0)
		nav_agent.target_position = global_position + Vector3(randf_range(-5,5), 0., randf_range(-5,5))
	get_move_path()

func do_chase()->void:
	target = detection_comp.get_target()
	if target:
		reset_chase_delay.stop()
		return_to_origin = false
		nav_agent.target_position = target.global_position
		get_move_path()
	elif return_to_origin:
		nav_agent.target_position = Vector3(0.,1.,0.)
		if nav_agent.is_navigation_finished():
			return_to_origin = false
			direction = Vector3.ZERO
		else:
			get_move_path()
	else:
		# Just lost target: start the 5s delay once without resetting it every frame
		if reset_chase_delay.is_stopped():
			reset_chase_delay.start(5.0)
		direction = Vector3.ZERO

func get_move_path()->void:
	direction = (nav_agent.get_next_path_position() - global_position).normalized()

func wait_chase()->void:
	if(reset_chase_delay.is_stopped()):
		reset_chase_delay.start(5)
		direction = Vector3.ZERO
	

func set_satisfied()->void:
	if(satisfied):
		return
	satisfied = true
	satisfy_delay.start(5.0)
