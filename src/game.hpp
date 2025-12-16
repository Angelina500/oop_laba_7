#ifndef GAME_HPP
#define GAME_HPP

#include <vector>
#include <memory>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include "npc.hpp"

class Game {
public:
    Game();
    ~Game();
    
    void run(); 
    void stop(); 
    
private:
    void movementThread();
    void combatThread();
    void printThread();
    
    std::vector<std::shared_ptr<NPC>> npcs;
    mutable std::shared_mutex npcsMutex;
    
    std::vector<std::pair<int, int>> combatQueue;
    std::mutex combatMutex;
    std::condition_variable combatCV;
    
    bool running;
    std::thread mover;
    std::thread combat;
    std::thread printer;
    
    void createNPCs();
    void printMap() const;
    void printSurvivors() const;
};

#endif