#include "../include/MusicPlayer.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <chrono>

MusicPlayer::MusicPlayer() : currentSongIndex(-1), isPlaying(false) {}

// Song management
bool MusicPlayer::addSongToPlaylist(const std::string& title, const std::string& artist, int duration) {
    if (title.empty() || artist.empty() || duration <= 0) {
        return false;
    }
    
    Song newSong(title, artist, duration);
    return addSongToPlaylist(newSong);
}

bool MusicPlayer::addSongToPlaylist(const Song& song) {
    // Add to playlist
    playlist.addSong(song);
    
    // Sync to library and rating tree
    syncSongToLibrary(song);
    syncSongToRatingTree(song);
    
    // If this is the first song, set it as current
    if (playlist.getSize() == 1) {
        currentSongIndex = 0;
    }
    
    return true;
}

bool MusicPlayer::removeSongFromPlaylist(int index) {
    if (!isValidIndex(index)) {
        return false;
    }
    
    // Adjust current index if necessary
    if (index == currentSongIndex) {
        isPlaying = false;
        if (currentSongIndex >= playlist.getSize() - 1) {
            currentSongIndex = playlist.getSize() > 1 ? 0 : -1;
        }
    } else if (index < currentSongIndex) {
        currentSongIndex--;
    }
    
    return playlist.deleteSong(index);
}

bool MusicPlayer::moveSongInPlaylist(int fromIndex, int toIndex) {
    if (!isValidIndex(fromIndex) || toIndex < 0 || toIndex >= playlist.getSize()) {
        return false;
    }
    
    // Update current index if the current song is being moved
    if (fromIndex == currentSongIndex) {
        currentSongIndex = toIndex;
    } else if (fromIndex < currentSongIndex && toIndex >= currentSongIndex) {
        currentSongIndex--;
    } else if (fromIndex > currentSongIndex && toIndex <= currentSongIndex) {
        currentSongIndex++;
    }
    
    return playlist.moveSong(fromIndex, toIndex);
}

// Playback control
bool MusicPlayer::play() {
    if (playlist.isEmpty() || currentSongIndex < 0) {
        return false;
    }
    
    Song* currentSong = playlist.getSongAtIndex(currentSongIndex);
    if (currentSong) {
        isPlaying = true;
        addToHistory(*currentSong);
        std::cout << "Now playing: " << currentSong->toString() << "\n";
        return true;
    }
    return false;
}

bool MusicPlayer::play(int index) {
    if (!isValidIndex(index)) {
        return false;
    }
    
    currentSongIndex = index;
    return play();
}

bool MusicPlayer::pause() {
    if (isPlaying) {
        isPlaying = false;
        std::cout << "Playback paused.\n";
        return true;
    }
    return false;
}

bool MusicPlayer::next() {
    if (playlist.isEmpty()) {
        return false;
    }
    
    currentSongIndex = (currentSongIndex + 1) % playlist.getSize();
    return play();
}

bool MusicPlayer::previous() {
    if (playlist.isEmpty()) {
        return false;
    }
    
    currentSongIndex = (currentSongIndex - 1 + playlist.getSize()) % playlist.getSize();
    return play();
}

bool MusicPlayer::stop() {
    isPlaying = false;
    currentSongIndex = -1;
    std::cout << "Playback stopped.\n";
    return true;
}

Song* MusicPlayer::getCurrentSong() {
    if (currentSongIndex >= 0 && currentSongIndex < playlist.getSize()) {
        return playlist.getSongAtIndex(currentSongIndex);
    }
    return nullptr;
}

// Playlist operations
void MusicPlayer::reversePlaylist() {
    if (playlist.getSize() > 1) {
        // Adjust current index for reversed playlist
        if (currentSongIndex >= 0) {
            currentSongIndex = playlist.getSize() - 1 - currentSongIndex;
        }
        playlist.reversePlaylist();
    }
}

void MusicPlayer::sortPlaylist(const std::string& criteria, const std::string& order) {
    if (playlist.isEmpty()) {
        return;
    }
    
    // Convert playlist to vector
    std::vector<Song> songs = playlist.toVector();
    
    // Determine sort order
    SortingModule::SortOrder sortOrder = (order == "desc" || order == "descending") ? 
        SortingModule::SortOrder::DESCENDING : SortingModule::SortOrder::ASCENDING;
    
    // Sort the vector
    SortingModule::mergeSort(songs, criteria, sortOrder);
    
    // Rebuild playlist
    Song* currentSong = getCurrentSong();
    playlist.fromVector(songs);
    
    // Find new index of currently playing song
    if (currentSong) {
        for (int i = 0; i < static_cast<int>(songs.size()); i++) {
            if (songs[i].getId() == currentSong->getId()) {
                currentSongIndex = i;
                break;
            }
        }
    }
}

void MusicPlayer::shufflePlaylist() {
    if (playlist.getSize() <= 1) {
        return;
    }
    
    std::vector<Song> songs = playlist.toVector();
    
    // Use random device and mt19937 for better randomness
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(songs.begin(), songs.end(), g);
    
    // Rebuild playlist
    Song* currentSong = getCurrentSong();
    playlist.fromVector(songs);
    
    // Find new index of currently playing song
    if (currentSong) {
        for (int i = 0; i < static_cast<int>(songs.size()); i++) {
            if (songs[i].getId() == currentSong->getId()) {
                currentSongIndex = i;
                break;
            }
        }
    }
}

void MusicPlayer::clearPlaylist() {
    playlist.clear();
    currentSongIndex = -1;
    isPlaying = false;
}

// Rating system
bool MusicPlayer::rateSong(int playlistIndex, int rating) {
    if (!isValidIndex(playlistIndex) || rating < 0 || rating > 5) {
        return false;
    }
    
    Song* song = playlist.getSongAtIndex(playlistIndex);
    if (song) {
        // Remove from old rating if it had one
        if (song->getRating() > 0) {
            ratingTree.deleteSong(song->getId(), song->getRating());
        }
        
        // Update song rating
        song->setRating(rating);
        
        // Sync updates
        syncSongToLibrary(*song);
        syncSongToRatingTree(*song);
        
        return true;
    }
    return false;
}

bool MusicPlayer::rateSong(const std::string& songId, int rating) {
    if (rating < 0 || rating > 5) {
        return false;
    }
    
    Song* song = library.getSong(songId);
    if (song) {
        // Remove from old rating if it had one
        if (song->getRating() > 0) {
            ratingTree.deleteSong(songId, song->getRating());
        }
        
        // Update song rating
        song->setRating(rating);
        
        // Sync to rating tree
        syncSongToRatingTree(*song);
        
        return true;
    }
    return false;
}

std::vector<Song> MusicPlayer::getSongsByRating(int rating) {
    return ratingTree.searchByRating(rating);
}

// Search and filter
std::vector<Song> MusicPlayer::searchByTitle(const std::string& title) {
    return library.searchByTitle(title);
}

std::vector<Song> MusicPlayer::searchByArtist(const std::string& artist) {
    return library.searchByArtist(artist);
}

std::vector<Song> MusicPlayer::searchLibrary(const std::string& keyword) {
    return library.searchByKeyword(keyword);
}

// History operations
Song MusicPlayer::undoLastPlay() {
    if (!history.canUndo()) {
        throw std::runtime_error("No songs to undo");
    }
    
    Song lastPlayed = history.undoLastPlay();
    
    // Optionally play the undone song again
    std::cout << "Undid last play: " << lastPlayed.toString() << "\n";
    
    return lastPlayed;
}

bool MusicPlayer::canUndo() {
    return history.canUndo();
}

void MusicPlayer::clearHistory() {
    history.clear();
}

// Display operations
void MusicPlayer::displayPlaylist() {
    std::cout << "\n";
    playlist.display();
    if (currentSongIndex >= 0) {
        std::cout << "Currently selected: Song " << (currentSongIndex + 1) << "\n";
    }
    std::cout << "\n";
}

void MusicPlayer::displayLibrary() {
    std::cout << "\n";
    library.display();
    std::cout << "\n";
}

void MusicPlayer::displayHistory() {
    std::cout << "\n";
    history.display();
    std::cout << "\n";
}

void MusicPlayer::displayRatings() {
    std::cout << "\n";
    ratingTree.display();
    std::cout << "\n";
}

void MusicPlayer::displayCurrentSong() {
    Song* current = getCurrentSong();
    if (current) {
        std::cout << "Current song: " << current->toString();
        std::cout << " [" << (isPlaying ? "Playing" : "Paused") << "]\n";
    } else {
        std::cout << "No song currently selected.\n";
    }
}

// System operations
SnapshotData MusicPlayer::generateSnapshot() {
    return SystemSnapshot::exportSnapshot(library, history, ratingTree);
}

bool MusicPlayer::exportSnapshot(const std::string& filename, const std::string& format) {
    SnapshotData snapshot = generateSnapshot();
    return SystemSnapshot::exportToFile(snapshot, filename, format);
}

void MusicPlayer::displaySystemStats() {
    SnapshotData snapshot = generateSnapshot();
    std::cout << snapshot.toString();
}

// Private helper methods
void MusicPlayer::addToHistory(const Song& song) {
    history.push(song);
}

void MusicPlayer::syncSongToLibrary(const Song& song) {
    library.syncUpdate(song);
}

void MusicPlayer::syncSongToRatingTree(const Song& song) {
    if (song.getRating() > 0) {
        ratingTree.insertSong(song, song.getRating());
    }
}

bool MusicPlayer::isValidIndex(int index) {
    return index >= 0 && index < playlist.getSize();
}

std::string MusicPlayer::orderStringToEnum(const std::string& order) {
    std::string lowerOrder = order;
    std::transform(lowerOrder.begin(), lowerOrder.end(), lowerOrder.begin(), ::tolower);
    return lowerOrder;
}
