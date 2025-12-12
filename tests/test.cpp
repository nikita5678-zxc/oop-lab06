#include "../include/npc_system.hpp"
#include <gtest/gtest.h>
#include <fstream>
#include <filesystem>

class DungeonTest : public ::testing::Test {
protected:
    void TearDown() override {

        std::filesystem::remove("test_log.txt");
        std::filesystem::remove("test_save.txt");
    }
};

TEST_F(DungeonTest, OrcCreation) {
    auto orc = std::make_shared<Orc>("Brutus", 10, 20);
    EXPECT_EQ(orc->getName(), "Brutus");
    EXPECT_EQ(orc->getX(), 10);
    EXPECT_EQ(orc->getY(), 20);
    EXPECT_TRUE(orc->isAlive());
}

TEST_F(DungeonTest, KnightCreation) {
    auto knight = std::make_shared<Knight>("Lancelot", 100, 200);
    EXPECT_EQ(knight->getName(), "Lancelot");
    EXPECT_EQ(knight->getX(), 100);
    EXPECT_EQ(knight->getY(), 200);
}

TEST_F(DungeonTest, ElfCreation) {
    auto elf = std::make_shared<Elf>("Celeborn", 300, 400);
    EXPECT_EQ(elf->getName(), "Celeborn");
}

// Тест: логика боя — Orc vs Elf → Elf wins
TEST_F(DungeonTest, OrcVsElf) {
    auto orc = std::make_shared<Orc>("Gorbag", 0, 0);
    auto elf = std::make_shared<Elf>("Legolas", 0, 0);

    bool fought = orc->fight(elf);
    EXPECT_TRUE(fought);
    EXPECT_FALSE(orc->isAlive());
    EXPECT_TRUE(elf->isAlive());
}

// Тест: Knight vs Orc → Knight wins
TEST_F(DungeonTest, KnightVsOrc) {
    auto knight = std::make_shared<Knight>("Arthur", 0, 0);
    auto orc = std::make_shared<Orc>("Ugluk", 0, 0);

    knight->fight(orc);
    EXPECT_FALSE(orc->isAlive());
    EXPECT_TRUE(knight->isAlive());
}

// Тест: Elf vs Knight → Elf wins
TEST_F(DungeonTest, ElfVsKnight) {
    auto elf = std::make_shared<Elf>("Thranduil", 0, 0);
    auto knight = std::make_shared<Knight>("Bedivere", 0, 0);

    elf->fight(knight);
    EXPECT_FALSE(knight->isAlive());
    EXPECT_TRUE(elf->isAlive());
}

// Тест: одинаковые типы → оба погибают
TEST_F(DungeonTest, OrcVsOrc) {
    auto orc1 = std::make_shared<Orc>("A", 0, 0);
    auto orc2 = std::make_shared<Orc>("B", 0, 0);

    orc1->fight(orc2);
    EXPECT_FALSE(orc1->isAlive());
    EXPECT_FALSE(orc2->isAlive());
}





// Тест: Observer логирует убийства
TEST_F(DungeonTest, FileObserverLogsKills) {
    std::vector<std::string> logs;

    // Временный наблюдатель, записывающий в память
    class MemoryObserver : public Observer {
        std::vector<std::string>& logs;
    public:
        explicit MemoryObserver(std::vector<std::string>& l) : logs(l) {}
        void onKill(const std::string& killer, const std::string& victim) override {
            logs.push_back(killer + " killed " + victim);
        }
    };

    Dungeon dungeon;
    dungeon.addObserver(std::make_shared<MemoryObserver>(logs));
    dungeon.addNPC(std::make_shared<Elf>("Elf", 0, 0));
    dungeon.addNPC(std::make_shared<Orc>("Orc", 0, 0));

    dungeon.battle(10.0);

    ASSERT_EQ(logs.size(), 1);
    EXPECT_EQ(logs[0], "Elf killed Orc");
}

// Тест: NPC вне радиуса не сражаются
