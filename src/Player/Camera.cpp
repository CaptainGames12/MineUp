#include "Camera.h"
#include <godot_cpp/core/class_db.hpp>
#include "SignalBus.hpp"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/area2d.hpp>
using namespace godot;
Camera::Camera(){
    movement_speed = 1;
    move_camera = false;
    start_area = nullptr;
    fall_area = nullptr;
}
Camera::~Camera(){

}
void Camera::_ready(){
    if (Engine::get_singleton()->is_editor_hint()) {
        return; 
    }
    if(!fall_area)
    {
        fall_area = get_node<Area2D>("FallArea");
        print_line("fall area is found");
        if(fall_area){
            fall_area -> connect("body_entered", Callable(this, "finish_level"));
        }
        else{
            print_error("No node found");
        }
    }
    
    SignalBus::get_instance()->connect("player_fail", Callable(this, "change_camera_state"));
    SignalBus::get_instance()->connect("player_finished", Callable(this, "change_camera_state"));
         
    if(start_area)
        start_area->connect("body_entered", Callable(this, "start_level"));
}
void Camera::finish_level(Node2D* body){
    print_line("level finished");
    SignalBus::get_instance()->emit_signal("player_fail");
    
}
void Camera::change_camera_state(){
    move_camera = false;
}
void Camera::_process(double delta)
{
    if(move_camera)
    {
        move_local_y(-movement_speed*delta);
    }
}
void Camera::start_level(Node2D* body){
    move_camera = true;
}
void Camera::_bind_methods(){
    ClassDB::bind_method(D_METHOD("start_level"), &Camera::start_level);
    ClassDB::bind_method(D_METHOD("finish_level"), &Camera::finish_level);
    ClassDB::bind_method(D_METHOD("change_camera_state"), &Camera::change_camera_state);
    BIND_PROPERTY(Variant::FLOAT, Camera, movement_speed, set_movement_speed, get_movement_speed);
    BIND_PROPERTY(Variant::BOOL, Camera, move_camera, set_camera_state, get_camera_state);
    BIND_PROPERTY_HINT(Variant::OBJECT, Camera, "start_area", set_area, get_area, PROPERTY_HINT_NODE_TYPE, "Area2D");
    
}

