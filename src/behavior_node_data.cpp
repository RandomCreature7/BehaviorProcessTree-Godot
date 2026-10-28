#include "behavior_node_data.h"
#include "bni/behavior_node_instance_base.h"

#include <godot_cpp/classes/global_constants.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void BehaviorNodeData::_bind_methods(){
    ClassDB::bind_method(
        D_METHOD("set_test_text", "text"),
        &BehaviorNodeData::set_test_text
    );

    ClassDB::bind_method(
        D_METHOD("get_test_text"),
        &BehaviorNodeData::get_test_text
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING, "test_text", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_DEFAULT),
        "set_test_text",
        "get_test_text"
    );

    //Process Function
    ClassDB::bind_method(
        D_METHOD("process_function", "context", "storage"),
        &BehaviorNodeData::process_function
    );
    
    //Virtual Method
    GDVIRTUAL_BIND(_virtual_process_function, "context", "storage");


    ClassDB::bind_method(
        D_METHOD("set_use_virtual_process_func", "value"),
        &BehaviorNodeData::set_use_virtual_process_func
    );

    ClassDB::bind_method(
        D_METHOD("get_use_virtual_process_func"),
        &BehaviorNodeData::get_use_virtual_process_func
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::BOOL, "use_virtual_process_func", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_DEFAULT),
        "set_use_virtual_process_func",
        "get_use_virtual_process_func"
    );
}

//NOTE: How to create callables from C++ :steamhappy:
//process_function_callable = callable_mp(this, &BehaviorNodeData::default_process_function);

#pragma region Construct/Destruct
BehaviorNodeData::BehaviorNodeData(){
    
}

BehaviorNodeData::~BehaviorNodeData(){

}
#pragma endregion Construct/Destruct

#pragma region get/set test text
void BehaviorNodeData::set_test_text(const String& text){
    test_text = text;
}

String BehaviorNodeData::get_test_text(){
    return test_text;
}
#pragma endregion get/set test text

#pragma region Static Process
void BehaviorNodeData::process_function(Array context, Array storage){
    if(use_virtual_process_func){
        GDVIRTUAL_CALL(_virtual_process_function, context, storage);
    }
    else
    {
        UtilityFunctions::print(test_text, " - ", context.size(), " - ", storage.size());
    }
}

void BehaviorNodeData::set_use_virtual_process_func(bool value){
    use_virtual_process_func = value;
}
bool BehaviorNodeData::get_use_virtual_process_func(){
    return use_virtual_process_func;
}

#pragma endregion Static Process