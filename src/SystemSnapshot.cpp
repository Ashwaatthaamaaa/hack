#include "../include/SystemSnapshot.h"
#include "../include/SortingModule.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <chrono>
#include <algorithm>

// Since nlohmann/json might not be available, I'll implement a simple JSON-like structure
std::string SnapshotData::toJson() const {
    std::stringstream ss;
    ss << "{\n";
    ss << "  \"timestamp\": \"" << timestamp << "\",\n";
    ss << "  \"totalSongs\": " << totalSongs << ",\n";
    ss << "  \"totalPlaybackHistory\": " << totalPlaybackHistory << ",\n";
    
    // Top longest songs
    ss << "  \"topLongestSongs\": [\n";
    for (size_t i = 0; i < topLongestSongs.size(); ++i) {
        const auto& song = topLongestSongs[i];
        ss << "    {\n";
        ss << "      \"title\": \"" << song.getTitle() << "\",\n";
        ss << "      \"artist\": \"" << song.getArtist() << "\",\n";
        ss << "      \"duration\": " << song.getDuration() << ",\n";
        ss << "      \"durationFormatted\": \"" << song.getDurationString() << "\"\n";
        ss << "    }";
        if (i < topLongestSongs.size() - 1) ss << ",";
        ss << "\n";
    }
    ss << "  ],\n";
    
    // Most recently played
    ss << "  \"mostRecentlyPlayed\": [\n";
    for (size_t i = 0; i < mostRecentlyPlayed.size(); ++i) {
        const auto& song = mostRecentlyPlayed[i];
        ss << "    {\n";
        ss << "      \"title\": \"" << song.getTitle() << "\",\n";
        ss << "      \"artist\": \"" << song.getArtist() << "\",\n";
        ss << "      \"duration\": " << song.getDuration() << "\n";
        ss << "    }";
        if (i < mostRecentlyPlayed.size() - 1) ss << ",";
        ss << "\n";
    }
    ss << "  ],\n";
    
    // Song count by rating
    ss << "  \"songCountByRating\": {\n";
    bool first = true;
    for (const auto& pair : songCountByRating) {
        if (!first) ss << ",\n";
        ss << "    \"" << pair.first << "\": " << pair.second;
        first = false;
    }
    ss << "\n  }\n";
    ss << "}";
    
    return ss.str();
}

std::string SnapshotData::toString() const {
    std::stringstream ss;
    ss << "=== PlayWise System Snapshot ===\n";
    ss << "Generated: " << timestamp << "\n\n";
    
    ss << "=== Library Statistics ===\n";
    ss << "Total Songs: " << totalSongs << "\n";
    ss << "Total Playback History: " << totalPlaybackHistory << "\n\n";
    
    ss << "=== Top " << topLongestSongs.size() << " Longest Songs ===\n";
    for (size_t i = 0; i < topLongestSongs.size(); ++i) {
        const auto& song = topLongestSongs[i];
        ss << (i + 1) << ". " << song.toString() << "\n";
    }
    ss << "\n";
    
    ss << "=== Most Recently Played (" << mostRecentlyPlayed.size() << " songs) ===\n";
    for (size_t i = 0; i < mostRecentlyPlayed.size(); ++i) {
        const auto& song = mostRecentlyPlayed[i];
        ss << (i + 1) << ". " << song.toString() << "\n";
    }
    ss << "\n";
    
    ss << "=== Song Count by Rating ===\n";
    for (const auto& pair : songCountByRating) {
        ss << "Rating " << pair.first << ": " << pair.second << " songs\n";
    }
    
    return ss.str();
}

SnapshotData SystemSnapshot::exportSnapshot(const SongLibrary& library, 
                                           const PlaybackHistory& history, 
                                           const SongRatingTree& ratingTree) {
    SnapshotData snapshot;
    
    // Get basic statistics
    snapshot.totalSongs = library.getSize();
    snapshot.totalPlaybackHistory = history.getSize();
    snapshot.timestamp = getCurrentTimestamp();
    
    // Get top longest songs
    snapshot.topLongestSongs = getTopLongestSongs(library, 5);
    
    // Get most recently played songs
    snapshot.mostRecentlyPlayed = getMostRecentlyPlayed(history, 10);
    
    // Get song count by rating
    snapshot.songCountByRating = getSongCountByRating(ratingTree);
    
    return snapshot;
}

std::vector<Song> SystemSnapshot::getTopLongestSongs(const SongLibrary& library, int count) {
    return library.getLongestSongs(count);
}

std::vector<Song> SystemSnapshot::getMostRecentlyPlayed(const PlaybackHistory& history, int count) {
    return history.getRecentSongs(count);
}

std::map<int, int> SystemSnapshot::getSongCountByRating(const SongRatingTree& ratingTree) {
    return ratingTree.getRatingCounts();
}

std::string SystemSnapshot::exportToJson(const SnapshotData& snapshot) {
    return snapshot.toJson();
}

std::string SystemSnapshot::exportToText(const SnapshotData& snapshot) {
    return snapshot.toString();
}

bool SystemSnapshot::exportToFile(const SnapshotData& snapshot, const std::string& filename, const std::string& format) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    if (format == "json") {
        file << exportToJson(snapshot);
    } else {
        file << exportToText(snapshot);
    }
    
    file.close();
    return true;
}

double SystemSnapshot::getAverageRating(const SongLibrary& library) {
    if (library.isEmpty()) {
        return 0.0;
    }
    
    int totalRating = 0;
    int ratedSongs = 0;
    
    for (const auto& pair : library) {
        const Song& song = pair.second;
        if (song.getRating() > 0) {
            totalRating += song.getRating();
            ratedSongs++;
        }
    }
    
    return ratedSongs > 0 ? static_cast<double>(totalRating) / ratedSongs : 0.0;
}

std::map<std::string, int> SystemSnapshot::getArtistStatistics(const SongLibrary& library) {
    std::map<std::string, int> artistCounts;
    
    for (const auto& pair : library) {
        const Song& song = pair.second;
        artistCounts[song.getArtist()]++;
    }
    
    return artistCounts;
}

std::string SystemSnapshot::getFormattedDuration(int totalSeconds) {
    int hours = totalSeconds / 3600;
    int minutes = (totalSeconds % 3600) / 60;
    int seconds = totalSeconds % 60;
    
    std::stringstream ss;
    if (hours > 0) {
        ss << hours << "h " << minutes << "m " << seconds << "s";
    } else if (minutes > 0) {
        ss << minutes << "m " << seconds << "s";
    } else {
        ss << seconds << "s";
    }
    
    return ss.str();
}

std::string SystemSnapshot::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}
