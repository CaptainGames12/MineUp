#include "Deposits.hpp"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void Deposits::_bind_methods() {
    
    ClassDB::bind_method(D_METHOD("_on_area_pickaxe_entered", "area"), &Deposits::_on_area_pickaxe_entered);

    ClassDB::bind_method(D_METHOD("set_cpu_particles", "particles"), &Deposits::set_cpu_particles);
    ClassDB::bind_method(D_METHOD("get_cpu_particles"), &Deposits::get_cpu_particles);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "cpu_particles_2d", PROPERTY_HINT_NODE_TYPE, "CPUParticles2D"), "set_cpu_particles", "get_cpu_particles");

  
    ClassDB::bind_method(D_METHOD("set_crash_sound", "sound"), &Deposits::set_crash_sound);
    ClassDB::bind_method(D_METHOD("get_crash_sound"), &Deposits::get_crash_sound);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "crash_sound", PROPERTY_HINT_NODE_TYPE, "AudioStreamPlayer2D"), "set_crash_sound", "get_crash_sound");
}

Deposits::Deposits() {
 
}
Deposits::~Deposits() {}

void Deposits::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

 
    connect("area_entered", Callable(this, "_on_area_pickaxe_entered"));
}

void Deposits::_exit_tree() {
    
}

void Deposits::_on_area_pickaxe_entered(Area2D* area) {
    durability -= 1;

    if (cpu_particles_2d != nullptr) {
        cpu_particles_2d->set_emitting(true);
    } else {
        UtilityFunctions::printerr("Deposits: Не призначено cpu_particles_2d в Інспекторі!");
    }

    
    Object* global = Engine::get_singleton()->get_singleton("Global");
    if (global != nullptr) {
        global->call("set_score", 1000);
    } else {
        UtilityFunctions::printerr("Deposits not found!");
    }

    if (crash_sound != nullptr) {
        crash_sound->play();
    } else {
        UtilityFunctions::printerr("Deposits no sound in inspector");
    }

    if (durability <= 0) {
        queue_free();
    }
}


void Deposits::set_cpu_particles(CPUParticles2D* particles) {
    cpu_particles_2d = particles;
}

CPUParticles2D* Deposits::get_cpu_particles() const {
    return cpu_particles_2d;
}

void Deposits::set_crash_sound(AudioStreamPlayer2D* sound) {
    crash_sound = sound;
}

AudioStreamPlayer2D* Deposits::get_crash_sound() const {
    return crash_sound;
}