#ifndef SYSTEMSNAPSHOT_H
#define SYSTEMSNAPSHOT_H

#include "Song.h"
#include "SongLibrary.h"
#include "PlaybackHistory.h"
#include "SongRatingTree.h"
#include <vector>
#include <map>
#include <string>
struct SnapshotData {
    std::vector<Song> topLongestSongs;
    std::vector<Song> mostRecentlyPlayed;
    std::map<int, int> songCountByRating;
    
    // Additional statistics
    int totalSongs;
    int totalPlaybackHistory;
    std::string timestamp;
    
    // Convert to JSON-like string for serialization
    std::string toJson() const;
    std::string toString() const;
};

class SystemSnapshot {
public:
    // Generate a complete system snapshot
    static SnapshotData exportSnapshot(const SongLibrary& library, 
                                     const PlaybackHistory& history, 
                                     const SongRatingTree& ratingTree);
    
    // Individual snapshot components
    static std::vector<Song> getTopLongestSongs(const SongLibrary& library, int count = 5);
    static std::vector<Song> getMostRecentlyPlayed(const PlaybackHistory& history, int count = 10);
    static std::map<int, int> getSongCountByRating(const SongRatingTree& ratingTree);
    
    // Export to different formats
    static std::string exportToJson(const SnapshotData& snapshot);
    static std::string exportToText(const SnapshotData& snapshot);
    static bool exportToFile(const SnapshotData& snapshot, const std::string& filename, const std::string& format = "json");
    
    // Additional analytics
    static double getAverageRating(const SongLibrary& library);
    static std::map<std::string, int> getArtistStatistics(const SongLibrary& library);
    static std::string getFormattedDuration(int totalSeconds);

private:
    static std::string getCurrentTimestamp();
};

#endif // SYSTEMSNAPSHOT_H
