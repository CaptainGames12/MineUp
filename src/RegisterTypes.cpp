
#include "Deposits.hpp"
#include "Player/Camera.h"
#include "Player/Player.h"
#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>
#include <godot_cpp/classes/engine.hpp>
#include "Enemy/Enemy.hpp"
#include "Global.hpp"
#include "SignalBus.hpp"
#include "Enemy/Bat.hpp"
using namespace godot;

static Global* global_instance = nullptr;
static SignalBus* signal_bus_instance = nullptr;
// Функція ініціалізації (викликається під час завантаження бібліотеки)
void initialize_extension(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }
    ClassDB::register_class<Global>();
    Global* global_instance = memnew(Global);
    Engine::get_singleton()->register_singleton("Global",global_instance);
    ClassDB::register_class<SignalBus>();
    SignalBus* bus_instance = memnew(SignalBus);
    Engine::get_singleton()->register_singleton("SignalBus",bus_instance);

    ClassDB::register_class<Camera>();
    ClassDB::register_class<Player>();
    ClassDB::register_class<Deposits>();
    ClassDB::register_abstract_class<Enemy>();
    ClassDB::register_class<Bat>();
}

// Функція деініціалізації (викликається під час закриття гри/редактора)
void uninitialize_extension(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }
    Engine::get_singleton()->unregister_singleton("Global");
    if (global_instance != nullptr) {
        memdelete(global_instance);
        global_instance = nullptr;
    }

    Engine::get_singleton()->unregister_singleton("SignalBus");
    if (signal_bus_instance != nullptr) {
        memdelete(signal_bus_instance);
        signal_bus_instance = nullptr;
    }
}

// Головна точка входу для GDExtension
extern "C" {
GDExtensionBool GDE_EXPORT my_extension_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
    godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

    init_obj.register_initializer(initialize_extension);
    init_obj.register_terminator(uninitialize_extension);
    init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

    return init_obj.init();
}
}
