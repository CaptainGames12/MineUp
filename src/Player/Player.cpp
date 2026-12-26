#include "Player.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/engine.hpp>
#include "Enemy/Bat.hpp"
#include "SignalBus.hpp"

using namespace godot;
void Player::_bind_methods()
{
    BIND_PROPERTY(Variant::INT, Player, "speed", _set_speed, _get_speed);
    BIND_PROPERTY(Variant::INT, Player, "jump_power", _set_jump_power, _get_jump_power);
    BIND_PROPERTY_HINT(Variant::OBJECT, Player, "attack_animation", set_target_node, get_target_node, PROPERTY_HINT_NODE_TYPE, "AnimationPlayer");
    BIND_PROPERTY_HINT(Variant::OBJECT, Player, "attack_area", set_attack_area, get_attack_area, PROPERTY_HINT_NODE_TYPE, "Area2D");
    ClassDB::bind_method(D_METHOD("die"), &Player::die);
    ClassDB::bind_method(D_METHOD("_on_bat_entered"), &Player::_on_bat_entered);
}
Player::Player()
{
    speed = 200;
    jump_power = 400;
}
float last_x = -1.0f;
void Player::_physics_process(double delta){
    if(godot::Engine::get_singleton()->is_editor_hint()){
        return;
    }
    Input* input = Input::get_singleton();
    
    float x = (input->get_action_strength("right")-input->get_action_strength("left"))*speed;
    float y = get_velocity().y;
    if(input->is_action_just_pressed("attack")){
        
        if(last_x < 0){
            anim_player->play("left_attack");
            
           
        }
        else if(last_x > 0){
            anim_player->play("right_attack");
           
            
        }
        
       
    }
    
    
    if(is_on_floor() && input->is_action_just_pressed("jump")){
        y = -jump_power;
    }
    else
    {
        y += get_gravity().y*delta;
    }


    set_velocity(Vector2(x, y));
    
    if(get_velocity().x != 0){
        anim_sprite->set_flip_h(x < 0 ? false : true);
        anim_sprite->set_animation("walk");
        last_x = x;
    }
        
    move_and_slide();
}
void Player::die(){
    UtilityFunctions::print("Player died");
    queue_free();
}
void Player::_set_speed(int new_speed){
    speed = new_speed;
}
int Player::_get_speed(){
    return speed;
}
void Player::_set_jump_power(int new_jump_power){
    jump_power = new_jump_power;
}
int Player::_get_jump_power(){
    return jump_power;
}
void Player::_ready()
{
    SignalBus::get_instance()->connect("player_fail", Callable(this, "die"));
    if(attack_area!=nullptr)
        attack_area->connect("body_entered", Callable(this, "_on_bat_entered"));
    anim_sprite = get_node<AnimatedSprite2D>(NodePath("AnimatedSprite2D"));
}
void Player::_on_bat_entered(Node2D* body){
    Bat* bat = Object::cast_to<Bat>(body);
    if(bat){
        bat->take_damage(dmg);
        
        print_line("player hit");
    }
}
Player::~Player(){

}
