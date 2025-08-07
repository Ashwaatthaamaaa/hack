#include "include/MusicPlayer.h"
#include "include/CLIHandler.h"
#include <iostream>
#include <exception>

int main() {
    try {
        // Create the music player instance
        MusicPlayer musicPlayer;
        
        // Create the CLI handler
        CLIHandler cli(musicPlayer);
        
        // Start the main loop
        cli.run();
        
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error occurred" << std::endl;
        return 1;
    }
    
    return 0;
}
