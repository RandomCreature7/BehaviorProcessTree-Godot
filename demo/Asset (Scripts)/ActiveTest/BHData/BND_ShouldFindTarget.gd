class_name BND_SFT
extends BehaviorNodeData

func _init() -> void:
	use_extended_init = true
	use_virtual_condition_func = true
	state_name = &"ShouldFindTarget"

func extended_init(context: Array, storage: Dictionary[StringName, Variant]) -> void:
	var o: SimpleCharacter = (storage[&"owner"] as SimpleCharacter)
	context.append(o)

func _virtual_condition_function(context: Array, _storage: Dictionary[StringName, Variant]) -> bool: 
	return !(context[1] as SimpleCharacter).satisfied
