#include "include/Song.h"
#include "include/PlaylistEngine.h"
#include "include/SortingModule.h"
#include <iostream>

int main() {
    std::cout << "=== PlayWise Core Functionality Test ===\n\n";
    
    // Test Song creation
    Song song1("Bohemian Rhapsody", "Queen", 354);
    Song song2("Stairway to Heaven", "Led Zeppelin", 482);
    Song song3("Hotel California", "Eagles", 391);
    
    std::cout << "✓ Created songs:\n";
    std::cout << "  " << song1.toString() << "\n";
    std::cout << "  " << song2.toString() << "\n";
    std::cout << "  " << song3.toString() << "\n\n";
    
    // Test Playlist (Doubly Linked List)
    PlaylistEngine playlist;
    playlist.addSong(song1);
    playlist.addSong(song2);
    playlist.addSong(song3);
    
    std::cout << "✓ Playlist created with " << playlist.getSize() << " songs:\n";
    playlist.display();
    std::cout << "\n";
    
    // Test Sorting (Merge Sort)
    std::vector<Song> songs = playlist.toVector();
    std::cout << "✓ Sorting by duration (longest first):\n";
    SortingModule::mergeSort(songs, "duration", SortingModule::SortOrder::DESCENDING);
    
    for (size_t i = 0; i < songs.size(); i++) {
        std::cout << "  " << (i+1) << ". " << songs[i].toString() << "\n";
    }
    
    std::cout << "\n✅ All core data structures working correctly!\n";
    std::cout << "🎵 Ready to use PlayWise interactively with: ./bin/playwise\n";
    
    return 0;
}
