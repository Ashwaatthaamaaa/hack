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

### **Step 14: Multiple Playlists Management** 🎵
```
# Create specialized playlists
PlayWise> create_playlist rock_classics
PlayWise> create_playlist pop_hits

# Switch to rock_classics and add some songs
PlayWise> switch_playlist rock_classics
PlayWise> add "Back in Black" "AC/DC" 255
PlayWise> add "Smoke on the Water" "Deep Purple" 338

# Switch to pop_hits and add different songs
PlayWise> switch_playlist pop_hits
PlayWise> add "Billie Jean" "Michael Jackson" 294
PlayWise> add "Like a Prayer" "Madonna" 339

# View all playlists
PlayWise> list_playlists
```
Expected output:
```
=== All Playlists ===
- main [5 songs]
- pop_hits (current) [2 songs]
- rock_classics [2 songs]
```

### **Step 15: Merge Playlists Alternately** 🔀
```
# Merge rock_classics and pop_hits into a mixed playlist
PlayWise> merge rock_classics pop_hits mixed_genres

# Switch to see the merged result
PlayWise> switch_playlist mixed_genres
PlayWise> show playlist
```
Expected output:
```
=== Playlist: mixed_genres ===
1. [x1y2z3a4] "Back in Black" by AC/DC (4:15)
2. [b5c6d7e8] "Billie Jean" by Michael Jackson (4:54)
3. [f9g0h1i2] "Smoke on the Water" by Deep Purple (5:38)
4. [j3k4l5m6] "Like a Prayer" by Madonna (5:39)
Total songs: 4
```
**Note**: Songs are perfectly interleaved - one from rock_classics, one from pop_hits, alternating.

### **Step 16: Mini-Player Mode** 📱
```
# Enter memory-efficient mode
PlayWise> mini_mode on
```
Expected output:
```
Entered mini-player mode. Memory-efficient 5-song buffer active.
=== Mini-Player Queue (Next 5 Songs) ===
1. [x1y2z3a4] "Back in Black" by AC/DC (4:15)
2. [b5c6d7e8] "Billie Jean" by Michael Jackson (4:54)
3. [f9g0h1i2] "Smoke on the Water" by Deep Purple (5:38)
4. [j3k4l5m6] "Like a Prayer" by Madonna (5:39)
Total in queue: 4/5
```

```
# Play songs in mini mode
PlayWise> play_next
PlayWise> play_next
PlayWise> show mini_queue
```
Expected output after 2 songs:
```
Now playing: [x1y2z3a4] "Back in Black" by AC/DC (4:15)
Now playing: [b5c6d7e8] "Billie Jean" by Michael Jackson (4:54)

=== Mini-Player Queue (Next 5 Songs) ===
1. [f9g0h1i2] "Smoke on the Water" by Deep Purple (5:38)
2. [j3k4l5m6] "Like a Prayer" by Madonna (5:39)
Total in queue: 2/5
```

```
# Exit mini mode
PlayWise> mini_mode off
```

### **Step 17: Advanced Playlist Operations**
```
# Delete a playlist (cannot delete 'main')
PlayWise> delete_playlist pop_hits
PlayWise> list_playlists

# Switch back to main playlist
PlayWise> switch_playlist main
PlayWise> show playlist
```

### **Step 18: Exit**
```
PlayWise> exit
```
Output: `Thanks for using PlayWise! Goodbye!`

## 🎯 Key Features Demonstrated

### **Data Structures in Action:**
- **Doubly Linked List**: Playlist operations (add, remove, move, reverse)
- **Stack**: Playback history with undo functionality  
- **Binary Search Tree**: Rating-based song organization (1-5 stars)
- **Hash Map**: Fast O(1) song lookup by ID + Multiple playlist storage
- **Queue**: Fixed-size circular buffer for mini-player mode (5-song limit)
- **Merge Sort**: Efficient O(n log n) playlist sorting
- **Map/Dictionary**: Multiple playlist management with named collections

### **Performance Characteristics:**
- Add/Remove songs: **O(1)** at ends, **O(n)** at arbitrary positions
- Search by ID: **O(1)** hash map lookup
- Sort playlist: **O(n log n)** merge sort
- Rate songs: **O(log n)** BST insertion
- Undo operations: **O(1)** stack pop

### **Advanced Features:**
- **Multiple Playlist Management**: Create, switch, and delete named playlists
- **Alternating Playlist Merging**: Interleave songs from two playlists perfectly
- **Mini-Player Mode**: Memory-efficient 5-song circular buffer for low-memory devices
- **Smart Queue Management**: Automatic sliding window maintenance in mini-mode
- Comprehensive error handling and validation
- Memory-safe implementation with smart pointers
- Case-insensitive search capabilities
- Multiple export formats (JSON/text)
- Real-time statistics and analytics
- Intuitive command-line interface

### **🎯 Specialized Use Cases:**

#### **Playlist Merging for DJ Sets**
Create themed playlists and merge them for seamless transitions:
```bash
PlayWise> create_playlist high_energy
PlayWise> create_playlist chill_vibes
# ... add songs to each ...
PlayWise> merge high_energy chill_vibes perfect_mix
```

#### **Memory-Constrained Environments**
Simulate low-memory devices with mini-player mode:
```bash
PlayWise> mini_mode on              # Only 5 songs in memory
PlayWise> play_next                 # Automatic queue management
PlayWise> show mini_queue           # Monitor buffer state
```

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

## 🎵 Example Advanced Playlist Building Session

Here's a complete session showcasing the new advanced features:

```
# Build multiple themed playlists
PlayWise> create_playlist rock_anthems
PlayWise> switch_playlist rock_anthems
PlayWise> add "Thunder Road" "Bruce Springsteen" 264
PlayWise> add "Born to Run" "Bruce Springsteen" 270

PlayWise> create_playlist electronic_beats
PlayWise> switch_playlist electronic_beats
PlayWise> add "One More Time" "Daft Punk" 318
PlayWise> add "Levels" "Avicii" 256

# Create the perfect party mix using alternating merge
PlayWise> merge rock_anthems electronic_beats party_mix
PlayWise> switch_playlist party_mix
PlayWise> show playlist

# Rate and organize the merged playlist
PlayWise> rate 1 5
PlayWise> rate 2 4
PlayWise> rate 3 5
PlayWise> rate 4 4
PlayWise> sort rating desc

# Test mini-player mode for memory-constrained playback
PlayWise> mini_mode on
PlayWise> play_next
PlayWise> play_next
PlayWise> show mini_queue
PlayWise> mini_mode off

# Export final result
PlayWise> snapshot perfect_party_mix.json
PlayWise> stats
PlayWise> exit
```

This demonstrates:
- **Multi-playlist creation** with themed collections
- **Perfect alternating merge** for seamless genre transitions  
- **Mini-player simulation** for resource-constrained environments
- **Advanced organization** with ratings and smart sorting
