#include "../include/CLIHandler.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

CLIHandler::CLIHandler(MusicPlayer& player) : musicPlayer(player), running(false) {}

void CLIHandler::run() {
    running = true;
    displayWelcome();
    
    std::string input;
    while (running) {
        std::cout << "PlayWise> ";
        std::getline(std::cin, input);
        
        if (!input.empty()) {
            try {
                processCommand(input);
            } catch (const std::exception& e) {
                printError("Error: " + std::string(e.what()));
            }
        }
    }
}

bool CLIHandler::processCommand(const std::string& input) {
    std::vector<std::string> args = parseCommand(input);
    if (args.empty()) {
        return false;
    }
    
    std::string command = toLowerCase(args[0]);
    
    if (command == "add") {
        handleAdd(args);
    } else if (command == "remove" || command == "rm") {
        handleRemove(args);
    } else if (command == "move" || command == "mv") {
        handleMove(args);
    } else if (command == "play") {
        handlePlay(args);
    } else if (command == "pause") {
        handlePause();
    } else if (command == "stop") {
        handleStop();
    } else if (command == "next" || command == "n") {
        handleNext();
    } else if (command == "previous" || command == "prev" || command == "p") {
        handlePrevious();
    } else if (command == "rate") {
        handleRate(args);
    } else if (command == "search" || command == "find") {
        handleSearch(args);
    } else if (command == "sort") {
        handleSort(args);
    } else if (command == "shuffle") {
        handleShuffle();
    } else if (command == "reverse") {
        handleReverse();
    } else if (command == "undo") {
        handleUndo();
    } else if (command == "clear") {
        handleClear(args);
    } else if (command == "show" || command == "display") {
        handleShow(args);
    } else if (command == "snapshot") {
        handleSnapshot(args);
    } else if (command == "stats") {
        handleStats();
    } else if (command == "help" || command == "h") {
        handleHelp();
    } else if (command == "exit" || command == "quit" || command == "q") {
        handleExit();
    } else if (command == "create_playlist" || command == "create") {
        handleCreatePlaylist(args);
    } else if (command == "switch_playlist" || command == "switch") {
        handleSwitchPlaylist(args);
    } else if (command == "delete_playlist" || command == "delete") {
        handleDeletePlaylist(args);
    } else if (command == "merge") {
        handleMerge(args);
    } else if (command == "list_playlists" || command == "list") {
        handleListPlaylists();
    } else if (command == "mini_mode" || command == "mini") {
        handleMiniMode(args);
    } else if (command == "play_next") {
        // Check if we're in mini mode for this command
        if (musicPlayer.isMiniPlayerMode()) {
            handlePlayNext();
        } else {
            handleNext(); // Normal next behavior
        }
    } else {
        printError("Unknown command: " + command + ". Type 'help' for available commands.");
        return false;
    }
    
    return true;
}

void CLIHandler::displayHelp() {
    std::cout << "\n=== PlayWise Commands ===\n\n";
    
    std::cout << "Song Management:\n";
    std::cout << "  add <title> <artist> <duration>   - Add song to playlist\n";
    std::cout << "  remove <index>                    - Remove song at index\n";
    std::cout << "  move <from> <to>                  - Move song from index to index\n\n";
    
    std::cout << "Playback Control:\n";
    std::cout << "  play [index]                      - Play current song or song at index\n";
    std::cout << "  pause                             - Pause playback\n";
    std::cout << "  stop                              - Stop playback\n";
    std::cout << "  next (n)                          - Play next song\n";
    std::cout << "  previous (prev, p)                - Play previous song\n\n";
    
    std::cout << "Playlist Operations:\n";
    std::cout << "  sort <criteria> [order]           - Sort playlist (title/artist/duration/rating)\n";
    std::cout << "  shuffle                           - Shuffle playlist randomly\n";
    std::cout << "  reverse                           - Reverse playlist order\n\n";
    
    std::cout << "Rating & Search:\n";
    std::cout << "  rate <index> <rating>             - Rate song (1-5)\n";
    std::cout << "  search <type> <query>             - Search (title/artist/keyword)\n\n";
    
    std::cout << "Display & Info:\n";
    std::cout << "  show <what>                       - Show playlist/playlists/library/history/ratings/current/mini_queue\n";
    std::cout << "  stats                             - Display system statistics\n";
    std::cout << "  snapshot [filename] [format]      - Export system snapshot\n\n";
    
    std::cout << "Playlist Management:\n";
    std::cout << "  create_playlist <name>            - Create new playlist\n";
    std::cout << "  switch_playlist <name>            - Switch to playlist\n";
    std::cout << "  delete_playlist <name>            - Delete playlist (except main)\n";
    std::cout << "  merge <src1> <src2> <target>      - Merge two playlists alternately\n";
    std::cout << "  list_playlists                    - List all playlists\n\n";
    
    std::cout << "Mini-Player Mode:\n";
    std::cout << "  mini_mode <on|off>                - Toggle memory-efficient 5-song buffer\n";
    std::cout << "  play_next                         - Play next in mini mode (auto-detects mode)\n\n";
    
    std::cout << "History & Management:\n";
    std::cout << "  undo                              - Undo last play\n";
    std::cout << "  clear <what>                      - Clear playlist/history\n\n";
    
    std::cout << "System:\n";
    std::cout << "  help (h)                          - Show this help\n";
    std::cout << "  exit (quit, q)                    - Exit PlayWise\n\n";
    
    std::cout << "Examples:\n";
    std::cout << "  add \"Stairway to Heaven\" \"Led Zeppelin\" 482\n";
    std::cout << "  create_playlist rock_hits\n";
    std::cout << "  switch_playlist rock_hits\n";
    std::cout << "  merge main rock_hits mixed_playlist\n";
    std::cout << "  mini_mode on\n";
    std::cout << "  play_next\n";
    std::cout << "  rate 0 5\n";
    std::cout << "  sort duration desc\n";
    std::cout << "  search artist \"Beatles\"\n\n";
}

void CLIHandler::displayWelcome() {
    std::cout << "\n";
    std::cout << "╔═══════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                        PlayWise Music Engine                  ║\n";
    std::cout << "║                   Advanced Playlist Management               ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════════╝\n";
    std::cout << "\nWelcome to PlayWise! Type 'help' to see available commands.\n\n";
}

// Command parsing
std::vector<std::string> CLIHandler::parseCommand(const std::string& input) {
    std::vector<std::string> tokens;
    std::string trimmedInput = trim(input);
    
    size_t pos = 0;
    while (pos < trimmedInput.length()) {
        // Skip whitespace
        while (pos < trimmedInput.length() && std::isspace(trimmedInput[pos])) {
            pos++;
        }
        
        if (pos >= trimmedInput.length()) break;
        
        // Check for quoted strings
        if (trimmedInput[pos] == '"' || trimmedInput[pos] == '\'') {
            std::string quoted = extractQuotedString(trimmedInput, pos);
            if (!quoted.empty()) {
                tokens.push_back(quoted);
            }
        } else {
            // Regular token
            size_t start = pos;
            while (pos < trimmedInput.length() && !std::isspace(trimmedInput[pos])) {
                pos++;
            }
            tokens.push_back(trimmedInput.substr(start, pos - start));
        }
    }
    
    return tokens;
}

// Individual command handlers
void CLIHandler::handleAdd(const std::vector<std::string>& args) {
    if (args.size() != 4) {
        printError("Usage: add <title> <artist> <duration>");
        printError("Example: add \"Bohemian Rhapsody\" \"Queen\" 354");
        return;
    }
    
    std::string title = args[1];
    std::string artist = args[2];
    
    if (!isInteger(args[3])) {
        printError("Duration must be a number (in seconds)");
        return;
    }
    
    int duration = parseInteger(args[3]);
    if (duration <= 0) {
        printError("Duration must be positive");
        return;
    }
    
    if (musicPlayer.addSongToPlaylist(title, artist, duration)) {
        printSuccess("Added: \"" + title + "\" by " + artist + " (" + std::to_string(duration) + "s)");
    } else {
        printError("Failed to add song");
    }
}

void CLIHandler::handleRemove(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        printError("Usage: remove <index>");
        return;
    }
    
    if (!isInteger(args[1])) {
        printError("Index must be a number");
        return;
    }
    
    int index = parseInteger(args[1]) - 1; // Convert to 0-based
    if (musicPlayer.removeSongFromPlaylist(index)) {
        printSuccess("Removed song at position " + std::to_string(index + 1));
    } else {
        printError("Invalid index or failed to remove song");
    }
}

void CLIHandler::handleMove(const std::vector<std::string>& args) {
    if (args.size() != 3) {
        printError("Usage: move <from_index> <to_index>");
        return;
    }
    
    if (!isInteger(args[1]) || !isInteger(args[2])) {
        printError("Indices must be numbers");
        return;
    }
    
    int fromIndex = parseInteger(args[1]) - 1; // Convert to 0-based
    int toIndex = parseInteger(args[2]) - 1;
    
    if (musicPlayer.moveSongInPlaylist(fromIndex, toIndex)) {
        printSuccess("Moved song from position " + std::to_string(fromIndex + 1) + 
                    " to position " + std::to_string(toIndex + 1));
    } else {
        printError("Invalid indices or failed to move song");
    }
}

void CLIHandler::handlePlay(const std::vector<std::string>& args) {
    if (args.size() == 1) {
        // Play current song
        if (musicPlayer.play()) {
            printSuccess("Playback started");
        } else {
            printError("No song to play or playlist is empty");
        }
    } else if (args.size() == 2) {
        // Play specific song
        if (!isInteger(args[1])) {
            printError("Index must be a number");
            return;
        }
        
        int index = parseInteger(args[1]) - 1; // Convert to 0-based
        if (musicPlayer.play(index)) {
            printSuccess("Playing song at position " + std::to_string(index + 1));
        } else {
            printError("Invalid index or failed to play song");
        }
    } else {
        printError("Usage: play [index]");
    }
}

void CLIHandler::handlePause() {
    if (musicPlayer.pause()) {
        printSuccess("Playback paused");
    } else {
        printError("No song is currently playing");
    }
}

void CLIHandler::handleStop() {
    musicPlayer.stop();
    printSuccess("Playback stopped");
}

void CLIHandler::handleNext() {
    if (musicPlayer.next()) {
        printSuccess("Playing next song");
    } else {
        printError("No next song available or playlist is empty");
    }
}

void CLIHandler::handlePrevious() {
    if (musicPlayer.previous()) {
        printSuccess("Playing previous song");
    } else {
        printError("No previous song available or playlist is empty");
    }
}

void CLIHandler::handleRate(const std::vector<std::string>& args) {
    if (args.size() != 3) {
        printError("Usage: rate <index> <rating>");
        printError("Rating must be 1-5 (0 to remove rating)");
        return;
    }
    
    if (!isInteger(args[1]) || !isInteger(args[2])) {
        printError("Index and rating must be numbers");
        return;
    }
    
    int index = parseInteger(args[1]) - 1; // Convert to 0-based
    int rating = parseInteger(args[2]);
    
    if (rating < 0 || rating > 5) {
        printError("Rating must be between 0 and 5");
        return;
    }
    
    if (musicPlayer.rateSong(index, rating)) {
        if (rating == 0) {
            printSuccess("Removed rating for song at position " + std::to_string(index + 1));
        } else {
            printSuccess("Rated song at position " + std::to_string(index + 1) + 
                        " with " + std::to_string(rating) + " stars");
        }
    } else {
        printError("Invalid index or failed to rate song");
    }
}

void CLIHandler::handleSearch(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        printError("Usage: search <type> <query>");
        printError("Types: title, artist, keyword");
        return;
    }
    
    std::string type = toLowerCase(args[1]);
    std::string query = args[2];
    
    // Combine remaining args for multi-word queries
    for (size_t i = 3; i < args.size(); i++) {
        query += " " + args[i];
    }
    
    std::vector<Song> results;
    
    if (type == "title") {
        results = musicPlayer.searchByTitle(query);
    } else if (type == "artist") {
        results = musicPlayer.searchByArtist(query);
    } else if (type == "keyword") {
        results = musicPlayer.searchLibrary(query);
    } else {
        printError("Invalid search type. Use: title, artist, or keyword");
        return;
    }
    
    std::cout << "\nSearch results for " << type << " \"" << query << "\":\n";
    if (results.empty()) {
        std::cout << "No songs found.\n";
    } else {
        for (size_t i = 0; i < results.size(); i++) {
            std::cout << (i + 1) << ". " << results[i].toString() << "\n";
        }
        std::cout << "Found " << results.size() << " song(s).\n";
    }
    std::cout << "\n";
}

void CLIHandler::handleSort(const std::vector<std::string>& args) {
    if (args.size() < 2 || args.size() > 3) {
        printError("Usage: sort <criteria> [order]");
        printError("Criteria: title, artist, duration, rating");
        printError("Order: asc (default), desc");
        return;
    }
    
    std::string criteria = toLowerCase(args[1]);
    std::string order = args.size() > 2 ? toLowerCase(args[2]) : "asc";
    
    if (criteria != "title" && criteria != "artist" && criteria != "duration" && criteria != "rating") {
        printError("Invalid criteria. Use: title, artist, duration, or rating");
        return;
    }
    
    if (order != "asc" && order != "desc") {
        printError("Invalid order. Use: asc or desc");
        return;
    }
    
    musicPlayer.sortPlaylist(criteria, order);
    printSuccess("Playlist sorted by " + criteria + " (" + order + "ending)");
}

void CLIHandler::handleShuffle() {
    musicPlayer.shufflePlaylist();
    printSuccess("Playlist shuffled randomly");
}

void CLIHandler::handleReverse() {
    musicPlayer.reversePlaylist();
    printSuccess("Playlist order reversed");
}

void CLIHandler::handleUndo() {
    try {
        Song undonePlayback = musicPlayer.undoLastPlay();
        printSuccess("Undid last playback: " + undonePlayback.toString());
    } catch (const std::exception& e) {
        printError("Cannot undo: " + std::string(e.what()));
    }
}

void CLIHandler::handleClear(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        printError("Usage: clear <what>");
        printError("Options: playlist, history");
        return;
    }
    
    std::string what = toLowerCase(args[1]);
    
    if (what == "playlist") {
        musicPlayer.clearPlaylist();
        printSuccess("Playlist cleared");
    } else if (what == "history") {
        musicPlayer.clearHistory();
        printSuccess("Playback history cleared");
    } else {
        printError("Invalid option. Use: playlist or history");
    }
}

void CLIHandler::handleShow(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        printError("Usage: show <what>");
        printError("Options: playlist, playlists, library, history, ratings, current, mini_queue");
        return;
    }
    
    std::string what = toLowerCase(args[1]);
    
    if (what == "playlist") {
        musicPlayer.displayPlaylist();
    } else if (what == "playlists") {
        musicPlayer.displayAllPlaylists();
    } else if (what == "library") {
        musicPlayer.displayLibrary();
    } else if (what == "history") {
        musicPlayer.displayHistory();
    } else if (what == "ratings") {
        musicPlayer.displayRatings();
    } else if (what == "current") {
        musicPlayer.displayCurrentSong();
    } else if (what == "mini_queue") {
        musicPlayer.displayMiniPlayerQueue();
    } else {
        printError("Invalid option. Use: playlist, playlists, library, history, ratings, current, or mini_queue");
    }
}

void CLIHandler::handleSnapshot(const std::vector<std::string>& args) {
    if (args.size() == 1) {
        // Display snapshot to console
        musicPlayer.displaySystemStats();
    } else if (args.size() >= 2) {
        std::string filename = args[1];
        std::string format = args.size() > 2 ? toLowerCase(args[2]) : "json";
        
        if (format != "json" && format != "text") {
            printError("Invalid format. Use: json or text");
            return;
        }
        
        if (musicPlayer.exportSnapshot(filename, format)) {
            printSuccess("Snapshot exported to " + filename + " (" + format + " format)");
        } else {
            printError("Failed to export snapshot");
        }
    }
}

void CLIHandler::handleStats() {
    musicPlayer.displaySystemStats();
}

void CLIHandler::handleHelp() {
    displayHelp();
}

void CLIHandler::handleExit() {
    std::cout << "Thanks for using PlayWise! Goodbye!\n";
    running = false;
}

// Utility methods
std::string CLIHandler::toLowerCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

std::string CLIHandler::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

bool CLIHandler::isInteger(const std::string& str) {
    if (str.empty()) return false;
    
    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') start = 1;
    
    for (size_t i = start; i < str.length(); i++) {
        if (!std::isdigit(str[i])) return false;
    }
    
    return true;
}

int CLIHandler::parseInteger(const std::string& str) {
    return std::stoi(str);
}

void CLIHandler::printError(const std::string& message) {
    std::cout << "Error: " << message << "\n";
}

void CLIHandler::printSuccess(const std::string& message) {
    std::cout << "✓ " << message << "\n";
}

std::string CLIHandler::extractQuotedString(const std::string& input, size_t& pos) {
    char quote = input[pos];
    pos++; // Skip opening quote
    
    std::string result;
    while (pos < input.length() && input[pos] != quote) {
        if (input[pos] == '\\' && pos + 1 < input.length()) {
            // Handle escape sequences
            pos++; // Skip backslash
            result += input[pos];
        } else {
            result += input[pos];
        }
        pos++;
    }
    
    if (pos < input.length()) {
        pos++; // Skip closing quote
    }
    
    return result;
}

// New playlist management command handlers
void CLIHandler::handleCreatePlaylist(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        printError("Usage: create_playlist <name>");
        printError("Example: create_playlist rock_favorites");
        return;
    }
    
    std::string playlistName = args[1];
    if (musicPlayer.createPlaylist(playlistName)) {
        printSuccess("Created playlist: " + playlistName);
    } else {
        printError("Failed to create playlist. It may already exist or have an invalid name.");
    }
}

void CLIHandler::handleSwitchPlaylist(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        printError("Usage: switch_playlist <name>");
        printError("Example: switch_playlist rock_favorites");
        return;
    }
    
    std::string playlistName = args[1];
    if (musicPlayer.switchToPlaylist(playlistName)) {
        printSuccess("Switched to playlist: " + playlistName);
    } else {
        printError("Failed to switch playlist. It may not exist.");
    }
}

void CLIHandler::handleDeletePlaylist(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        printError("Usage: delete_playlist <name>");
        printError("Example: delete_playlist old_favorites");
        printError("Note: Cannot delete the 'main' playlist");
        return;
    }
    
    std::string playlistName = args[1];
    if (playlistName == "main") {
        printError("Cannot delete the 'main' playlist.");
        return;
    }
    
    if (musicPlayer.deletePlaylist(playlistName)) {
        printSuccess("Deleted playlist: " + playlistName);
    } else {
        printError("Failed to delete playlist. It may not exist or be the main playlist.");
    }
}

void CLIHandler::handleMerge(const std::vector<std::string>& args) {
    if (args.size() != 4) {
        printError("Usage: merge <source_playlist_1> <source_playlist_2> <new_playlist_name>");
        printError("Example: merge rock_hits pop_favorites mixed_playlist");
        return;
    }
    
    std::string source1 = args[1];
    std::string source2 = args[2];
    std::string target = args[3];
    
    if (musicPlayer.mergePlaylistsAlternate(source1, source2, target)) {
        printSuccess("Successfully merged '" + source1 + "' and '" + source2 + "' into '" + target + "'");
        printSuccess("Songs have been interleaved alternately");
    } else {
        printError("Failed to merge playlists. Check that source playlists exist and target doesn't exist.");
    }
}

void CLIHandler::handleListPlaylists() {
    musicPlayer.displayAllPlaylists();
}

// New mini-player mode command handlers
void CLIHandler::handleMiniMode(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        printError("Usage: mini_mode <on|off>");
        printError("Example: mini_mode on");
        return;
    }
    
    std::string mode = toLowerCase(args[1]);
    
    if (mode == "on") {
        if (musicPlayer.enterMiniMode()) {
            printSuccess("Mini-player mode enabled");
        } else {
            printError("Failed to enter mini-player mode. Ensure current playlist has songs.");
        }
    } else if (mode == "off") {
        if (musicPlayer.exitMiniMode()) {
            printSuccess("Mini-player mode disabled");
        } else {
            printError("Not currently in mini-player mode.");
        }
    } else {
        printError("Invalid option. Use 'on' or 'off'");
    }
}

void CLIHandler::handlePlayNext() {
    if (musicPlayer.playNextInMiniMode()) {
        printSuccess("Played next song in mini-player mode");
    } else {
        printError("Failed to play next song. Ensure you're in mini-player mode with songs available.");
    }
}
