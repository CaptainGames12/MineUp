#pragma once
#include "godot_cpp/classes/character_body2d.hpp"

#include "godot_cpp/classes/area2d.hpp"
#include "godot_cpp/classes/node2d.hpp"
using godot::Area2D;
using godot::Node2D;
using godot::CharacterBody2D;

class Player;

class Enemy: public CharacterBody2D
{
    GDCLASS(Enemy, CharacterBody2D);

    public:
        
        Enemy(){};
        virtual ~Enemy() = default;
        Area2D* get_attack_area(){
            return attack_area;
        }
        void set_attack_area(Area2D* area){
            attack_area = area;
        }
        Area2D* get_detect_area(){
            return detect_area;
        }
        void set_detect_area(Area2D* area){
            detect_area = area;
        }
        virtual void take_damage(int dmg) = 0;
    protected:
        Area2D* attack_area = nullptr;
        Area2D* detect_area = nullptr;
        Player* player = nullptr;
        int health = 3;
        int dmg = 1000;
        double speed = 1;
        static void _bind_methods();
        virtual void attack(Player* player) = 0;
        
        virtual void on_detect_area_entered(Node2D* body) = 0;
        virtual void on_attack_area_entered(Node2D* body) = 0;
        virtual void on_detect_area_exited(Node2D* body) = 0;
};