#include "game.hpp"
#include <iostream>

int main() {
    try {
        Game game;
        game.run();
        
       
        std::this_thread::sleep_for(std::chrono::seconds(31));
        game.stop();
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}