class_name BehaviorNodeDataExtended
extends BehaviorNodeData

func _init() -> void:
	use_extended_init = true
	use_virtual_condition_func = true
	use_virtual_process_func = true

func extended_init(context: Array, storage: Dictionary[StringName, Variant]) -> void:
	context.append("THIS CONDITION SUCKS!")
	context.append("THIS PROCESS SUCKS!")

func _virtual_condition_function(context: Array, storage: Dictionary[StringName, Variant]) -> bool:
	print(context[1])
	print("I AM A VIRTUAL CONDITION!\n")
	return true

func _virtual_process_function(context: Array, storage: Dictionary[StringName, Variant]) -> void:
	print(context[2])
	print("I AM A VIRTUAL FUNCTION!, also my state name is: ", state_name)
	print("Tree from storage by key: ", storage[BehaviorProcessTree.get_tree_key()])
	print("Test Value: ", storage["Test"], "\n")
