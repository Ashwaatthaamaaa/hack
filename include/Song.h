#ifndef SONG_H
#define SONG_H

#include <string>
#include <chrono>
#include <functional>

class Song {
private:
    std::string id;
    std::string title;
    std::string artist;
    int duration; // in seconds
    int rating; // 1-5, default 0
    std::chrono::system_clock::time_point added_timestamp;

public:
    // Default constructor
    Song();
    
    // Constructor
    Song(const std::string& title, const std::string& artist, int duration);
    
    // Copy constructor
    Song(const Song& other);
    
    // Assignment operator
    Song& operator=(const Song& other);
    
    // Destructor
    ~Song() = default;

    // Getters
    const std::string& getId() const { return id; }
    const std::string& getTitle() const { return title; }
    const std::string& getArtist() const { return artist; }
    int getDuration() const { return duration; }
    int getRating() const { return rating; }
    const std::chrono::system_clock::time_point& getAddedTimestamp() const { return added_timestamp; }

    // Setters
    void setTitle(const std::string& title) { this->title = title; }
    void setArtist(const std::string& artist) { this->artist = artist; }
    void setDuration(int duration) { this->duration = duration; }
    void setRating(int rating);

    // Utility methods
    std::string toString() const;
    std::string getDurationString() const;

    // Comparison operators for sorting
    bool operator<(const Song& other) const;
    bool operator==(const Song& other) const;

private:
    // Generate unique ID based on title and artist
    std::string generateId(const std::string& title, const std::string& artist);
};

// Hash function for Song (for use with std::unordered_map)
struct SongHash {
    std::size_t operator()(const Song& song) const {
        return std::hash<std::string>{}(song.getId());
    }
};

#endif // SONG_H
