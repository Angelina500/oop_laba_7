#include "npc.hpp"
#include <cmath>
#include <iostream>

std::mt19937 NPC::rng(std::random_device{}());

NPC::NPC(int id, Type type, int x, int y) 
    : id(id), type(type), x(x), y(y), alive(true) {}

void NPC::move() {
    if (!alive) return;
    
    int moveDist = getMoveDistance(type);
    std::uniform_int_distribution<> dirDist(-moveDist, moveDist);
    int dx = dirDist(rng);
    int dy = dirDist(rng);
    
    x = x + dx;
    y = y + dy;
    
    if (x < 0) x = 0;
    if (x > 100) x = 100;
    if (y < 0) y = 0;
    if (y > 100) y = 100;
}

bool NPC::canKill(const NPC& other) const {
    if (!alive || !other.alive) return false;
    int dx = x - other.x;
    int dy = y - other.y;
    double dist = std::sqrt(dx*dx + dy*dy);
    return dist <= getKillDistance(type);
}

bool NPC::fight(const NPC& other) {
    int atk = rollDice();
    int def = rollDice();
    return atk > def;
}

int NPC::getId() const { return id; }
NPC::Type NPC::getType() const { return type; }
int NPC::getX() const { return x; }
int NPC::getY() const { return y; }
bool NPC::isAlive() const { return alive; }
void NPC::kill() { alive = false; }

std::string NPC::getTypeName() const {
    switch(type) {
        case DRUID: return "Druid";
        default: return "Unknown";
    }
}

int NPC::getMoveDistance(NPC::Type type) {
    switch(type) {
        case DRUID: return 10;
        default: return 0;
    }
}

int NPC::getKillDistance(NPC::Type type) {
    switch(type) {
        case DRUID: return 10;
        default: return 0;
    }
}

int NPC::rollDice() {
    std::uniform_int_distribution<> d6(1, 6);
    return d6(rng);
}