class_name DetectionComponent
extends Area3D

var bodies: Array[Node3D]

func _ready() -> void:
	area_entered.connect(_on_target_enter_range)
	area_exited.connect(_on_target_exit_range)

func _on_target_enter_range(body: Node3D)->void:
	bodies.append(body)
	#print("Area Entered: ", body)

func _on_target_exit_range(body: Node3D)->void:
	bodies.erase(body)
	#print("Area Exited: ", body)

func get_target()->Node3D:
	if(!bodies.is_empty()):
		return bodies[0]
	return null
