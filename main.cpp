#include "Game.h"
#include <exception>
#include <iostream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        const Level level{
            {"goblin:4spd:1dmg", "slime:2spd:2dmg", "goblin:3spd:1dmg"},
            {"slime:2spd:2dmg", "slime:3spd:2dmg", "ent:1spd:8dmg", "goblin:4spd:1dmg"},
            {"ent:2spd:8dmg", "slime:2spd:2dmg", "goblin:5spd:1dmg", "ent:1spd:8dmg"}
        };
        Game game(level);
        game.run();
    } catch (const std::exception& error) {
        std::cout << "Ошибка: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
