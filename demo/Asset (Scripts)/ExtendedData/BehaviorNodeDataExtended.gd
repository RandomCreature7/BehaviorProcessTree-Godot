class_name BehaviorNodeDataExtended
extends BehaviorNodeData

func _init() -> void:
	use_virtual_process_func = true

func _virtual_process_function(context: Array, storage: Array) -> void:
	print("I AM A VIRTUAL FUNCTION FUCKERS!, also: ", test_text)
