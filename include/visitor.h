#pragma once

#include <set>
#include <memory>
#include "world.h"
#include "NPC.h"
#include "observer.h"

double distance(const NPC& a, const NPC& b);

class Elf;
class Dragon;
class Druid;

class Visitor {
public:
    virtual void visit(Elf& defender) = 0;
    virtual void visit(Dragon& defender) = 0;
    virtual void visit(Druid& defender) = 0;
    virtual ~Visitor() = default;
};

class FightVisitor : public Visitor {
public:
    FightVisitor(std::shared_ptr<NPC> attacker, World& w, std::shared_ptr<KillSubject> sub);

    void applyKills();
    void visit(Elf& defender) override;
    void visit(Dragon& defender) override;
    void visit(Druid& defender) override;

private:
    std::shared_ptr<NPC> attacker_;
    World& world_;
    std::shared_ptr<KillSubject> kill_subject_;
    std::set<NPC*> dead_list_;
    
    void process_kill(NPC& victim);
    int rollDice();
};