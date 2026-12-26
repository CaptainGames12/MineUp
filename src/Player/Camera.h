#pragma once
#include <godot_cpp/classes/camera2d.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#define BIND_PROPERTY(type, class_name, prop_name, setter, getter) \
    ClassDB::bind_method(D_METHOD(#setter), &class_name::setter);   \
    ClassDB::bind_method(D_METHOD(#getter), &class_name::getter);   \
    ADD_PROPERTY(PropertyInfo(type, #prop_name), #setter, #getter);
#define BIND_PROPERTY_HINT(type, class_name, prop_name, setter, getter, hint, hint_string) \
    ClassDB::bind_method(D_METHOD(#setter), &class_name::setter);                          \
    ClassDB::bind_method(D_METHOD(#getter), &class_name::getter);                          \
    ADD_PROPERTY(PropertyInfo(type, #prop_name, hint, hint_string), #setter, #getter);

using namespace godot;
class Camera: public godot::Camera2D
{
    GDCLASS(Camera, Camera2D);
public:
    
    Camera();
    ~Camera();
    void set_movement_speed(float speed){ movement_speed=speed; };
    float get_movement_speed(){ return movement_speed; };
    void set_camera_state(bool new_state){ move_camera = new_state; };
    bool get_camera_state(){ return move_camera; };
    void _process(double delta) override;
    
    void _ready() override;
    Area2D *get_area() {return start_area;};
    void set_area(Area2D *new_area){start_area = new_area;};
    void start_level(Node2D* body);
protected:
    static void _bind_methods();
private:
    float movement_speed;
    bool move_camera;
    Area2D *start_area = nullptr;
    Area2D *fall_area = nullptr;
    void finish_level(Node2D* body);
    void change_camera_state();
};