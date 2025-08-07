#include "../include/Song.h"
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>

Song::Song() : title(""), artist(""), duration(0), rating(0) {
    this->id = "";
    this->added_timestamp = std::chrono::system_clock::now();
}

Song::Song(const std::string& title, const std::string& artist, int duration)
    : title(title), artist(artist), duration(duration), rating(0) {
    this->id = generateId(title, artist);
    this->added_timestamp = std::chrono::system_clock::now();
}

Song::Song(const Song& other)
    : id(other.id), title(other.title), artist(other.artist), 
      duration(other.duration), rating(other.rating), 
      added_timestamp(other.added_timestamp) {}

Song& Song::operator=(const Song& other) {
    if (this != &other) {
        id = other.id;
        title = other.title;
        artist = other.artist;
        duration = other.duration;
        rating = other.rating;
        added_timestamp = other.added_timestamp;
    }
    return *this;
}

void Song::setRating(int rating) {
    if (rating >= 0 && rating <= 5) {
        this->rating = rating;
    }
}

std::string Song::toString() const {
    std::stringstream ss;
    ss << "[" << id << "] \"" << title << "\" by " << artist 
       << " (" << getDurationString() << ")";
    if (rating > 0) {
        ss << " - Rating: " << rating << "/5";
    }
    return ss.str();
}

std::string Song::getDurationString() const {
    int minutes = duration / 60;
    int seconds = duration % 60;
    std::stringstream ss;
    ss << minutes << ":" << std::setfill('0') << std::setw(2) << seconds;
    return ss.str();
}

bool Song::operator<(const Song& other) const {
    // Default comparison by title, then artist
    if (title != other.title) {
        return title < other.title;
    }
    return artist < other.artist;
}

bool Song::operator==(const Song& other) const {
    return id == other.id;
}

std::string Song::generateId(const std::string& title, const std::string& artist) {
    // Create a simple hash-like ID by combining title and artist
    std::string combined = title + "|" + artist;
    
    // Convert to lowercase and remove spaces for consistency
    std::string normalized;
    for (char c : combined) {
        if (std::isalnum(c)) {
            normalized += std::tolower(c);
        }
    }
    
    // Simple hash function
    std::hash<std::string> hasher;
    size_t hash = hasher(normalized);
    
    // Convert to hex string
    std::stringstream ss;
    ss << std::hex << hash;
    return ss.str();
}
