#pragma once

#include "godot_cpp/classes/object.hpp"
#include "godot_cpp/variant/utility_functions.hpp"
#include <cstdint>
#include <type_traits>

namespace godot {

    template <typename O>
    class SafeObject{
        public:
        
        SafeObject(){
            
        }

        SafeObject(O* _object){
            //Deferred Static Assert Evaluation, needs to be done so that BehaviorNodeInstanceBase can use this for SafeObject of itself
            static_assert(std::is_base_of<Object, O>(), "typename O must inherit from godot::Object.");

            overwrite(_object);
        }
        ~SafeObject(){};

        bool operator==(const SafeObject &other){
            return (iid == other.iid);
        }

        bool operator!=(const SafeObject &other){
            return (iid != other.iid);
        }

        O* get_object() const{
            if(UtilityFunctions::is_instance_id_valid(iid)) return object;

            return nullptr;
        };

        O* unsafe_get_object() const{
            return object;
        }
        
        int64_t get_iid() const{
            return iid;
        };

        bool is_null(){
            return iid == 0 || !UtilityFunctions::is_instance_id_valid(iid);
        }

        void overwrite(O* const _object){
            if(_object == nullptr){
                clear();
            }
            else{
                object = _object;
                iid = object->get_instance_id();
            }
        };

        void clear(){
            object = nullptr;
            iid = 0;
        }

        protected:
            O* object = nullptr;
            int64_t iid = 0;

    };

    
}