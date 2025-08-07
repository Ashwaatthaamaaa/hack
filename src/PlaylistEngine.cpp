#include "../include/PlaylistEngine.h"
#include <iostream>
#include <stdexcept>

PlaylistEngine::PlaylistEngine() : head(nullptr), tail(nullptr), size(0) {}

void PlaylistEngine::addSong(const Song& song) {
    auto newNode = std::make_shared<PlaylistNode>(song);
    
    if (isEmpty()) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    size++;
}

bool PlaylistEngine::deleteSong(int index) {
    if (index < 0 || index >= size) {
        return false;
    }
    
    auto nodeToDelete = getNodeAtIndex(index);
    if (nodeToDelete) {
        removeNode(nodeToDelete);
        return true;
    }
    return false;
}

bool PlaylistEngine::moveSong(int fromIndex, int toIndex) {
    if (fromIndex < 0 || fromIndex >= size || toIndex < 0 || toIndex >= size || fromIndex == toIndex) {
        return false;
    }
    
    // Get the node to move
    auto nodeToMove = getNodeAtIndex(fromIndex);
    if (!nodeToMove) return false;
    
    // Store the song data
    Song songToMove = nodeToMove->song;
    
    // Remove the node from its current position
    removeNode(nodeToMove);
    
    // Insert at new position
    if (toIndex == 0) {
        // Insert at beginning
        auto newNode = std::make_shared<PlaylistNode>(songToMove);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
    } else if (toIndex == size) {
        // Insert at end
        addSong(songToMove);
    } else {
        // Insert in middle
        auto targetNode = getNodeAtIndex(toIndex);
        if (targetNode) {
            insertBefore(targetNode, songToMove);
        }
    }
    
    return true;
}

void PlaylistEngine::reversePlaylist() {
    if (size <= 1) return;
    
    auto current = head;
    std::shared_ptr<PlaylistNode> temp = nullptr;
    
    // Swap next and prev for all nodes
    while (current) {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev; // Move to next node (which is now prev due to swap)
    }
    
    // Swap head and tail
    if (temp) {
        head = temp->prev; // temp->prev is the old tail
    }
    std::swap(head, tail);
}

Song* PlaylistEngine::getSongAtIndex(int index) {
    if (index < 0 || index >= size) {
        return nullptr;
    }
    
    auto node = getNodeAtIndex(index);
    return node ? &(node->song) : nullptr;
}

void PlaylistEngine::clear() {
    head = nullptr;
    tail = nullptr;
    size = 0;
}

void PlaylistEngine::display() const {
    std::cout << "=== Current Playlist ===\n";
    if (isEmpty()) {
        std::cout << "Playlist is empty.\n";
        return;
    }
    
    auto current = head;
    int index = 1;
    while (current) {
        std::cout << index << ". " << current->song.toString() << "\n";
        current = current->next;
        index++;
    }
    std::cout << "Total songs: " << size << "\n";
}

std::vector<Song> PlaylistEngine::toVector() const {
    std::vector<Song> songs;
    auto current = head;
    while (current) {
        songs.push_back(current->song);
        current = current->next;
    }
    return songs;
}

void PlaylistEngine::fromVector(const std::vector<Song>& songs) {
    clear();
    for (const auto& song : songs) {
        addSong(song);
    }
}

// Private helper methods
std::shared_ptr<PlaylistNode> PlaylistEngine::getNodeAtIndex(int index) {
    if (index < 0 || index >= size) {
        return nullptr;
    }
    
    auto current = head;
    for (int i = 0; i < index && current; i++) {
        current = current->next;
    }
    return current;
}

void PlaylistEngine::removeNode(std::shared_ptr<PlaylistNode> node) {
    if (!node) return;
    
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        head = node->next;
    }
    
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        tail = node->prev;
    }
    
    size--;
}

void PlaylistEngine::insertAfter(std::shared_ptr<PlaylistNode> node, const Song& song) {
    if (!node) return;
    
    auto newNode = std::make_shared<PlaylistNode>(song);
    newNode->next = node->next;
    newNode->prev = node;
    
    if (node->next) {
        node->next->prev = newNode;
    } else {
        tail = newNode;
    }
    
    node->next = newNode;
    size++;
}

void PlaylistEngine::insertBefore(std::shared_ptr<PlaylistNode> node, const Song& song) {
    if (!node) return;
    
    auto newNode = std::make_shared<PlaylistNode>(song);
    newNode->next = node;
    newNode->prev = node->prev;
    
    if (node->prev) {
        node->prev->next = newNode;
    } else {
        head = newNode;
    }
    
    node->prev = newNode;
    size++;
}
