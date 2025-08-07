#ifndef PLAYLISTENGINE_H
#define PLAYLISTENGINE_H

#include "Song.h"
#include <memory>
#include <vector>

class PlaylistNode {
public:
    Song song;
    std::shared_ptr<PlaylistNode> next;
    std::shared_ptr<PlaylistNode> prev;

    PlaylistNode(const Song& song) : song(song), next(nullptr), prev(nullptr) {}
};

class PlaylistEngine {
private:
    std::shared_ptr<PlaylistNode> head;
    std::shared_ptr<PlaylistNode> tail;
    int size;

public:
    // Constructor
    PlaylistEngine();
    
    // Destructor
    ~PlaylistEngine() = default;

    // Core operations
    void addSong(const Song& song);  // O(1) - adds to end
    bool deleteSong(int index);      // O(n) - requires traversal
    bool moveSong(int fromIndex, int toIndex);  // O(n)
    void reversePlaylist();          // O(n)
    Song* getSongAtIndex(int index); // O(n)
    
    // Utility methods
    int getSize() const { return size; }
    bool isEmpty() const { return size == 0; }
    void clear();
    void display() const;
    
    // Iterator-like access
    std::shared_ptr<PlaylistNode> getHead() const { return head; }
    std::shared_ptr<PlaylistNode> getTail() const { return tail; }
    
    // Convert to vector for sorting operations
    std::vector<Song> toVector() const;
    void fromVector(const std::vector<Song>& songs);

private:
    // Helper methods
    std::shared_ptr<PlaylistNode> getNodeAtIndex(int index);
    void removeNode(std::shared_ptr<PlaylistNode> node);
    void insertAfter(std::shared_ptr<PlaylistNode> node, const Song& song);
    void insertBefore(std::shared_ptr<PlaylistNode> node, const Song& song);
};

#endif // PLAYLISTENGINE_H
