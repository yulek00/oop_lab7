#include <iostream>
#include <memory>
#include <thread>
#include <atomic>
#include <mutex>
#include <chrono>
#include <cstdlib> 
#include <ctime>   

#include "world.h"
#include "NPC_factory.h"
#include "observer.h"
#include "visitor.h"
#include "fight.h"
#include "position.h"
#include "NPC.h"

std::mutex cout_mutex;
std::atomic_bool stop_flag{false};

void move_thread(World& world, FightQueue& queue) {
    while (!stop_flag) {
        {
            std::unique_lock<std::shared_mutex> lock(world.getMutex());
            auto& npcs = world.get_npcs();

            for (auto& npc : npcs) {
                npc->moveRandomly();
            }

            for (size_t i = 0; i < npcs.size(); ++i) {
                for (size_t j = i + 1; j < npcs.size(); ++j) {
                    double max_dist = std::max(
                        attackDistance(npcs[i]->Type()),
                        attackDistance(npcs[j]->Type())
                    );
                    
                    Position pos1{(int)npcs[i]->GetX(), (int)npcs[i]->GetY()};
                    Position pos2{(int)npcs[j]->GetX(), (int)npcs[j]->GetY()};
                    
                    if (distance(pos1, pos2) <= max_dist) {
                        queue.push({npcs[i], npcs[j]});
                    }
                }
            }
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void fight_thread(World& world, std::shared_ptr<KillSubject> subject, FightQueue& queue) {
    while (true) {
        FightTask task;
        if (!queue.pop(task, stop_flag.load())) {
            break;
        }

        {
            std::shared_lock<std::shared_mutex> lock(world.getMutex());
            if (!task.a || !task.b) continue;
            if (!world.isAlive(task.a.get()) || !world.isAlive(task.b.get())) {
                continue;
            }
        }

        FightVisitor visitor(task.a, world, subject);
        task.b->Accept(visitor);
        visitor.applyKills();
    }
}

int main() {
    srand(time(0)); 
    
    auto subject = std::make_shared<KillSubject>();
    subject->addObserver(std::make_shared<ConsoleObserver>());
    subject->addObserver(std::make_shared<FileObserver>("log.txt"));

    World world(subject);
    FightQueue queue;

    for (int i = 0; i < 50; i++) {
        NpcType type = static_cast<NpcType>((rand() % 3) + 1);
        std::string name = "NPC_" + std::to_string(i);
        
        int x = rand() % 501;
        int y = rand() % 501;
        Position pos(x, y);
        
        try {
            auto npc = NPCFactory::create(type, name, pos);
            world.add(npc);
        } catch (const std::exception& e) {
            std::cerr << "Ошибка при создании NPC: " << e.what() << std::endl;
        }
    }

    std::thread mover(move_thread, std::ref(world), std::ref(queue));
    std::thread fighter(fight_thread, std::ref(world), subject, std::ref(queue));

    for (int i = 0; i < 30; i++) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        {
            std::lock_guard<std::mutex> lock(cout_mutex);
            world.print_all();
        }
    }

    stop_flag = true;
    queue.push({});  
    mover.join();
    fighter.join();

    {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "\n=== Финальное состояние ===\n";
        world.print_all();
    }

    NPCFactory::saveToFile(world, "output.txt");
    return 0;
}