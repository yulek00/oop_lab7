#include "NPC.h"
#include "visitor.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <cmath>

static thread_local std::mt19937 rng(std::random_device{}());

NPC::NPC(double x, double y, const std::string& name, const NpcType type)
    : x(x), y(y), name(name), type(type) {}

double NPC::GetX() const { return x; }
double NPC::GetY() const { return y; }
const std::string& NPC::Name() const { return name; }
NpcType NPC::Type() const { return type; }

void NPC::print() const {
    std::cout << NpcTypeToString(type) << " [" << name << "] at (" << x << ", " << y << ")" << std::endl;
}

Elf::Elf(double x, double y, const std::string& name)
    : NPC(x, y, name, NpcType::Elf) {}

void Elf::Accept(Visitor& visitor) {
    visitor.visit(*this);
}

void Elf::moveRandomly() {
    int step = moveDistance(NpcType::Elf);
    std::uniform_int_distribution<int> dist(-step, step);
    
    double new_x = x + dist(rng);
    double new_y = y + dist(rng);
    
    x = std::clamp(new_x, 0.0, 500.0);
    y = std::clamp(new_y, 0.0, 500.0);
}

Dragon::Dragon(double x, double y, const std::string& name)
    : NPC(x, y, name, NpcType::Dragon) {}

void Dragon::Accept(Visitor& visitor) {
    visitor.visit(*this);
}

void Dragon::moveRandomly() {
    int step = moveDistance(NpcType::Dragon);
    std::uniform_int_distribution<int> dist(-step, step);
    
    double new_x = x + dist(rng);
    double new_y = y + dist(rng);
    
    x = std::clamp(new_x, 0.0, 500.0);
    y = std::clamp(new_y, 0.0, 500.0);
}

Druid::Druid(double x, double y, const std::string& name)
    : NPC(x, y, name, NpcType::Druid) {}

void Druid::Accept(Visitor& visitor) {
    visitor.visit(*this);
}

void Druid::moveRandomly() {
    int step = moveDistance(NpcType::Druid);
    std::uniform_int_distribution<int> dist(-step, step);
    
    double new_x = x + dist(rng);
    double new_y = y + dist(rng);
    
    x = std::clamp(new_x, 0.0, 500.0);
    y = std::clamp(new_y, 0.0, 500.0);
}

std::string NpcTypeToString(NpcType type) {
    switch (type) {
        case NpcType::Elf: return "Elf";
        case NpcType::Dragon: return "Dragon";
        case NpcType::Druid: return "Druid";
        default: return "Unknown";
    }
}

int moveDistance(NpcType type) {
    switch (type) {
        case NpcType::Elf: return 20;
        case NpcType::Dragon: return 40;
        case NpcType::Druid: return 15;
        default: return 0;
    }
}

int attackDistance(NpcType type) {
    switch (type) {
        case NpcType::Elf: return 30;
        case NpcType::Dragon: return 50;
        case NpcType::Druid: return 20;
        default: return 0;
    }
}