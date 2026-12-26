#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/cpu_particles2d.hpp>
#include <godot_cpp/classes/audio_stream_player2d.hpp>

namespace godot {

class Deposits : public Area2D {
    GDCLASS(Deposits, Area2D)

private:
    CPUParticles2D* cpu_particles_2d = nullptr;
    AudioStreamPlayer2D* crash_sound = nullptr;
    int durability = 3;

protected:
    static void _bind_methods();

public:
    Deposits();
    ~Deposits();

    void _ready() override;
    void _exit_tree() override;

    // Метод для обробки сигналу зіткнення
    void _on_area_pickaxe_entered(Area2D* area);

    // Геттери та Сеттери (обов'язкові для експорту в Інспектор Godot)
    void set_cpu_particles(CPUParticles2D* particles);
    CPUParticles2D* get_cpu_particles() const;

    void set_crash_sound(AudioStreamPlayer2D* sound);
    AudioStreamPlayer2D* get_crash_sound() const;
};

} // namespace godot