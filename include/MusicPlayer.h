#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include "Song.h"
#include "PlaylistEngine.h"
#include "PlaybackHistory.h"
#include "SongRatingTree.h"
#include "SongLibrary.h"
#include "SortingModule.h"
#include "SystemSnapshot.h"
#include <string>
#include <vector>

class MusicPlayer {
private:
    PlaylistEngine playlist;
    PlaybackHistory history;
    SongRatingTree ratingTree;
    SongLibrary library;
    int currentSongIndex;
    bool isPlaying;

public:
    // Constructor
    MusicPlayer();
    
    // Destructor
    ~MusicPlayer() = default;

    // Song management
    bool addSongToPlaylist(const std::string& title, const std::string& artist, int duration);
    bool addSongToPlaylist(const Song& song);
    bool removeSongFromPlaylist(int index);
    bool moveSongInPlaylist(int fromIndex, int toIndex);
    
    // Playback control
    bool play(); // Play current song
    bool play(int index); // Play song at specific index
    bool pause();
    bool next();
    bool previous();
    bool stop();
    Song* getCurrentSong();
    
    // Playlist operations
    void reversePlaylist();
    void sortPlaylist(const std::string& criteria, const std::string& order = "asc");
    void shufflePlaylist();
    void clearPlaylist();
    
    // Rating system
    bool rateSong(int playlistIndex, int rating);
    bool rateSong(const std::string& songId, int rating);
    std::vector<Song> getSongsByRating(int rating);
    
    // Search and filter
    std::vector<Song> searchByTitle(const std::string& title);
    std::vector<Song> searchByArtist(const std::string& artist);
    std::vector<Song> searchLibrary(const std::string& keyword);
    
    // History operations
    Song undoLastPlay();
    bool canUndo();
    void clearHistory();
    
    // Display operations
    void displayPlaylist();
    void displayLibrary();
    void displayHistory();
    void displayRatings();
    void displayCurrentSong();
    
    // System operations
    SnapshotData generateSnapshot();
    bool exportSnapshot(const std::string& filename, const std::string& format = "json");
    void displaySystemStats();
    
    // Status getters
    bool getIsPlaying() const { return isPlaying; }
    int getCurrentIndex() const { return currentSongIndex; }
    int getPlaylistSize() const { return playlist.getSize(); }
    int getLibrarySize() const { return library.getSize(); }
    int getHistorySize() const { return history.getSize(); }

private:
    // Helper methods
    void addToHistory(const Song& song);
    void syncSongToLibrary(const Song& song);
    void syncSongToRatingTree(const Song& song);
    bool isValidIndex(int index);
    std::string orderStringToEnum(const std::string& order);
};

#endif // MUSICPLAYER_H
