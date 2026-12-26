#pragma once
#include "Enemy.hpp"
#include "Global.hpp"
#include "godot_cpp/classes/random_number_generator.hpp"
#include "godot_cpp/classes/animation_player.hpp"
using godot::Node2D;
using godot::RandomNumberGenerator;
using godot::AnimationPlayer;
class Bat: public Enemy
{

    GDCLASS(Bat, Enemy);
    public:
        
        Bat(){};
        virtual ~Bat()=default;
        void _physics_process(double delta) override;
        void _ready() override;
        Ref<RandomNumberGenerator> rng;
        void take_damage(int dmg) override;
    protected:
        double speed = 0.5;
        int health = 3;
        int dmg = 3*1000;
        Vector2 start_pos;
        double offset = 6;
        Vector2 new_target_pos = Vector2(0, 0);
        AnimationPlayer* anim_player = nullptr;
        bool is_dead = false;
        void attack(Player* player) override
        {
            Global::get_singleton()->set_score(-dmg);
            if(anim_player)
                anim_player->play("attack_restart");
        };
        static void _bind_methods();
        void set_speed(double new_speed){speed = new_speed;};
        double get_speed(){return speed;}
        
        void on_detect_area_entered(Node2D* body) override;
        void on_attack_area_entered(Node2D* body) override;
        void on_detect_area_exited(Node2D* body) override;
};