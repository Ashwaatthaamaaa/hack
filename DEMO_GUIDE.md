# PlayWise Music Engine - Complete Demo Guide

## 🚀 Getting Started

### 1. Build and Run
```bash
make                    # Build the project
./bin/playwise         # Run PlayWise
```

## 🎵 Demo Session - Try These Commands

### **Step 1: Get Help**
```
PlayWise> help
```
This shows all available commands with examples.

### **Step 2: Add Songs to Your Playlist**
```
PlayWise> add "Bohemian Rhapsody" "Queen" 354
PlayWise> add "Stairway to Heaven" "Led Zeppelin" 482  
PlayWise> add "Hotel California" "Eagles" 391
PlayWise> add "Imagine" "John Lennon" 183
PlayWise> add "Sweet Child O' Mine" "Guns N' Roses" 356
```

### **Step 3: View Your Playlist**
```
PlayWise> show playlist
```
Expected output:
```
=== Current Playlist ===
1. [a7f3b2c8] "Bohemian Rhapsody" by Queen (5:54)
2. [b9e4d1f6] "Stairway to Heaven" by Led Zeppelin (8:02)
3. [c2f5a8d9] "Hotel California" by Eagles (6:31)
4. [d8a3f7b2] "Imagine" by John Lennon (3:03)
5. [e5b9c4a1] "Sweet Child O' Mine" by Guns N' Roses (5:56)
Total songs: 5
Currently selected: Song 1
```

### **Step 4: Playback Control**
```
PlayWise> play 1               # Play first song
PlayWise> next                 # Play next song
PlayWise> previous             # Play previous song
PlayWise> pause                # Pause playback
PlayWise> play                 # Resume playback
```

### **Step 5: Rate Your Songs** ⭐
```
PlayWise> rate 1 5             # Rate Bohemian Rhapsody 5 stars
PlayWise> rate 2 5             # Rate Stairway to Heaven 5 stars
PlayWise> rate 3 4             # Rate Hotel California 4 stars
PlayWise> rate 4 4             # Rate Imagine 4 stars
PlayWise> rate 5 3             # Rate Sweet Child O' Mine 3 stars
```

### **Step 6: View Ratings**
```
PlayWise> show ratings
```
Expected output:
```
=== Songs by Rating ===
Rating 3 (1 songs):
  - [e5b9c4a1] "Sweet Child O' Mine" by Guns N' Roses (5:56) - Rating: 3/5

Rating 4 (2 songs):
  - [c2f5a8d9] "Hotel California" by Eagles (6:31) - Rating: 4/5
  - [d8a3f7b2] "Imagine" by John Lennon (3:03) - Rating: 4/5

Rating 5 (2 songs):
  - [a7f3b2c8] "Bohemian Rhapsody" by Queen (5:54) - Rating: 5/5
  - [b9e4d1f6] "Stairway to Heaven" by Led Zeppelin (8:02) - Rating: 5/5
```

### **Step 7: Sort and Organize** 📊
```
PlayWise> sort duration desc   # Sort by longest songs first
PlayWise> show playlist        # See sorted playlist

PlayWise> sort title asc       # Sort alphabetically by title
PlayWise> show playlist

PlayWise> sort rating desc     # Sort by highest rated first
PlayWise> show playlist

PlayWise> shuffle              # Randomly shuffle playlist
PlayWise> show playlist

PlayWise> reverse              # Reverse the current order
PlayWise> show playlist
```

### **Step 8: Search Your Library** 🔍
```
PlayWise> search artist "Queen"
PlayWise> search title "Hotel"
PlayWise> search keyword "Heaven"
```

### **Step 9: Playback History & Undo**
```
PlayWise> play 2               # Play a song
PlayWise> play 4               # Play another song
PlayWise> show history         # View playback history
PlayWise> undo                 # Undo last played song
```

### **Step 10: Move Songs**
```
PlayWise> move 1 3             # Move first song to third position
PlayWise> show playlist        # See the change
```

### **Step 11: System Analytics** 📈
```
PlayWise> stats                # Show comprehensive statistics
```
Expected output:
```
=== PlayWise System Snapshot ===
Generated: 2024-01-10 14:30:25

=== Library Statistics ===
Total Songs: 5
Total Playback History: 3

=== Top 5 Longest Songs ===
1. [b9e4d1f6] "Stairway to Heaven" by Led Zeppelin (8:02) - Rating: 5/5
2. [c2f5a8d9] "Hotel California" by Eagles (6:31) - Rating: 4/5
3. [e5b9c4a1] "Sweet Child O' Mine" by Guns N' Roses (5:56) - Rating: 3/5
4. [a7f3b2c8] "Bohemian Rhapsody" by Queen (5:54) - Rating: 5/5
5. [d8a3f7b2] "Imagine" by John Lennon (3:03) - Rating: 4/5

=== Most Recently Played (3 songs) ===
1. [d8a3f7b2] "Imagine" by John Lennon (3:03) - Rating: 4/5
2. [b9e4d1f6] "Stairway to Heaven" by Led Zeppelin (8:02) - Rating: 5/5

=== Song Count by Rating ===
Rating 3: 1 songs
Rating 4: 2 songs
Rating 5: 2 songs
```

### **Step 12: Export Data**
```
PlayWise> snapshot playlist_backup.json json    # Export as JSON
PlayWise> snapshot playlist_report.txt text     # Export as text
```

### **Step 13: Advanced Operations**
```
PlayWise> show library         # View entire song library
PlayWise> show current         # Show currently playing song
PlayWise> clear history        # Clear playback history
PlayWise> remove 5             # Remove last song from playlist
```

### **Step 14: Exit**
```
PlayWise> exit
```
Output: `Thanks for using PlayWise! Goodbye!`

## 🎯 Key Features Demonstrated

### **Data Structures in Action:**
- **Doubly Linked List**: Playlist operations (add, remove, move, reverse)
- **Stack**: Playback history with undo functionality
- **Binary Search Tree**: Rating-based song organization (1-5 stars)
- **Hash Map**: Fast O(1) song lookup by ID
- **Merge Sort**: Efficient O(n log n) playlist sorting

### **Performance Characteristics:**
- Add/Remove songs: **O(1)** at ends, **O(n)** at arbitrary positions
- Search by ID: **O(1)** hash map lookup
- Sort playlist: **O(n log n)** merge sort
- Rate songs: **O(log n)** BST insertion
- Undo operations: **O(1)** stack pop

### **Advanced Features:**
- Comprehensive error handling and validation
- Memory-safe implementation with smart pointers
- Case-insensitive search capabilities
- Multiple export formats (JSON/text)
- Real-time statistics and analytics
- Intuitive command-line interface

## 🔧 Build Options

```bash
make                    # Standard build
make debug             # Debug build with symbols
make release           # Optimized release build
make clean             # Clean build artifacts
make run               # Build and run
make help              # Show all make targets
```

## 💡 Tips for Best Experience

1. **Use quotes** for song titles and artists with spaces
2. **Song indices** are 1-based in the CLI (but 0-based internally)
3. **Tab completion** works for commands (depending on your shell)
4. **Use `help`** anytime to see command reference
5. **Rating system** enables powerful organization with BST
6. **Export regularly** to backup your playlists

## 🎵 Example Playlist Building Session

Here's a complete session showing how to build and manage a rock playlist:

```
PlayWise> add "Thunder Road" "Bruce Springsteen" 264
PlayWise> add "Born to Run" "Bruce Springsteen" 270
PlayWise> add "Mr. Brightside" "The Killers" 222
PlayWise> add "Don't Stop Believin'" "Journey" 251
PlayWise> sort artist asc
PlayWise> rate 1 5
PlayWise> rate 2 5  
PlayWise> rate 3 4
PlayWise> rate 4 5
PlayWise> sort rating desc
PlayWise> play 1
PlayWise> stats
PlayWise> snapshot my_rock_playlist.json
PlayWise> exit
```

This creates a curated rock playlist, organizes it by rating, and exports it for future use!
