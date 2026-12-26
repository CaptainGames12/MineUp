#pragma once
#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/core/class_db.hpp"

using namespace godot;
class SignalBus: public Node
{
    GDCLASS(SignalBus, Node)
    private:
        inline static SignalBus* instance = nullptr;

        static void _bind_methods(){
            ADD_SIGNAL(MethodInfo("player_fail"));
            ADD_SIGNAL(MethodInfo("score_changed", PropertyInfo(Variant::INT, "current_score")));
            ADD_SIGNAL(MethodInfo("player_finished"));
        };
    public:
        SignalBus(){
            instance = this;
        };
        ~SignalBus(){
            // Не забуваємо очищати вказівник при видаленні
            if (instance == this) {
                instance = nullptr;
            }
        };
        static SignalBus* get_instance(){
            return instance;
        }
        
};  