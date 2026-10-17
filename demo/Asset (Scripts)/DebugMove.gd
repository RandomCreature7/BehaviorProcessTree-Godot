extends Area3D

@export var speed: float = 10
@export var move_points: Array[Node3D]
var active_point: Node3D
var index: int = 0

func _ready() -> void:
	active_point = move_points[index]

func _physics_process(delta: float) -> void:
	if(global_position.is_equal_approx(active_point.global_position)):
		next_point()
	
	global_position = global_position.move_toward(active_point.global_position, delta*speed)

func next_point()->void:
	active_point = move_points[index]
	index += 1

	if(index >= move_points.size()):
		index = 0
	
		
