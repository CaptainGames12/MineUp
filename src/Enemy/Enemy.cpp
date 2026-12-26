
#include "Enemy.hpp"
using namespace godot;
void Enemy::_bind_methods(){
    ClassDB::bind_method(D_METHOD("get_attack_area"), &Enemy::get_attack_area);
    ClassDB::bind_method(D_METHOD("set_attack_area", "area2d"), &Enemy::set_attack_area);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "attack_area", PROPERTY_HINT_NODE_TYPE, "Area2D"), "set_attack_area", "get_attack_area");
    ClassDB::bind_method(D_METHOD("get_detect_area"), &Enemy::get_detect_area);
    ClassDB::bind_method(D_METHOD("set_detect_area", "area2d"), &Enemy::set_detect_area);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "detect_area", PROPERTY_HINT_NODE_TYPE, "Area2D"), "set_detect_area", "get_detect_area");
}

       