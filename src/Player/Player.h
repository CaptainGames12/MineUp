#pragma once
#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#define BIND_PROPERTY(type, class_name, prop_name, setter, getter) \
    ClassDB::bind_method(D_METHOD(#setter), &class_name::setter);   \
    ClassDB::bind_method(D_METHOD(#getter), &class_name::getter);   \
    ADD_PROPERTY(PropertyInfo(type, #prop_name), #setter, #getter);
#define BIND_PROPERTY_HINT(type, class_name, prop_name, setter, getter, hint, hint_string) \
    ClassDB::bind_method(D_METHOD(#setter), &class_name::setter);                          \
    ClassDB::bind_method(D_METHOD(#getter), &class_name::getter);                          \
    ADD_PROPERTY(PropertyInfo(type, #prop_name, hint, hint_string), #setter, #getter);

using godot::CharacterBody2D;
using godot::AnimationPlayer;
using godot::AnimatedSprite2D;
using godot::Area2D;
using godot::Node2D;

class Player: public CharacterBody2D
{
    GDCLASS(Player, CharacterBody2D);
    
private:
    int dmg = 1;
    int speed;
    int jump_power;
    AnimatedSprite2D *anim_sprite = nullptr;
    AnimationPlayer *anim_player = nullptr;
    Area2D* attack_area = nullptr;
    void _set_speed(int new_speed);
    int _get_speed();

    AnimationPlayer* get_target_node() {return anim_player;};
    void set_target_node(AnimationPlayer *new_anim){anim_player = new_anim;};

    Area2D* get_attack_area() {return attack_area;};
    void set_attack_area(Area2D* new_node){attack_area = new_node;};

    void _set_jump_power(int new_jump_power);
    int _get_jump_power();
    void _on_bat_entered(Node2D* body);
    void die();
protected:
    static void _bind_methods();
public:
    
    Player();
    ~Player();
    void _physics_process(double delta) override;
    void _ready() override;
    
};


