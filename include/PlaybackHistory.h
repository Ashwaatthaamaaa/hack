#ifndef PLAYBACKHISTORY_H
#define PLAYBACKHISTORY_H

#include "Song.h"
#include <stack>
#include <vector>

class PlaybackHistory {
private:
    std::stack<Song> history;
    static const int MAX_HISTORY_SIZE = 100; // Limit history size to prevent memory issues

public:
    // Constructor
    PlaybackHistory() = default;
    
    // Destructor
    ~PlaybackHistory() = default;

    // Core operations
    void push(const Song& song);     // O(1) - adds song to top of stack
    Song undoLastPlay();             // O(1) - pops and returns most recent song
    bool canUndo() const;            // Check if there's anything to undo
    
    // Utility methods
    int getSize() const { return static_cast<int>(history.size()); }
    bool isEmpty() const { return history.empty(); }
    void clear();
    void display() const;
    
    // Get recent history without popping (for snapshot)
    std::vector<Song> getRecentSongs(int count = 10) const;
    
    // Peek at top without removing
    const Song& peekTop() const;
};

#endif // PLAYBACKHISTORY_H
