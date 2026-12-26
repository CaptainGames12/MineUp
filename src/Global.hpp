#pragma once
#include <godot_cpp/classes/object.hpp>
#include <godot_cpp/core/class_db.hpp>
#include "SignalBus.hpp"
using namespace godot;
class Global : public Object {
    GDCLASS(Global, Object)


protected:
    static void _bind_methods() {
        ClassDB::bind_method(D_METHOD("set_score", "score"), &Global::set_score);
        ClassDB::bind_method(D_METHOD("get_killed_bats"), &Global::get_killed_bats);
    }

public:
    static Global* get_singleton() { return singleton; }
    inline static Global* singleton = nullptr;
    void set_score(int new_score){
        int old_score = score;
        score += new_score;

        if (new_score < 0 && score <= 0) {
            SignalBus::get_instance()->emit_signal("player_fail");
            score = 0;
            killed_bats = 0;
        }
        
        SignalBus::get_instance()->emit_signal("score_changed", score);
        UtilityFunctions::print("Current Score: ", score);
        
    }
    void add_killed_bats(){
        killed_bats+=1;
    }
    int get_killed_bats(){
        return killed_bats;
    }
    Global() {singleton = this;}
    ~Global() {singleton = nullptr;}
    
    
    
private:
    int score = 0;
    int killed_bats = 0;
};

