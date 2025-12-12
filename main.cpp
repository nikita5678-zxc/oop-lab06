// main.cpp
#include "include/npc_system.hpp"
#include <iostream>
#include <memory>

int main() {
    Dungeon dungeon;
    dungeon.addObserver(std::make_shared<ConsoleObserver>());
    dungeon.addObserver(std::make_shared<FileObserver>("log.txt"));

    dungeon.addNPC(std::make_shared<Bear>("Медведь", 100, 200));
    dungeon.addNPC(std::make_shared<Duck>("Выпь", 110, 210));   
    dungeon.addNPC(std::make_shared<Desman>("Выхухоль", 400, 450)); 

    std::cout << "=== Initial state ===\n";
    dungeon.print();

    std::cout << "\n=== Starting battle with range 50 ===\n";
    dungeon.battle(50.0);

    std::cout << "\n=== After battle ===\n";
    dungeon.print();

    return 0;
}