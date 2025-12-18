#pragma once

#include <vector>
#include <memory>
#include <set>
#include <shared_mutex>
#include "NPC.h"
#include "observer.h"

class World {
public:
    World(std::shared_ptr<KillSubject> subject);

    const std::vector<std::shared_ptr<NPC>>& get_npcs() const;
    std::vector<std::shared_ptr<NPC>>& get_npcs();
    void add(std::shared_ptr<NPC> npc);
    void remove(const NPC* p);
    void print_all() const;
    bool isAlive(const NPC* p) const;
    std::shared_mutex& getMutex();

private:
    std::vector<std::shared_ptr<NPC>> npcs_;
    std::set<std::string> existing_names_;
    std::shared_ptr<KillSubject> kill_subject_;
    mutable std::shared_mutex world_mutex_;
};