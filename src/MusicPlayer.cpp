#include "../include/MusicPlayer.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <chrono>

MusicPlayer::MusicPlayer() : currentSongIndex(-1), isPlaying(false), 
                             isMiniMode(false), miniModeCurrentIndex(-1) {
    // Create default "main" playlist
    playlists["main"] = PlaylistEngine();
    currentPlaylistName = "main";
}

// Song management
bool MusicPlayer::addSongToPlaylist(const std::string& title, const std::string& artist, int duration) {
    if (title.empty() || artist.empty() || duration <= 0) {
        return false;
    }
    
    Song newSong(title, artist, duration);
    return addSongToPlaylist(newSong);
}

bool MusicPlayer::addSongToPlaylist(const Song& song) {
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist) {
        return false;
    }
    
    // Add to current playlist
    currentPlaylist->addSong(song);
    
    // Sync to library and rating tree
    syncSongToLibrary(song);
    syncSongToRatingTree(song);
    
    // If this is the first song, set it as current
    if (currentPlaylist->getSize() == 1) {
        currentSongIndex = 0;
    }
    
    return true;
}

bool MusicPlayer::removeSongFromPlaylist(int index) {
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist || !isValidIndex(index)) {
        return false;
    }
    
    // Adjust current index if necessary
    if (index == currentSongIndex) {
        isPlaying = false;
        if (currentSongIndex >= currentPlaylist->getSize() - 1) {
            currentSongIndex = currentPlaylist->getSize() > 1 ? 0 : -1;
        }
    } else if (index < currentSongIndex) {
        currentSongIndex--;
    }
    
    return currentPlaylist->deleteSong(index);
}

bool MusicPlayer::moveSongInPlaylist(int fromIndex, int toIndex) {
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist || !isValidIndex(fromIndex) || toIndex < 0 || toIndex >= currentPlaylist->getSize()) {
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
    
    return currentPlaylist->moveSong(fromIndex, toIndex);
}

// Playback control
bool MusicPlayer::play() {
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist || currentPlaylist->isEmpty() || currentSongIndex < 0) {
        return false;
    }
    
    Song* currentSong = currentPlaylist->getSongAtIndex(currentSongIndex);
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
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist || currentPlaylist->isEmpty()) {
        return false;
    }
    
    currentSongIndex = (currentSongIndex + 1) % currentPlaylist->getSize();
    return play();
}

bool MusicPlayer::previous() {
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist || currentPlaylist->isEmpty()) {
        return false;
    }
    
    currentSongIndex = (currentSongIndex - 1 + currentPlaylist->getSize()) % currentPlaylist->getSize();
    return play();
}

bool MusicPlayer::stop() {
    isPlaying = false;
    currentSongIndex = -1;
    std::cout << "Playback stopped.\n";
    return true;
}

Song* MusicPlayer::getCurrentSong() {
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (currentPlaylist && currentSongIndex >= 0 && currentSongIndex < currentPlaylist->getSize()) {
        return currentPlaylist->getSongAtIndex(currentSongIndex);
    }
    return nullptr;
}

// Playlist operations
void MusicPlayer::reversePlaylist() {
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (currentPlaylist && currentPlaylist->getSize() > 1) {
        // Adjust current index for reversed playlist
        if (currentSongIndex >= 0) {
            currentSongIndex = currentPlaylist->getSize() - 1 - currentSongIndex;
        }
        currentPlaylist->reversePlaylist();
    }
}

void MusicPlayer::sortPlaylist(const std::string& criteria, const std::string& order) {
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist || currentPlaylist->isEmpty()) {
        return;
    }
    
    // Convert playlist to vector
    std::vector<Song> songs = currentPlaylist->toVector();
    
    // Determine sort order
    SortingModule::SortOrder sortOrder = (order == "desc" || order == "descending") ? 
        SortingModule::SortOrder::DESCENDING : SortingModule::SortOrder::ASCENDING;
    
    // Sort the vector
    SortingModule::mergeSort(songs, criteria, sortOrder);
    
    // Rebuild playlist
    Song* currentSong = getCurrentSong();
    currentPlaylist->fromVector(songs);
    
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
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist || currentPlaylist->getSize() <= 1) {
        return;
    }
    
    std::vector<Song> songs = currentPlaylist->toVector();
    
    // Use random device and mt19937 for better randomness
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(songs.begin(), songs.end(), g);
    
    // Rebuild playlist
    Song* currentSong = getCurrentSong();
    currentPlaylist->fromVector(songs);
    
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
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (currentPlaylist) {
        currentPlaylist->clear();
    }
    currentSongIndex = -1;
    isPlaying = false;
}

// Rating system
bool MusicPlayer::rateSong(int playlistIndex, int rating) {
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist || !isValidIndex(playlistIndex) || rating < 0 || rating > 5) {
        return false;
    }
    
    Song* song = currentPlaylist->getSongAtIndex(playlistIndex);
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
    std::cout << "=== Playlist: " << currentPlaylistName << " ===\n";
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (currentPlaylist) {
        currentPlaylist->display();
        if (currentSongIndex >= 0) {
            std::cout << "Currently selected: Song " << (currentSongIndex + 1) << "\n";
        }
    } else {
        std::cout << "No current playlist selected.\n";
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
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    return currentPlaylist && index >= 0 && index < currentPlaylist->getSize();
}

int MusicPlayer::getPlaylistSize() const {
    const PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    return currentPlaylist ? currentPlaylist->getSize() : 0;
}

std::string MusicPlayer::orderStringToEnum(const std::string& order) {
    std::string lowerOrder = order;
    std::transform(lowerOrder.begin(), lowerOrder.end(), lowerOrder.begin(), ::tolower);
    return lowerOrder;
}

// Multiple playlists helper methods
PlaylistEngine* MusicPlayer::getCurrentPlaylist() {
    auto it = playlists.find(currentPlaylistName);
    return (it != playlists.end()) ? &(it->second) : nullptr;
}

const PlaylistEngine* MusicPlayer::getCurrentPlaylist() const {
    auto it = playlists.find(currentPlaylistName);
    return (it != playlists.end()) ? &(it->second) : nullptr;
}

// Multiple playlists management
bool MusicPlayer::createPlaylist(const std::string& playlistName) {
    if (playlistName.empty() || playlists.find(playlistName) != playlists.end()) {
        return false; // Empty name or already exists
    }
    
    playlists[playlistName] = PlaylistEngine();
    return true;
}

bool MusicPlayer::switchToPlaylist(const std::string& playlistName) {
    if (playlists.find(playlistName) == playlists.end()) {
        return false; // Playlist doesn't exist
    }
    
    currentPlaylistName = playlistName;
    currentSongIndex = -1;
    isPlaying = false;
    return true;
}

bool MusicPlayer::deletePlaylist(const std::string& playlistName) {
    if (playlistName == "main" || playlists.find(playlistName) == playlists.end()) {
        return false; // Can't delete main playlist or playlist doesn't exist
    }
    
    // If deleting current playlist, switch to main
    if (currentPlaylistName == playlistName) {
        switchToPlaylist("main");
    }
    
    playlists.erase(playlistName);
    return true;
}

bool MusicPlayer::mergePlaylistsAlternate(const std::string& sourcePlaylist1, 
                                         const std::string& sourcePlaylist2, 
                                         const std::string& newPlaylistName) {
    // Check if source playlists exist
    auto it1 = playlists.find(sourcePlaylist1);
    auto it2 = playlists.find(sourcePlaylist2);
    
    if (it1 == playlists.end() || it2 == playlists.end()) {
        return false; // One or both source playlists don't exist
    }
    
    // Check if new playlist already exists
    if (playlists.find(newPlaylistName) != playlists.end()) {
        return false; // Target playlist already exists
    }
    
    // Create new playlist
    playlists[newPlaylistName] = PlaylistEngine();
    PlaylistEngine& newPlaylist = playlists[newPlaylistName];
    
    // Get head nodes of both source playlists
    auto node1 = it1->second.getHead();
    auto node2 = it2->second.getHead();
    
    // Interleave songs alternately
    bool useFirst = true;
    while (node1 || node2) {
        if (useFirst && node1) {
            newPlaylist.addSong(node1->song);
            node1 = node1->next;
        } else if (!useFirst && node2) {
            newPlaylist.addSong(node2->song);
            node2 = node2->next;
        } else if (node1) {
            // If we wanted to use second but it's exhausted, use first
            newPlaylist.addSong(node1->song);
            node1 = node1->next;
        } else if (node2) {
            // If we wanted to use first but it's exhausted, use second
            newPlaylist.addSong(node2->song);
            node2 = node2->next;
        }
        useFirst = !useFirst; // Alternate between playlists
    }
    
    return true;
}

std::vector<std::string> MusicPlayer::getPlaylistNames() const {
    std::vector<std::string> names;
    for (const auto& pair : playlists) {
        names.push_back(pair.first);
    }
    return names;
}

void MusicPlayer::displayAllPlaylists() const {
    std::cout << "\n=== All Playlists ===\n";
    for (const auto& pair : playlists) {
        std::cout << "- " << pair.first;
        if (pair.first == currentPlaylistName) {
            std::cout << " (current)";
        }
        std::cout << " [" << pair.second.getSize() << " songs]\n";
    }
    std::cout << "\n";
}

// Mini-player mode functions
bool MusicPlayer::enterMiniMode() {
    if (isMiniMode) {
        return false; // Already in mini mode
    }
    
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist || currentPlaylist->isEmpty()) {
        return false; // No playlist or empty playlist
    }
    
    isMiniMode = true;
    miniModeCurrentIndex = 0;
    
    // Clear queue and populate with first 5 songs
    while (!miniPlayerQueue.empty()) {
        miniPlayerQueue.pop();
    }
    
    populateMiniQueue();
    std::cout << "Entered mini-player mode. Memory-efficient 5-song buffer active.\n";
    displayMiniPlayerQueue();
    return true;
}

bool MusicPlayer::exitMiniMode() {
    if (!isMiniMode) {
        return false; // Not in mini mode
    }
    
    isMiniMode = false;
    miniModeCurrentIndex = -1;
    
    // Clear the mini queue
    while (!miniPlayerQueue.empty()) {
        miniPlayerQueue.pop();
    }
    
    std::cout << "Exited mini-player mode. Full playlist mode restored.\n";
    return true;
}

bool MusicPlayer::playNextInMiniMode() {
    if (!isMiniMode || miniPlayerQueue.empty()) {
        return false;
    }
    
    // Dequeue the front song (simulate playing it)
    Song playedSong = dequeueSongFromMini();
    
    // Add to history
    addToHistory(playedSong);
    std::cout << "Now playing: " << playedSong.toString() << "\n";
    
    // Enqueue next song from playlist to maintain 5-song buffer
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (currentPlaylist && miniModeCurrentIndex < currentPlaylist->getSize()) {
        Song* nextSong = currentPlaylist->getSongAtIndex(miniModeCurrentIndex);
        if (nextSong) {
            enqueueSongToMini(*nextSong);
            miniModeCurrentIndex++;
        }
    }
    
    // Display updated queue
    std::cout << "\nUpdated mini-player queue:\n";
    displayMiniPlayerQueue();
    
    return true;
}

void MusicPlayer::displayMiniPlayerQueue() const {
    if (!isMiniMode) {
        std::cout << "Not in mini-player mode.\n";
        return;
    }
    
    std::cout << "=== Mini-Player Queue (Next 5 Songs) ===\n";
    if (miniPlayerQueue.empty()) {
        std::cout << "Queue is empty.\n";
        return;
    }
    
    // Display queue contents (we need to copy to display without destroying)
    std::queue<Song> tempQueue = miniPlayerQueue;
    int index = 1;
    while (!tempQueue.empty()) {
        std::cout << index << ". " << tempQueue.front().toString() << "\n";
        tempQueue.pop();
        index++;
    }
    std::cout << "Total in queue: " << miniPlayerQueue.size() << "/5\n\n";
}

// Mini-player helper methods
void MusicPlayer::populateMiniQueue() {
    PlaylistEngine* currentPlaylist = getCurrentPlaylist();
    if (!currentPlaylist) return;
    
    // Fill queue with up to 5 songs starting from miniModeCurrentIndex
    for (size_t i = 0; i < MINI_QUEUE_SIZE && miniModeCurrentIndex < currentPlaylist->getSize(); i++) {
        Song* song = currentPlaylist->getSongAtIndex(miniModeCurrentIndex);
        if (song) {
            enqueueSongToMini(*song);
            miniModeCurrentIndex++;
        }
    }
}

void MusicPlayer::enqueueSongToMini(const Song& song) {
    if (miniPlayerQueue.size() < MINI_QUEUE_SIZE) {
        miniPlayerQueue.push(song);
    }
}

Song MusicPlayer::dequeueSongFromMini() {
    if (!miniPlayerQueue.empty()) {
        Song song = miniPlayerQueue.front();
        miniPlayerQueue.pop();
        return song;
    }
    return Song(); // Return default song if queue is empty
}
