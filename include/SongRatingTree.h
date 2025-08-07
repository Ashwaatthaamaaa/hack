#ifndef SONGRATINGTREE_H
#define SONGRATINGTREE_H

#include "Song.h"
#include <memory>
#include <vector>
#include <map>

class RatingNode {
public:
    int rating;
    std::vector<Song> songs; // List of songs with this rating
    std::shared_ptr<RatingNode> left;
    std::shared_ptr<RatingNode> right;

    RatingNode(int rating) : rating(rating), left(nullptr), right(nullptr) {}
};

class SongRatingTree {
private:
    std::shared_ptr<RatingNode> root;

public:
    // Constructor
    SongRatingTree();
    
    // Destructor
    ~SongRatingTree() = default;

    // Core operations
    void insertSong(const Song& song, int rating);          // O(log n) average
    std::vector<Song> searchByRating(int rating) const;     // O(log n) average
    bool deleteSong(const std::string& songId, int rating); // O(log n + k)
    
    // Update operations
    bool updateSongRating(const std::string& songId, int oldRating, int newRating);
    
    // Utility methods
    void display() const;
    std::map<int, int> getRatingCounts() const; // For system snapshot
    void clear();
    
    // Tree operations
    int getHeight() const;
    int getTotalSongs() const;

private:
    // Helper methods
    std::shared_ptr<RatingNode> insertRating(std::shared_ptr<RatingNode> node, int rating);
    std::shared_ptr<RatingNode> findRating(std::shared_ptr<RatingNode> node, int rating) const;
    void inOrderTraversal(std::shared_ptr<RatingNode> node, std::map<int, int>& counts) const;
    void displayHelper(std::shared_ptr<RatingNode> node) const;
    int getHeightHelper(std::shared_ptr<RatingNode> node) const;
    int getTotalSongsHelper(std::shared_ptr<RatingNode> node) const;
    
    // Find and remove song from vector
    bool removeSongFromVector(std::vector<Song>& songs, const std::string& songId);
};

#endif // SONGRATINGTREE_H
