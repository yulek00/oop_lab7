#include "world.h"
#include <algorithm>
#include <iostream>
#include <shared_mutex>

World::World(std::shared_ptr<KillSubject> subject)
    : kill_subject_(std::move(subject)) {}

const std::vector<std::shared_ptr<NPC>>& World::get_npcs() const {
    return npcs_;
}

std::vector<std::shared_ptr<NPC>>& World::get_npcs() {
    return npcs_;
}

void World::add(std::shared_ptr<NPC> npc) {
    std::string name = npc->Name();
    if (existing_names_.find(name) != existing_names_.end()) {
        throw std::runtime_error("NPC with name '" + name + "' already exists");
    }
    npcs_.push_back(std::move(npc));
    existing_names_.insert(name);
}

void World::remove(const NPC* p) {
    if (!p) return;
    
    auto it = std::find_if(npcs_.begin(), npcs_.end(),
        [p](const auto& npc) { return npc.get() == p; });
    
    if (it != npcs_.end()) {
        existing_names_.erase((*it)->Name());
        npcs_.erase(it);
    }
}

void World::print_all() const {
    std::shared_lock<std::shared_mutex> lock(world_mutex_);
    std::cout << "CURRENT WORLD STATE (" << npcs_.size() << " NPCs):\n";
    for (const auto& n : npcs_) {
        n->print();
    }
}

bool World::isAlive(const NPC* p) const {
    std::shared_lock<std::shared_mutex> lock(world_mutex_);
    return std::any_of(npcs_.begin(), npcs_.end(),
        [p](const auto& npc) { return npc.get() == p; });
}

std::shared_mutex& World::getMutex() {
    return world_mutex_;
}