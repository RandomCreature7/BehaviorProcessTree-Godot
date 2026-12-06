class_name BehaviorProcessTreeTest
extends BehaviorProcessTree

func _ready() -> void:
	if(Engine.is_editor_hint()): return
	
	var test1 := BehaviorNodeSingle.new()
	var test2 := BehaviorNodeSingle.new()
	var test3 := BehaviorNodeSplit.new()
	
	print("Pre Test Setup\n")
	add_root_node(test1)
	print("Added root: ", get_root_node_by_index(0) == test1)
	
	data_storage.get_or_add("Test", "Value")
	
	test1.data = BehaviorNodeData.new()
	test1.data.state_name = "SingleNode DefaultData"
	
	test2.data = test1.data
	
	test3.data = BehaviorNodeDataExtended.new()
	
	test3.data.state_name = "SplitNode & ExtendedData"
	
	print("DATA SET VALIDATION PRINT")
	print("T1: state name: ", test1.data.state_name)
	print("T2: state name: ", test2.data.state_name)
	print("\nPre Test Setup ----------- END\n")
	
	print("\nTest - 1: Initialisation\n")
	
	print("Adding Test2 Node to root")
	test1.set_connection_out(test2)
	print("Initialised: ", initialised)
	initialise_members()
	print("Ran Initialise Members")
	print("Initialised: ", initialised, "\n")
	
	print("Adding Test3 Node to Test2 Node")
	test2.set_connection_out(test3)
	print("Initialised: ", initialised)
	initialise_members()
	print("Ran Initialise Members")
	print("Initialised: ", initialised, "\n")
	print("Test - 1: Initialisation ----------- END\n")
	
	print("\nTest - 2: Process\n")
	
	set_step_process_mode(PHYSICS_PROCESS)
	
	await get_tree().physics_frame #First physics frame must run once for process to work
	await get_tree().physics_frame #On Second Physics frame set to manual to turn off
	set_step_process_mode(MANUAL)
	print("Test - 2: Process ----------- END\n")
	return
