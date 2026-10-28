extends BehaviorProcessTree

func _ready() -> void:
	if(Engine.is_editor_hint()): return
	
	var test1 := BehaviorNodeSingle.new()
	var test2 := BehaviorNodeSequential.new()
	
	add_node(test1)
	add_node(test2)
	
	data_storage.append("Test Value")
	
	test1.setup([BehaviorNodeData.new()])
	test1.data[0].set_test_text("Test1_SINGLE!!!")
	test2.setup([BehaviorNodeDataExtended.new(), BehaviorNodeData.new(), BehaviorNodeData.new()])
	test2.data[0].set_test_text("Test2_0DATA ")
	test2.data[1].set_test_text("Test2_1DATA")
	test2.data[2].set_test_text("Test2_2DATA")
	
	print("DATA SET VALIDATION PRINT")
	for data:BehaviorNodeData in test2.get_data():
		print(data.test_text)
	
	print("\n\nTest - 1\n")
	test1.set_connection_out(test2)
	set_root_node(test1)
	
	set_time_process_mode(PHYSICS_PROCESS)
	
	await get_tree().physics_frame #First physics frame must run once for process to work
	await get_tree().physics_frame #On Second Physics frame set to manual to turn off
	set_time_process_mode(MANUAL)
	
	print("\n\nTest - 2\nManual iteration over owned nodes and their data")
	for node:BehaviorNodeInstanceBase in get_owned_nodes_copy():
		print(node.data)
