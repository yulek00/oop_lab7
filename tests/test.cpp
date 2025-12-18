#include <gtest/gtest.h>
#include <mutex>
#include <memory>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <cmath>

#include "position.h"
#include "world.h"
#include "NPC.h"
#include "NPC_factory.h"
#include "observer.h"

std::mutex cout_mutex;

namespace fs = std::filesystem;

TEST(PositionTest, ValidPosition) {
    Position pos(100, 200);
    EXPECT_TRUE(pos.isValid());
    EXPECT_EQ(pos.x, 100);
    EXPECT_EQ(pos.y, 200);
}

TEST(PositionTest, InvalidPosition) {
    EXPECT_THROW(Position(-1, 100), std::runtime_error);
    EXPECT_THROW(Position(100, 501), std::runtime_error);
    EXPECT_THROW(Position(600, 600), std::runtime_error);
}

TEST(PositionTest, DistanceCalculation) {
    Position a(0, 0);
    Position b(3, 4);
    EXPECT_DOUBLE_EQ(distance(a, b), 5.0);
    
    Position c(100, 100);
    Position d(100, 100);
    EXPECT_DOUBLE_EQ(distance(c, d), 0.0);
    
    Position e(0, 0);
    Position f(0, 500);
    EXPECT_DOUBLE_EQ(distance(e, f), 500.0);
}

class WorldTest : public ::testing::Test {
protected:
    void SetUp() override {
        auto subject = std::make_shared<KillSubject>();
        world = std::make_unique<World>(subject);
    }

    std::unique_ptr<World> world;
};

TEST_F(WorldTest, AddAndRemoveNPC) {
    auto elf = std::make_shared<Elf>(100, 100, "Legolas");
    world->add(elf);
    
    EXPECT_EQ(world->get_npcs().size(), 1);
    EXPECT_TRUE(world->isAlive(elf.get()));
    
    world->remove(elf.get());
    EXPECT_EQ(world->get_npcs().size(), 0);
    EXPECT_FALSE(world->isAlive(elf.get()));
}

TEST_F(WorldTest, DuplicateNamePrevention) {
    auto npc1 = std::make_shared<Elf>(50, 50, "Frodo");
    world->add(npc1);
    
    auto npc2 = std::make_shared<Dragon>(150, 150, "Frodo");
    EXPECT_THROW(world->add(npc2), std::runtime_error);
    
    EXPECT_EQ(world->get_npcs().size(), 1);
}

TEST_F(WorldTest, IsAliveCheck) {
    auto druid = std::make_shared<Druid>(200, 200, "Gandalf");
    world->add(druid);
    
    EXPECT_TRUE(world->isAlive(druid.get()));
    
    world->remove(druid.get());
    EXPECT_FALSE(world->isAlive(druid.get()));
}

class NPCFactoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        auto subject = std::make_shared<KillSubject>();
        world = std::make_unique<World>(subject);
        
        test_input_file = "test_input.txt";
        std::ofstream file(test_input_file);
        file << "Elf Legolas 100 200\n";
        file << "Dragon Smaug 300 400\n";
        file << "Druid Radagast 50 500\n";
        file.close();
        
        test_output_file = "test_output.txt";
    }

    void TearDown() override {
        if (fs::exists(test_input_file)) fs::remove(test_input_file);
        if (fs::exists(test_output_file)) fs::remove(test_output_file);
    }

    std::unique_ptr<World> world;
    std::string test_input_file;
    std::string test_output_file;
};

TEST_F(NPCFactoryTest, CreateFromType) {
    auto elf = NPCFactory::create(NpcType::Elf, "Elrond", Position(50, 50));
    EXPECT_EQ(elf->Type(), NpcType::Elf);
    EXPECT_EQ(elf->Name(), "Elrond");
    EXPECT_EQ(elf->GetX(), 50);
    EXPECT_EQ(elf->GetY(), 50);
}

TEST_F(NPCFactoryTest, LoadFromFile) {
    NPCFactory::loadFromFile(*world, test_input_file);
    EXPECT_EQ(world->get_npcs().size(), 3);
    
    const auto& npcs = world->get_npcs();
    EXPECT_EQ(npcs[0]->Type(), NpcType::Elf);
    EXPECT_EQ(npcs[0]->Name(), "Legolas");
    
    EXPECT_EQ(npcs[1]->Type(), NpcType::Dragon);
    EXPECT_EQ(npcs[1]->Name(), "Smaug");
    
    EXPECT_EQ(npcs[2]->Type(), NpcType::Druid);
    EXPECT_EQ(npcs[2]->Name(), "Radagast");
}

TEST_F(NPCFactoryTest, SaveToFile) {
    world->add(NPCFactory::create(NpcType::Elf, "Galadriel", Position(250, 250)));
    world->add(NPCFactory::create(NpcType::Dragon, "Ancalagon", Position(400, 100)));
    
    NPCFactory::saveToFile(*world, test_output_file);
    
    EXPECT_TRUE(fs::exists(test_output_file));
    
    std::ifstream file(test_output_file);
    std::string content;
    std::getline(file, content);
    EXPECT_NE(content.find("Elf Galadriel 250 250"), std::string::npos);
    
    std::getline(file, content);
    EXPECT_NE(content.find("Dragon Ancalagon 400 100"), std::string::npos);
}

TEST_F(NPCFactoryTest, InvalidPositionHandling) {
    EXPECT_THROW(NPCFactory::create(NpcType::Elf, "Invalid", Position(-10, 300)), std::runtime_error);
    EXPECT_THROW(NPCFactory::create(NpcType::Dragon, "Invalid", Position(600, 600)), std::runtime_error);
}

TEST(NPCTest, ElfMovement) {
    Elf elf(250, 250, "TestElf");
    double initialX = elf.GetX();
    double initialY = elf.GetY();
    
    elf.moveRandomly();
    
    double dx = std::abs(elf.GetX() - initialX);
    double dy = std::abs(elf.GetY() - initialY);
    
    EXPECT_LE(dx, 20.0);
    EXPECT_LE(dy, 20.0);
    EXPECT_GE(elf.GetX(), 0.0);
    EXPECT_LE(elf.GetX(), 500.0);
    EXPECT_GE(elf.GetY(), 0.0);
    EXPECT_LE(elf.GetY(), 500.0);
}

TEST(NPCTest, TypeToString) {
    EXPECT_EQ(NpcTypeToString(NpcType::Elf), "Elf");
    EXPECT_EQ(NpcTypeToString(NpcType::Dragon), "Dragon");
    EXPECT_EQ(NpcTypeToString(NpcType::Druid), "Druid");
    EXPECT_EQ(NpcTypeToString(NpcType::Unknown), "Unknown");
}

TEST(NPCTest, MovementAndAttackDistances) {
    EXPECT_EQ(moveDistance(NpcType::Elf), 20);
    EXPECT_EQ(moveDistance(NpcType::Dragon), 40);
    EXPECT_EQ(moveDistance(NpcType::Druid), 15);
    
    EXPECT_EQ(attackDistance(NpcType::Elf), 30);
    EXPECT_EQ(attackDistance(NpcType::Dragon), 50);
    EXPECT_EQ(attackDistance(NpcType::Druid), 20);
}


TEST(ObserverTest, ConsoleObserverDoesNotThrow) {
    KillEvent event{
        "Legolas", NpcType::Elf,
        "Orc", NpcType::Unknown
    };
    
    ConsoleObserver observer;
    EXPECT_NO_THROW(observer.onKill(event));
}


int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}