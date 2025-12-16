#ifndef NPC_HPP
#define NPC_HPP

#include <string>
#include <random>

class NPC {
public:
    enum Type { DRUID };
    NPC(int id, Type type, int x, int y);
    
    void move();
    bool canKill(const NPC& other) const;
    bool fight(const NPC& other);
    
    int getId() const;
    Type getType() const;
    int getX() const;
    int getY() const;
    bool isAlive() const;
    void kill();
    
    std::string getTypeName() const;
    static int getMoveDistance(Type type);
    static int getKillDistance(Type type);
    
    static int rollDice();
    
private:
    int id;
    Type type;
    int x, y;
    bool alive;
    
    static std::mt19937 rng;
};

#endif