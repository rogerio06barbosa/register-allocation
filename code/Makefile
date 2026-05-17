# ==========================================
# Compiler Configuration
# ==========================================
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O3
INCLUDES = -I./include -I../include

# Name of your executable
TARGET = myProg

# Automatic detection of source files (.cpp) in the current directory and src/
SRCS = $(wildcard *.cpp) $(wildcard source/*.cpp) $(wildcard source/algorithms/*.cpp) $(wildcard ../source/*.cpp)  $(wildcard ../source/algorithms/*.cpp)
OBJS = $(SRCS:.cpp=.o)

# ==========================================
# Build Rules
# ==========================================

# Default rule (runs when you just type 'make')
all: $(TARGET)

# Final executable creation
$(TARGET): $(OBJS)
	@echo "Building executable '$(TARGET)'..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $(TARGET) $(OBJS)
	@echo "Success! Executable is ready."

# Compiling each object file (.o)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# ==========================================
# Execution & Cleanup Rules
# ==========================================

# Command to quickly test Batch Mode
batch: all
	@echo "Starting Batch Mode..."
	./$(TARGET) -b basic/ranges/ranges1.txt basic/registers/registers1.txt allocation_batch_output.txt

# Clean the project (removes executable and .o files)
clean:
	@echo "Cleaning up temporary files and executable..."
	rm -f $(OBJS) $(TARGET)

# Prevents conflicts with files that might share these target names
.PHONY: all clean batch