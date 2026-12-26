import os
import glob
env = DefaultEnvironment()

# Обов'язкові прапорці для динамічної бібліотеки на Linux
env.Append(CCFLAGS=['-fPIC', '-std=c++17'])

# 1. ЯВНО вказуємо компілятору всі шляхи до заголовних файлів godot-cpp
env.Append(CPPPATH=[
    "src/",
    "godot-cpp/gdextension",
    "godot-cpp/include",
    "godot-cpp/gen/include"
])

# 2. Вказуємо, де лежить скомпільована бібліотека godot-cpp і лінкуємо її.
# (SCons сам підставить префікс 'lib' і суфікс '.a' до цієї назви)
env.Append(LIBPATH=["godot-cpp/bin/"])
env.Append(LIBS=["godot-cpp.linux.template_debug.x86_64"])

# 3. Збираємо ваш код

sources = glob.glob('src/**/*.cpp', recursive=True)

# 4. Створюємо фінальний файл у папку вашої гри
env.SharedLibrary(
    "game/bin/my_extension",
    source=sources
)
