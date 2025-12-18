#include "visitor.h"
#include "NPC.h"
#include "position.h"
#include "observer.h"
#include <iostream>
#include <random>
#include <cmath>

static thread_local std::mt19937 rng(std::random_device{}());

double distance(const NPC& a, const NPC& b) {
    Position pos_a{(int)a.GetX(), (int)a.GetY()};
    Position pos_b{(int)b.GetX(), (int)b.GetY()};
    return distance(pos_a, pos_b);
}

FightVisitor::FightVisitor(std::shared_ptr<NPC> attacker, World& w, std::shared_ptr<KillSubject> sub)
    : attacker_(std::move(attacker)), world_(w), kill_subject_(std::move(sub)) {}

void FightVisitor::process_kill(NPC& victim) {
    KillEvent e = {
        attacker_->Name(),
        attacker_->Type(),
        victim.Name(),
        victim.Type()
    };
    
    if (kill_subject_) {
        kill_subject_->notify(e);
    }
    
    dead_list_.insert(&victim);
}

void FightVisitor::applyKills() {
    for (NPC* victim : dead_list_) {
        world_.remove(victim);
    }
    dead_list_.clear();
}

int FightVisitor::rollDice() {
    static thread_local std::uniform_int_distribution<int> dist(1, 6);
    return dist(rng);
}

void FightVisitor::visit(Elf& defender) {
    if (attacker_.get() == &defender) return;
    if (distance(*attacker_, defender) > std::max(attackDistance(attacker_->Type()), attackDistance(defender.Type()))) 
        return;

    if (attacker_->Type() == NpcType::Dragon) {
        if (rollDice() > rollDice()) {
            process_kill(defender);
        }
    }
}

void FightVisitor::visit(Dragon& defender) {
    if (attacker_.get() == &defender) return;
    if (distance(*attacker_, defender) > std::max(attackDistance(attacker_->Type()), attackDistance(defender.Type()))) 
        return;

    if (attacker_->Type() == NpcType::Druid) {
        if (rollDice() > rollDice()) {
            process_kill(defender);
        }
    }
}

void FightVisitor::visit(Druid& defender) {
    if (attacker_.get() == &defender) return;
    if (distance(*attacker_, defender) > std::max(attackDistance(attacker_->Type()), attackDistance(defender.Type()))) 
        return;

    if (attacker_->Type() == NpcType::Elf) {
        if (rollDice() > rollDice()) {
            process_kill(defender);
        }
    }
}