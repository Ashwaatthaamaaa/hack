#include "../include/SongRatingTree.h"
#include <iostream>
#include <algorithm>

SongRatingTree::SongRatingTree() : root(nullptr) {}

void SongRatingTree::insertSong(const Song& song, int rating) {
    if (rating < 0 || rating > 5) {
        return; // Invalid rating
    }
    
    // First, ensure the rating node exists
    root = insertRating(root, rating);
    
    // Find the rating node and add the song to its list
    auto ratingNode = findRating(root, rating);
    if (ratingNode) {
        // Check if song already exists in this rating
        bool songExists = false;
        for (const auto& existingSong : ratingNode->songs) {
            if (existingSong.getId() == song.getId()) {
                songExists = true;
                break;
            }
        }
        
        if (!songExists) {
            ratingNode->songs.push_back(song);
        }
    }
}

std::vector<Song> SongRatingTree::searchByRating(int rating) const {
    if (rating < 0 || rating > 5) {
        return {}; // Invalid rating
    }
    
    auto ratingNode = findRating(root, rating);
    if (ratingNode) {
        return ratingNode->songs;
    }
    return {};
}

bool SongRatingTree::deleteSong(const std::string& songId, int rating) {
    if (rating < 0 || rating > 5) {
        return false; // Invalid rating
    }
    
    auto ratingNode = findRating(root, rating);
    if (ratingNode) {
        return removeSongFromVector(ratingNode->songs, songId);
    }
    return false;
}

bool SongRatingTree::updateSongRating(const std::string& songId, int oldRating, int newRating) {
    if (oldRating < 0 || oldRating > 5 || newRating < 0 || newRating > 5) {
        return false; // Invalid ratings
    }
    
    // Find the song in the old rating
    auto oldRatingNode = findRating(root, oldRating);
    if (!oldRatingNode) {
        return false; // Old rating node doesn't exist
    }
    
    Song songToMove;
    bool found = false;
    
    // Find and remove the song from old rating
    for (auto it = oldRatingNode->songs.begin(); it != oldRatingNode->songs.end(); ++it) {
        if (it->getId() == songId) {
            songToMove = *it;
            oldRatingNode->songs.erase(it);
            found = true;
            break;
        }
    }
    
    if (!found) {
        return false; // Song not found in old rating
    }
    
    // Update the song's rating and insert into new rating
    Song updatedSong = songToMove;
    updatedSong.setRating(newRating);
    insertSong(updatedSong, newRating);
    
    return true;
}

void SongRatingTree::display() const {
    std::cout << "=== Songs by Rating ===\n";
    if (!root) {
        std::cout << "No rated songs.\n";
        return;
    }
    
    displayHelper(root);
}

std::map<int, int> SongRatingTree::getRatingCounts() const {
    std::map<int, int> counts;
    inOrderTraversal(root, counts);
    return counts;
}

void SongRatingTree::clear() {
    root = nullptr;
}

int SongRatingTree::getHeight() const {
    return getHeightHelper(root);
}

int SongRatingTree::getTotalSongs() const {
    return getTotalSongsHelper(root);
}

// Private helper methods
std::shared_ptr<RatingNode> SongRatingTree::insertRating(std::shared_ptr<RatingNode> node, int rating) {
    if (!node) {
        return std::make_shared<RatingNode>(rating);
    }
    
    if (rating < node->rating) {
        node->left = insertRating(node->left, rating);
    } else if (rating > node->rating) {
        node->right = insertRating(node->right, rating);
    }
    // If rating equals node->rating, node already exists, just return it
    
    return node;
}

std::shared_ptr<RatingNode> SongRatingTree::findRating(std::shared_ptr<RatingNode> node, int rating) const {
    if (!node || node->rating == rating) {
        return node;
    }
    
    if (rating < node->rating) {
        return findRating(node->left, rating);
    }
    
    return findRating(node->right, rating);
}

void SongRatingTree::inOrderTraversal(std::shared_ptr<RatingNode> node, std::map<int, int>& counts) const {
    if (!node) {
        return;
    }
    
    inOrderTraversal(node->left, counts);
    counts[node->rating] = static_cast<int>(node->songs.size());
    inOrderTraversal(node->right, counts);
}

void SongRatingTree::displayHelper(std::shared_ptr<RatingNode> node) const {
    if (!node) {
        return;
    }
    
    displayHelper(node->left);
    
    std::cout << "Rating " << node->rating << " (" << node->songs.size() << " songs):\n";
    for (const auto& song : node->songs) {
        std::cout << "  - " << song.toString() << "\n";
    }
    std::cout << "\n";
    
    displayHelper(node->right);
}

int SongRatingTree::getHeightHelper(std::shared_ptr<RatingNode> node) const {
    if (!node) {
        return 0;
    }
    
    int leftHeight = getHeightHelper(node->left);
    int rightHeight = getHeightHelper(node->right);
    
    return 1 + std::max(leftHeight, rightHeight);
}

int SongRatingTree::getTotalSongsHelper(std::shared_ptr<RatingNode> node) const {
    if (!node) {
        return 0;
    }
    
    return static_cast<int>(node->songs.size()) + 
           getTotalSongsHelper(node->left) + 
           getTotalSongsHelper(node->right);
}

bool SongRatingTree::removeSongFromVector(std::vector<Song>& songs, const std::string& songId) {
    for (auto it = songs.begin(); it != songs.end(); ++it) {
        if (it->getId() == songId) {
            songs.erase(it);
            return true;
        }
    }
    return false;
}
