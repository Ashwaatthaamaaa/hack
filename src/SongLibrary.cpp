#include "../include/SongLibrary.h"
#include <iostream>
#include <algorithm>
#include <sstream>

void SongLibrary::addSong(const Song& song) {
    library[song.getId()] = song;
}

Song* SongLibrary::getSong(const std::string& songId) {
    auto it = library.find(songId);
    return (it != library.end()) ? &(it->second) : nullptr;
}

const Song* SongLibrary::getSong(const std::string& songId) const {
    auto it = library.find(songId);
    return (it != library.end()) ? &(it->second) : nullptr;
}

bool SongLibrary::removeSong(const std::string& songId) {
    auto it = library.find(songId);
    if (it != library.end()) {
        library.erase(it);
        return true;
    }
    return false;
}

void SongLibrary::syncUpdate(const Song& song) {
    // Update existing song or add if it doesn't exist
    library[song.getId()] = song;
}

bool SongLibrary::exists(const std::string& songId) const {
    return library.find(songId) != library.end();
}

std::vector<Song> SongLibrary::getAllSongs() const {
    std::vector<Song> songs;
    for (const auto& pair : library) {
        songs.push_back(pair.second);
    }
    return songs;
}

std::vector<Song> SongLibrary::searchByTitle(const std::string& title) const {
    std::vector<Song> results;
    std::string lowerTitle = title;
    std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
    
    for (const auto& pair : library) {
        std::string songTitle = pair.second.getTitle();
        std::transform(songTitle.begin(), songTitle.end(), songTitle.begin(), ::tolower);
        
        if (songTitle.find(lowerTitle) != std::string::npos) {
            results.push_back(pair.second);
        }
    }
    return results;
}

std::vector<Song> SongLibrary::searchByArtist(const std::string& artist) const {
    std::vector<Song> results;
    std::string lowerArtist = artist;
    std::transform(lowerArtist.begin(), lowerArtist.end(), lowerArtist.begin(), ::tolower);
    
    for (const auto& pair : library) {
        std::string songArtist = pair.second.getArtist();
        std::transform(songArtist.begin(), songArtist.end(), songArtist.begin(), ::tolower);
        
        if (songArtist.find(lowerArtist) != std::string::npos) {
            results.push_back(pair.second);
        }
    }
    return results;
}

std::vector<Song> SongLibrary::searchByKeyword(const std::string& keyword) const {
    std::vector<Song> results;
    std::string lowerKeyword = keyword;
    std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);
    
    for (const auto& pair : library) {
        const Song& song = pair.second;
        
        // Search in title
        std::string songTitle = song.getTitle();
        std::transform(songTitle.begin(), songTitle.end(), songTitle.begin(), ::tolower);
        
        // Search in artist
        std::string songArtist = song.getArtist();
        std::transform(songArtist.begin(), songArtist.end(), songArtist.begin(), ::tolower);
        
        if (songTitle.find(lowerKeyword) != std::string::npos || 
            songArtist.find(lowerKeyword) != std::string::npos) {
            results.push_back(song);
        }
    }
    return results;
}

void SongLibrary::clear() {
    library.clear();
}

void SongLibrary::display() const {
    std::cout << "=== Song Library ===\n";
    if (library.empty()) {
        std::cout << "Library is empty.\n";
        return;
    }
    
    // Convert to vector and sort for consistent display
    std::vector<Song> songs = getAllSongs();
    std::sort(songs.begin(), songs.end());
    
    for (const auto& song : songs) {
        std::cout << song.toString() << "\n";
    }
    std::cout << "Total songs in library: " << library.size() << "\n";
}

int SongLibrary::getTotalDuration() const {
    int totalDuration = 0;
    for (const auto& pair : library) {
        totalDuration += pair.second.getDuration();
    }
    return totalDuration;
}

std::vector<Song> SongLibrary::getLongestSongs(int count) const {
    std::vector<Song> songs = getAllSongs();
    
    // Sort by duration in descending order
    std::sort(songs.begin(), songs.end(), [](const Song& a, const Song& b) {
        return a.getDuration() > b.getDuration();
    });
    
    // Return top 'count' songs
    if (static_cast<int>(songs.size()) <= count) {
        return songs;
    }
    
    return std::vector<Song>(songs.begin(), songs.begin() + count);
}
