#include "../include/PlaybackHistory.h"
#include <iostream>
#include <stdexcept>

void PlaybackHistory::push(const Song& song) {
    // Limit history size to prevent unbounded memory growth
    if (history.size() >= MAX_HISTORY_SIZE) {
        // Create a temporary stack to hold elements while we remove the bottom one
        std::stack<Song> temp;
        
        // Move all but the bottom element to temp stack
        while (history.size() > 1) {
            temp.push(history.top());
            history.pop();
        }
        
        // Remove the bottom element
        if (!history.empty()) {
            history.pop();
        }
        
        // Move elements back
        while (!temp.empty()) {
            history.push(temp.top());
            temp.pop();
        }
    }
    
    history.push(song);
}

Song PlaybackHistory::undoLastPlay() {
    if (history.empty()) {
        throw std::runtime_error("No songs in playback history to undo");
    }
    
    Song lastPlayed = history.top();
    history.pop();
    return lastPlayed;
}

bool PlaybackHistory::canUndo() const {
    return !history.empty();
}

void PlaybackHistory::clear() {
    while (!history.empty()) {
        history.pop();
    }
}

void PlaybackHistory::display() const {
    std::cout << "=== Playback History ===\n";
    if (history.empty()) {
        std::cout << "No playback history.\n";
        return;
    }
    
    // Since we can't iterate through a stack directly, we need to copy it
    std::stack<Song> temp = history;
    std::vector<Song> songs;
    
    // Extract all songs
    while (!temp.empty()) {
        songs.push_back(temp.top());
        temp.pop();
    }
    
    // Display in reverse order (most recent first)
    std::cout << "Recent to oldest:\n";
    for (int i = 0; i < static_cast<int>(songs.size()); i++) {
        std::cout << (i + 1) << ". " << songs[i].toString() << "\n";
    }
    std::cout << "Total history entries: " << history.size() << "\n";
}

std::vector<Song> PlaybackHistory::getRecentSongs(int count) const {
    std::vector<Song> recentSongs;
    std::stack<Song> temp = history;
    
    // Get up to 'count' most recent songs
    int retrieved = 0;
    while (!temp.empty() && retrieved < count) {
        recentSongs.push_back(temp.top());
        temp.pop();
        retrieved++;
    }
    
    return recentSongs; // Already in most-recent-first order
}

const Song& PlaybackHistory::peekTop() const {
    if (history.empty()) {
        throw std::runtime_error("No songs in playback history");
    }
    return history.top();
}
