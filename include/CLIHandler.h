#ifndef CLIHANDLER_H
#define CLIHANDLER_H

#include "MusicPlayer.h"
#include <string>
#include <vector>

class CLIHandler {
private:
    MusicPlayer& musicPlayer;
    bool running;

public:
    // Constructor
    CLIHandler(MusicPlayer& player);
    
    // Main loop
    void run();
    void stop() { running = false; }
    
    // Command processing
    bool processCommand(const std::string& input);
    
    // Display help
    void displayHelp();
    void displayWelcome();

private:
    // Command parsing
    std::vector<std::string> parseCommand(const std::string& input);
    std::string toLowerCase(const std::string& str);
    std::string trim(const std::string& str);
    
    // Individual command handlers
    void handleAdd(const std::vector<std::string>& args);
    void handleRemove(const std::vector<std::string>& args);
    void handleMove(const std::vector<std::string>& args);
    void handlePlay(const std::vector<std::string>& args);
    void handlePause();
    void handleStop();
    void handleNext();
    void handlePrevious();
    void handleRate(const std::vector<std::string>& args);
    void handleSearch(const std::vector<std::string>& args);
    void handleSort(const std::vector<std::string>& args);
    void handleShuffle();
    void handleReverse();
    void handleUndo();
    void handleClear(const std::vector<std::string>& args);
    void handleShow(const std::vector<std::string>& args);
    void handleSnapshot(const std::vector<std::string>& args);
    void handleStats();
    void handleHelp();
    void handleExit();
    
    // New playlist management commands
    void handleCreatePlaylist(const std::vector<std::string>& args);
    void handleSwitchPlaylist(const std::vector<std::string>& args);
    void handleDeletePlaylist(const std::vector<std::string>& args);
    void handleMerge(const std::vector<std::string>& args);
    void handleListPlaylists();
    
    // New mini-player mode commands
    void handleMiniMode(const std::vector<std::string>& args);
    void handlePlayNext();
    
    // Utility methods
    bool isInteger(const std::string& str);
    int parseInteger(const std::string& str);
    void printError(const std::string& message);
    void printSuccess(const std::string& message);
    std::string extractQuotedString(const std::string& input, size_t& pos);
};

#endif // CLIHANDLER_H
