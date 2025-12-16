#include "game.hpp"
#include <iostream>
#include <chrono>
#include <algorithm>

using namespace std::chrono_literals;

static std::mutex g_cout_mutex;

Game::Game() : running(false) {
    createNPCs();
}

Game::~Game() {
    stop();
}

void Game::createNPCs() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> pos(0, 100);
    
    std::lock_guard<std::shared_mutex> lock(npcsMutex);
    for (int i = 0; i < 50; ++i) {
        npcs.push_back(std::make_shared<NPC>(
            i, NPC::DRUID, pos(gen), pos(gen)
        ));
    }
}

void Game::run() {
    running = true;
    mover = std::thread(&Game::movementThread, this);
    combat = std::thread(&Game::combatThread, this);
    printer = std::thread(&Game::printThread, this);
}

void Game::stop() {
    running = false;
    combatCV.notify_all();
    
    if (mover.joinable()) mover.join();
    if (combat.joinable()) combat.join();
    if (printer.joinable()) printer.join();
}

void Game::movementThread() {
    while (running) {
        {
            std::shared_lock<std::shared_mutex> lock(npcsMutex);
            for (auto& npc : npcs) {
                npc->move();
            }
        }
        
        std::vector<std::pair<int, int>> fights;
        {
            std::shared_lock<std::shared_mutex> lock(npcsMutex);
            for (size_t i = 0; i < npcs.size(); ++i) {
                for (size_t j = i + 1; j < npcs.size(); ++j) {
                    if (npcs[i]->canKill(*npcs[j])) {
                        fights.push_back({npcs[i]->getId(), npcs[j]->getId()});
                    }
                }
            }
        }
        
        if (!fights.empty()) {
            std::lock_guard<std::mutex> lock(combatMutex);
            combatQueue.insert(combatQueue.end(), fights.begin(), fights.end());
            combatCV.notify_one();
        }
        
        std::this_thread::sleep_for(100ms);
    }
}

void Game::combatThread() {
    while (running) {
        std::vector<std::pair<int, int>> localFights;
        {
            std::unique_lock<std::mutex> lock(combatMutex);
            combatCV.wait_for(lock, 100ms, [this]() {
                return !combatQueue.empty() || !running;
            });
            localFights.swap(combatQueue);
        }
        
        std::lock_guard<std::shared_mutex> lock(npcsMutex);
        for (auto& [id1, id2] : localFights) {
            auto npc1 = std::find_if(npcs.begin(), npcs.end(),
                [id1](const auto& n) { return n->getId() == id1 && n->isAlive(); });
            auto npc2 = std::find_if(npcs.begin(), npcs.end(),
                [id2](const auto& n) { return n->getId() == id2 && n->isAlive(); });
            
            if (npc1 != npcs.end() && npc2 != npcs.end()) {
                if ((*npc1)->fight(**npc2)) {
                    (*npc2)->kill();
                } else {
                    (*npc1)->kill();
                }
            }
        }
    }
}

void Game::printThread() {
    auto start = std::chrono::steady_clock::now();
    while (running) {
        auto now = std::chrono::steady_clock::now();
        if (now - start > 30s) {
            running = false;
            combatCV.notify_all();
            break;
        }
        
        printMap();
        std::this_thread::sleep_for(1s);
    }
    printSurvivors();
}

void Game::printMap() const {
    std::lock_guard<std::shared_mutex> lock(npcsMutex);
    std::lock_guard<std::mutex> coutLock(g_cout_mutex);
    
    std::cout << "\033[2J\033[H";
    std::cout << "Time: " << std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count() % 30 << "s\n";
    
    for (int y = 0; y <= 100; y += 5) {
        for (int x = 0; x <= 100; x += 5) {
            bool found = false;
            for (const auto& npc : npcs) {
                if (npc->isAlive() && 
                    npc->getX() >= x && npc->getX() < x + 5 &&
                    npc->getY() >= y && npc->getY() < y + 5) {
                    std::cout << "D";
                    found = true;
                    break;
                }
            }
            if (!found) std::cout << ".";
        }
        std::cout << "\n";
    }
}

void Game::printSurvivors() const {
    std::shared_lock<std::shared_mutex> lock(npcsMutex);
    std::lock_guard<std::mutex> coutLock(g_cout_mutex);
    
    std::cout << "\n=== Survivors ===\n";
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            std::cout << "NPC " << npc->getId() << " at (" 
                      << npc->getX() << ", " << npc->getY() << ")\n";
        }
    }
    std::cout << "Total survivors: " 
              << std::count_if(npcs.begin(), npcs.end(), 
                    [](const auto& n) { return n->isAlive(); }) 
              << "\n";
}