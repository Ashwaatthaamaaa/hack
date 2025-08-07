# PlayWise Music Engine

A sophisticated command-line music playlist management system built in C++ with advanced data structures and algorithms.

## Features

### Core Data Structures
- **Doubly Linked List**: Efficient playlist management with O(1) insertion/deletion at ends
- **Stack**: Playback history with undo functionality
- **Binary Search Tree**: Song organization by rating with O(log n) search
- **Hash Map**: Fast O(1) song lookup in the music library + Multiple playlist storage
- **Queue**: Fixed-size circular buffer for memory-efficient mini-player mode
- **Map/Dictionary**: Multiple named playlist management
- **Merge Sort**: O(n log n) playlist sorting with multiple criteria

### Functionality
- **Multi-Playlist Management**: Create, switch, delete, and manage multiple named playlists
- **Playlist Merging**: Alternately interleave songs from two playlists for perfect mixing
- **Mini-Player Mode**: Memory-efficient 5-song circular buffer for low-memory devices
- **Smart Queue Management**: Automatic sliding window maintenance in mini-mode
- **Playlist Operations**: Add, remove, move, sort, shuffle, and reverse songs
- **Playback Control**: Play, pause, stop, next, previous with current song tracking
- **Rating System**: Rate songs 1-5 stars with BST-based organization
- **Search & Filter**: Search by title, artist, or keywords
- **History Tracking**: Undo last played songs with stack-based history
- **System Analytics**: Export detailed snapshots and statistics

## Quick Start

### Building the Project

```bash
# Clone or download the project
cd hack

# Build the project
make

# Run PlayWise
make run
```

### Basic Commands

```bash
# Add songs to playlist
PlayWise> add "Bohemian Rhapsody" "Queen" 354
PlayWise> add "Stairway to Heaven" "Led Zeppelin" 482

# Create and manage multiple playlists
PlayWise> create_playlist rock_hits
PlayWise> switch_playlist rock_hits
PlayWise> add "Back in Black" "AC/DC" 255
PlayWise> list_playlists

# Merge playlists alternately  
PlayWise> merge main rock_hits mixed_playlist
PlayWise> switch_playlist mixed_playlist

# Mini-player mode for memory efficiency
PlayWise> mini_mode on           # Enter 5-song buffer mode
PlayWise> play_next              # Smart queue management
PlayWise> show mini_queue        # Monitor buffer state
PlayWise> mini_mode off          # Exit mini mode

# Play songs
PlayWise> play 1          # Play first song
PlayWise> next            # Play next song
PlayWise> pause           # Pause playback

# Rate songs
PlayWise> rate 1 5        # Rate first song 5 stars

# Sort playlist
PlayWise> sort duration desc   # Sort by duration (longest first)
PlayWise> shuffle             # Shuffle randomly

# Search library
PlayWise> search artist "Queen"
PlayWise> search title "Bohemian"

# Display information
PlayWise> show playlist
PlayWise> show playlists   # Show all playlists
PlayWise> show ratings
PlayWise> stats

# Export snapshot
PlayWise> snapshot report.json
```

## Command Reference

### Song Management
- `add <title> <artist> <duration>` - Add song to playlist
- `remove <index>` - Remove song at index
- `move <from> <to>` - Move song between positions

### Playback Control
- `play [index]` - Play current song or song at specific index
- `pause` - Pause playback
- `stop` - Stop playback
- `next` (n) - Play next song
- `previous` (prev, p) - Play previous song

### Playlist Operations
- `sort <criteria> [order]` - Sort playlist
  - Criteria: `title`, `artist`, `duration`, `rating`
  - Order: `asc` (default), `desc`
- `shuffle` - Randomly shuffle playlist
- `reverse` - Reverse playlist order

### Rating & Search
- `rate <index> <rating>` - Rate song (1-5, 0 to remove)
- `search <type> <query>` - Search songs
  - Types: `title`, `artist`, `keyword`

### Playlist Management
- `create_playlist <name>` - Create new empty playlist
- `switch_playlist <name>` - Switch to specified playlist
- `delete_playlist <name>` - Delete playlist (cannot delete 'main')
- `merge <src1> <src2> <target>` - Merge two playlists alternately
- `list_playlists` - List all available playlists

### Mini-Player Mode
- `mini_mode <on|off>` - Toggle memory-efficient 5-song buffer mode
- `play_next` - Play next song (auto-detects mini vs normal mode)

### Display & Information
- `show <what>` - Display information
  - Options: `playlist`, `playlists`, `library`, `history`, `ratings`, `current`, `mini_queue`
- `stats` - Show system statistics
- `snapshot [filename] [format]` - Export system snapshot
  - Formats: `json`, `text`

### History & Management
- `undo` - Undo last play from history
- `clear <what>` - Clear playlist or history

### System
- `help` (h) - Show command help
- `exit` (quit, q) - Exit PlayWise

## Architecture

### Class Structure

```
MusicPlayer (Orchestrator)
├── Multiple PlaylistEngines (Map<String, PlaylistEngine>)
│   └── PlaylistEngine (Doubly Linked List per playlist)
├── PlaybackHistory (Stack)
├── SongRatingTree (Binary Search Tree)
├── SongLibrary (Hash Map)
├── SortingModule (Merge Sort)
├── SystemSnapshot (Analytics)
└── Mini-Player Queue (Fixed-size Circular Buffer)
```

### Key Components

1. **Song Class**: Core data model with metadata and timestamps
2. **PlaylistEngine**: Doubly linked list for individual playlist operations
3. **Multi-Playlist Manager**: Map-based storage for multiple named playlists
4. **Playlist Merger**: Alternating interleave algorithm for combining playlists
5. **Mini-Player Queue**: Fixed-size circular buffer for memory efficiency
6. **PlaybackHistory**: Stack for undo functionality
7. **SongRatingTree**: BST for rating-based organization
8. **SongLibrary**: HashMap for fast song lookup
9. **SortingModule**: Merge sort implementation
10. **SystemSnapshot**: Analytics and export functionality
11. **CLIHandler**: Enhanced command-line interface with new command support

## Build Options

```bash
make              # Standard build
make debug        # Debug build with symbols
make release      # Optimized release build
make clean        # Clean build artifacts
make install      # Install to system (requires sudo)
make memcheck     # Run with valgrind (requires valgrind)
make analyze      # Static code analysis (requires cppcheck)
make format       # Format code (requires clang-format)
```

## Example Session

```bash
$ ./bin/playwise

╔═══════════════════════════════════════════════════════════════╗
║                        PlayWise Music Engine                  ║
║                   Advanced Playlist Management               ║
╚═══════════════════════════════════════════════════════════════╝

Welcome to PlayWise! Type 'help' to see available commands.

PlayWise> add "Hotel California" "Eagles" 391
✓ Added: "Hotel California" by Eagles (391s)

PlayWise> create_playlist rock_classics
✓ Created playlist: rock_classics

PlayWise> switch_playlist rock_classics
✓ Switched to playlist: rock_classics

PlayWise> add "Back in Black" "AC/DC" 255
✓ Added: "Back in Black" by AC/DC (255s)

PlayWise> merge main rock_classics mixed_hits
✓ Successfully merged 'main' and 'rock_classics' into 'mixed_hits'
✓ Songs have been interleaved alternately

PlayWise> switch_playlist mixed_hits
✓ Switched to playlist: mixed_hits

PlayWise> show playlist

=== Playlist: mixed_hits ===
1. [a7f3b2c8] "Hotel California" by Eagles (6:31)
2. [b9e4d1f6] "Back in Black" by AC/DC (4:15)
Total songs: 2

PlayWise> mini_mode on
Entered mini-player mode. Memory-efficient 5-song buffer active.
=== Mini-Player Queue (Next 5 Songs) ===
1. [a7f3b2c8] "Hotel California" by Eagles (6:31)
2. [b9e4d1f6] "Back in Black" by AC/DC (4:15)
Total in queue: 2/5
✓ Mini-player mode enabled

PlayWise> play_next
Now playing: [a7f3b2c8] "Hotel California" by Eagles (6:31)
✓ Played next song in mini-player mode

PlayWise> list_playlists

=== All Playlists ===
- main [1 songs]
- mixed_hits (current) [2 songs]
- rock_classics [1 songs]

PlayWise> exit
Thanks for using PlayWise! Goodbye!
```

## Technical Specifications

- **Language**: C++17
- **Build System**: Make
- **Architecture**: Modular with clear separation of concerns
- **Time Complexity**: Optimized operations (O(1) for most playlist ops, O(log n) for ratings)
- **Memory Management**: Smart pointers for safe memory handling
- **Error Handling**: Comprehensive exception handling and validation

## Requirements

- C++17 compatible compiler (GCC 7+, Clang 5+)
- Make build system
- Linux/Unix environment (tested on Linux)

## License

This project is implemented as part of a hackathon case study for advanced data structures and algorithms demonstration.
