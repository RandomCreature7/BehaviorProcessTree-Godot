class_name ChasingCharBHT
extends BehaviorProcessTree

func _ready() -> void:
	data_storage.get_or_add(&"owner", get_parent() as SimpleCharacter)
	
	var root := BehaviorNodeSplit.new()
	root.data = BND_SFT.new()
	#Stare
	var wander := BehaviorNodeSingle.new()
	wander.data = BND_Wander.new()
	#Alive
	var chase := BehaviorNodeSingle.new()
	chase.data = BND_Chase.new()
	
	add_root_node(root)
	root.alt_connection_out = wander
	root.connection_out = chase
	
	initialise_members()
	
	step_process_mode = BehaviorProcessTree.PHYSICS_PROCESS
