# Define compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

# Define source and object directories
SRCDIR = src
OBJDIR = obj
BINDIR = bin

# Define executable name
TARGET = ingest_adsb

# Find all C++ source files
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
# Generate corresponding object file names
OBJECTS = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SOURCES))

# Default target: build the executable
all: $(BINDIR)/$(TARGET)

# Rule to link object files into the executable
$(BINDIR)/$(TARGET): $(OBJECTS)
	@mkdir -p $(@D) # Create bin directory if it doesn't exist
	$(CXX) $(OBJECTS) -o $@

# Rule to compile C++ source files into object files
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(@D) # Create obj directory if it doesn't exist
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean rule: remove all generated files
clean:
	rm -rf $(OBJDIR) $(BINDIR)

.PHONY: all clean
