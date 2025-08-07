# PlayWise Music Engine

A sophisticated command-line music playlist management system built in C++ with advanced data structures and algorithms.

## Features

### Core Data Structures
- **Doubly Linked List**: Efficient playlist management with O(1) insertion/deletion at ends
- **Stack**: Playback history with undo functionality
- **Binary Search Tree**: Song organization by rating with O(log n) search
- **Hash Map**: Fast O(1) song lookup in the music library
- **Merge Sort**: O(n log n) playlist sorting with multiple criteria

### Functionality
- **Playlist Management**: Add, remove, move, sort, shuffle, and reverse songs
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

### Display & Information
- `show <what>` - Display information
  - Options: `playlist`, `library`, `history`, `ratings`, `current`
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
├── PlaylistEngine (Doubly Linked List)
├── PlaybackHistory (Stack)
├── SongRatingTree (Binary Search Tree)
├── SongLibrary (Hash Map)
├── SortingModule (Merge Sort)
└── SystemSnapshot (Analytics)
```

### Key Components

1. **Song Class**: Core data model with metadata and timestamps
2. **PlaylistEngine**: Doubly linked list for playlist operations
3. **PlaybackHistory**: Stack for undo functionality
4. **SongRatingTree**: BST for rating-based organization
5. **SongLibrary**: HashMap for fast song lookup
6. **SortingModule**: Merge sort implementation
7. **SystemSnapshot**: Analytics and export functionality
8. **CLIHandler**: Command-line interface with robust parsing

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

PlayWise> add "Imagine" "John Lennon" 183
✓ Added: "Imagine" by John Lennon (183s)

PlayWise> play 1
Now playing: [a7f3b2c8] "Hotel California" by Eagles (6:31)
✓ Playing song at position 1

PlayWise> rate 1 5
✓ Rated song at position 1 with 5 stars

PlayWise> show playlist

=== Current Playlist ===
1. [a7f3b2c8] "Hotel California" by Eagles (6:31) - Rating: 5/5
2. [b9e4d1f6] "Imagine" by John Lennon (3:03)
Total songs: 2
Currently selected: Song 1

PlayWise> stats
=== PlayWise System Snapshot ===
Generated: 2024-01-10 14:30:25

=== Library Statistics ===
Total Songs: 2
Total Playback History: 1

=== Top 2 Longest Songs ===
1. [a7f3b2c8] "Hotel California" by Eagles (6:31) - Rating: 5/5
2. [b9e4d1f6] "Imagine" by John Lennon (3:03)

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
