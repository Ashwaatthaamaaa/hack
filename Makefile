# PlayWise Music Engine Makefile

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g
LDFLAGS = 

# Directories
SRCDIR = src
INCDIR = include
OBJDIR = obj
BINDIR = bin

# Target executable
TARGET = $(BINDIR)/playwise

# Source files
SOURCES = $(wildcard $(SRCDIR)/*.cpp) main.cpp
OBJECTS = $(SOURCES:%.cpp=$(OBJDIR)/%.o)

# Header files (for dependency tracking)
HEADERS = $(wildcard $(INCDIR)/*.h)

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(OBJDIR) $(OBJDIR)/$(SRCDIR) $(BINDIR)

# Link the executable
$(TARGET): $(OBJECTS)
	@echo "Linking $(TARGET)..."
	$(CXX) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "Build complete! Run with: ./$(TARGET)"

# Compile source files to object files
$(OBJDIR)/%.o: %.cpp $(HEADERS)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -I$(INCDIR) -c $< -o $@

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -rf $(OBJDIR) $(BINDIR)

# Remove only object files (keep executable)
clean-obj:
	@echo "Cleaning object files..."
	rm -rf $(OBJDIR)

# Force rebuild
rebuild: clean all

# Install (copy to system path - optional)
install: $(TARGET)
	@echo "Installing PlayWise..."
	sudo cp $(TARGET) /usr/local/bin/playwise
	@echo "PlayWise installed to /usr/local/bin/playwise"

# Uninstall
uninstall:
	@echo "Uninstalling PlayWise..."
	sudo rm -f /usr/local/bin/playwise
	@echo "PlayWise uninstalled"

# Run the program
run: $(TARGET)
	./$(TARGET)

# Debug build (with more debugging info and no optimization)
debug: CXXFLAGS = -std=c++17 -Wall -Wextra -g -DDEBUG -O0
debug: clean $(TARGET)

# Release build (optimized, no debug info)
release: CXXFLAGS = -std=c++17 -Wall -Wextra -O3 -DNDEBUG
release: clean $(TARGET)

# Check for memory leaks (requires valgrind)
memcheck: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

# Static analysis (requires cppcheck)
analyze:
	cppcheck --enable=all --std=c++17 -I$(INCDIR) $(SRCDIR)/*.cpp main.cpp

# Format code (requires clang-format)
format:
	clang-format -i $(SRCDIR)/*.cpp $(INCDIR)/*.h main.cpp

# Show help
help:
	@echo "PlayWise Music Engine Build System"
	@echo ""
	@echo "Available targets:"
	@echo "  all          - Build the project (default)"
	@echo "  clean        - Remove all build artifacts"
	@echo "  clean-obj    - Remove only object files"
	@echo "  rebuild      - Clean and build"
	@echo "  run          - Build and run the program"
	@echo "  debug        - Build debug version"
	@echo "  release      - Build optimized release version"
	@echo "  install      - Install to system (requires sudo)"
	@echo "  uninstall    - Remove from system (requires sudo)"
	@echo "  memcheck     - Run with valgrind memory checker"
	@echo "  analyze      - Run static code analysis"
	@echo "  format       - Format source code"
	@echo "  help         - Show this help message"
	@echo ""
	@echo "Example usage:"
	@echo "  make         # Build the project"
	@echo "  make run     # Build and run"
	@echo "  make debug   # Build debug version"
	@echo "  make clean   # Clean build files"

# Print project information
info:
	@echo "PlayWise Music Engine - Project Information"
	@echo "=========================================="
	@echo "Source files: $(words $(SOURCES))"
	@echo "Header files: $(words $(HEADERS))"
	@echo "Compiler: $(CXX)"
	@echo "Flags: $(CXXFLAGS)"
	@echo "Target: $(TARGET)"

# Phony targets (not files)
.PHONY: all clean clean-obj rebuild install uninstall run debug release memcheck analyze format help info directories

# Dependency tracking
-include $(OBJECTS:.o=.d)
