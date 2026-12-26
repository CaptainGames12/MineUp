
#include "Bat.hpp"
#include "Player/Player.h"

using namespace godot;
void Bat::_ready(){
    rng.instantiate();
    if (attack_area != nullptr) {
        attack_area->connect("body_entered", Callable(this, "on_attack_area_entered"));
    } else {
        UtilityFunctions::printerr("Bat: attack_area не призначено в Інспекторі!");
    }
    start_pos = get_position();
    if(!anim_player){
        anim_player = get_node<AnimationPlayer>("AnimationPlayer");
    }
    if (detect_area != nullptr) {
        detect_area->connect("body_entered", Callable(this, "on_detect_area_entered"));
        detect_area->connect("body_exited", Callable(this, "on_detect_area_exited"));
    } else {
        UtilityFunctions::printerr("Bat: detect_area не призначено в Інспекторі!");
    }
   
}
void Bat::on_attack_area_entered(Node2D* body){
    
    if(player!=nullptr)
        attack(player);
}

void Bat::on_detect_area_entered(Node2D* body){
    Player* p = Object::cast_to<Player>(body);
    if(p != nullptr){
        player = p; // Записуємо, тільки якщо це дійсно гравець
    }
}

void Bat::on_detect_area_exited(Node2D* body){
    Player* p = Object::cast_to<Player>(body);
    // Видаляємо ціль, тільки якщо зону покинув САМЕ наш гравець
    if(p != nullptr && p == player){ 
        player = nullptr;
    }
}
void Bat::_bind_methods(){
    ClassDB::bind_method(D_METHOD("on_attack_area_entered", "body"), &Bat::on_attack_area_entered);
    ClassDB::bind_method(D_METHOD("on_detect_area_entered", "body"), &Bat::on_detect_area_entered);
    ClassDB::bind_method(D_METHOD("on_detect_area_exited", "body"), &Bat::on_detect_area_exited);

    ClassDB::bind_method(D_METHOD("set_speed", "speed"), &Bat::set_speed);
    ClassDB::bind_method(D_METHOD("get_speed"), &Bat::get_speed);

    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed"), "set_speed", "get_speed");
}  
void Bat::take_damage(int dmg){
    health-=dmg;
    anim_player->play("damaged");
    if(health <= 0 && !is_dead){
        is_dead = true;
        Global::get_singleton()->add_killed_bats();
        queue_free();

    }
}
void Bat::_physics_process(double delta){
    if(player != nullptr){
        
        Vector2 direction = (player->get_position()-this->get_position()).normalized();
        //this->set_position(previous_pose + step);
        set_velocity(direction*speed);
    }
    else if (get_position().distance_to(new_target_pos) < 0.2f || new_target_pos == Vector2(0,0)) {
            player = nullptr;
        new_target_pos = Vector2(
                rng->randf_range(start_pos.x - offset, start_pos.x + offset), 
                rng->randf_range(start_pos.y - offset, start_pos.y + offset)
            );
            Vector2 direction = (new_target_pos-this->get_position()).normalized();
            set_velocity(direction*speed*0.5);
        }
        
    
    move_and_slide();
}
