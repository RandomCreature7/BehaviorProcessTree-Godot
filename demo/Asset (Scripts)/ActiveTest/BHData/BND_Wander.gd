class_name BND_Wander
extends BehaviorNodeData

func _init() -> void:
	use_extended_init = true
	use_virtual_process_func = true
	state_name = &"DoWander"

func extended_init(context: Array, storage: Dictionary[StringName, Variant]) -> void:
	var o: SimpleCharacter = (storage[&"owner"] as SimpleCharacter)
	context.append(o)

func _virtual_process_function(context: Array, _storage: Dictionary[StringName, Variant]) -> void:
	var s: SimpleCharacter = (context[1] as SimpleCharacter)
	s.do_wander()
