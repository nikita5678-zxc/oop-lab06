#include "../include/npc_system.hpp"
#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>



TEST(DungeonTest, BearCreation) {
    auto bear = std::make_shared<Bear>("Brutus", 10, 20);
    ASSERT_EQ(bear->getName(), "Brutus");
    ASSERT_EQ(bear->getX(), 10);
    ASSERT_EQ(bear->getY(), 20);
    ASSERT_TRUE(bear->isAlive());
}

TEST(DungeonTest, DuckCreation) {
    auto duck = std::make_shared<Duck>("Lancelot", 100, 200);
    ASSERT_EQ(duck->getName(), "Lancelot");
    ASSERT_TRUE(duck->isAlive());
}

TEST(DungeonTest, DesmanCreation) {
    auto desman = std::make_shared<Desman>("Celeborn", 300, 400);
    ASSERT_EQ(desman->getName(), "Celeborn");
    ASSERT_TRUE(desman->isAlive());
}

TEST(DungeonTest, BearVsDesman) {
    auto bear = std::make_shared<Bear>("Gorbag", 0, 0);
    auto desman = std::make_shared<Desman>("Vyhukholka", 0, 0);
    // Выхухоль убивает медведя
    bool result1 = bear->fight(desman);
    bool result2 = desman->fight(bear);
    // bear должен умереть, desman — выжить
    ASSERT_FALSE(bear->isAlive());
    ASSERT_TRUE(desman->isAlive());
}

TEST(DungeonTest, DuckVsBear) {
    auto duck = std::make_shared<Duck>("Utochka", 0, 0);
    auto bear = std::make_shared<Bear>("Mishka", 0, 0);
    // Медведь ест выпь
    bool r1 = duck->fight(bear); // false — выпь не атакует
    bool r2 = bear->fight(duck); // true — медведь убивает
    ASSERT_FALSE(duck->isAlive());
    ASSERT_TRUE(bear->isAlive());
}

TEST(DungeonTest, DesmanVsDuck) {
    auto desman = std::make_shared<Desman>("Vyhukholka", 0, 0);
    auto duck = std::make_shared<Duck>("Utochka", 0, 0);
    // Выхухоль не трогает выпь
    bool r1 = desman->fight(duck); // false
    bool r2 = duck->fight(desman); // false
    ASSERT_TRUE(desman->isAlive());
    ASSERT_TRUE(duck->isAlive());
}

TEST(DungeonTest, BearVsBear) {
    auto bear1 = std::make_shared<Bear>("A", 0, 0);
    auto bear2 = std::make_shared<Bear>("B", 0, 0);
    bear1->fight(bear2);
    bear2->fight(bear1);
    ASSERT_FALSE(bear1->isAlive());
    ASSERT_FALSE(bear2->isAlive());
}

TEST(DungeonTest, FileObserverLogsKills) {
    std::string logFile = "test_log.txt";
    std::filesystem::remove(logFile);

    Dungeon dungeon;
    dungeon.addObserver(std::make_shared<FileObserver>(logFile));

    dungeon.addNPC(std::make_shared<Bear>("Bear", 0, 0));
    dungeon.addNPC(std::make_shared<Duck>("Duck", 0, 0));

    dungeon.battle(10.0); // медведь съест утку

    // Проверяем, что файл создан и содержит запись
    ASSERT_TRUE(std::filesystem::exists(logFile));
    std::ifstream f(logFile);
    std::string line;
    bool found = false;
    while (std::getline(f, line)) {
        if (line.find("Bear killed Duck") != std::string::npos) {
            found = true;
            break;
        }
    }
    ASSERT_TRUE(found);
    std::filesystem::remove(logFile);
}