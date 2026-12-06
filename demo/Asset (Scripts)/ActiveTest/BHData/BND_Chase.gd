class_name BND_Chase
extends BehaviorNodeData

func _init() -> void:
	use_extended_init = true
	use_virtual_process_func = true
	state_name = &"TryChase"

func extended_init(context: Array, storage: Dictionary[StringName, Variant]) -> void:
	var o: SimpleCharacter = (storage[&"owner"] as SimpleCharacter)
	context.append(o)

func _virtual_process_function(context: Array, _storage: Dictionary[StringName, Variant]) -> void:
	var s: SimpleCharacter = (context[1] as SimpleCharacter)
	s.target = s.detection_comp.get_target()
	if(s.target):
		var dist: float = s.target.global_position.distance_to(s.global_position)
		if(dist < 2.0):
			s.set_satisfied()
		elif(dist > 8):
			s.wait_chase()
		else:
			s.do_chase()
		
		
