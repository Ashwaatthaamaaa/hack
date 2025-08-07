#ifndef SONGLIBRARY_H
#define SONGLIBRARY_H

#include "Song.h"
#include <unordered_map>
#include <vector>
#include <functional>

class SongLibrary {
private:
    std::unordered_map<std::string, Song> library; // songId -> Song

public:
    // Constructor
    SongLibrary() = default;
    
    // Destructor
    ~SongLibrary() = default;

    // Core operations
    void addSong(const Song& song);                    // O(1) average
    Song* getSong(const std::string& songId);         // O(1) average
    const Song* getSong(const std::string& songId) const; // O(1) average
    bool removeSong(const std::string& songId);       // O(1) average
    void syncUpdate(const Song& song);                // O(1) average - updates existing song
    
    // Query operations
    bool exists(const std::string& songId) const;     // O(1) average
    std::vector<Song> getAllSongs() const;            // O(n)
    std::vector<Song> searchByTitle(const std::string& title) const;    // O(n)
    std::vector<Song> searchByArtist(const std::string& artist) const;  // O(n)
    std::vector<Song> searchByKeyword(const std::string& keyword) const; // O(n)
    
    // Utility methods
    int getSize() const { return static_cast<int>(library.size()); }
    bool isEmpty() const { return library.empty(); }
    void clear();
    void display() const;
    
    // Statistics
    int getTotalDuration() const; // Total duration of all songs in seconds
    std::vector<Song> getLongestSongs(int count = 5) const;
    
    // Iterator support for range-based loops
    auto begin() { return library.begin(); }
    auto end() { return library.end(); }
    auto begin() const { return library.begin(); }
    auto end() const { return library.end(); }
};

#endif // SONGLIBRARY_H
