# Maze Generation Project Makefile
# All files (.c, .h, .o, executable) in the same directory

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = 

# Valgrind configuration
VALGRIND = valgrind
VALGRIND_FLAGS = --leak-check=yes --show-leak-kinds=all --track-origins=yes

# Automatically find all .c files in the current directory
SOURCES = $(wildcard *.c)
OBJECTS = $(SOURCES:.c=.o)
HEADERS = $(wildcard *.h)

# Executable name
TARGET = maze

# Default target
all: $(TARGET)

# Link all object files to create the executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "✓ Executable created: $(TARGET)"
	@echo "✓ Run with: ./$(TARGET)"

# Compile each .c file to .o file
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@
	@echo "✓ Compiled: $<"

# Compile only - check syntax without linking
compile-only:
	@echo "Checking syntax for all source files..."
	@for file in $(SOURCES); do \
		echo "Checking: $$file"; \
		$(CC) $(CFLAGS) -c $$file -o /tmp/$$(basename $$file .c).o; \
		if [ $$? -eq 0 ]; then \
			echo "✓ $$file: OK"; \
		else \
			echo "✗ $$file: FAILED"; \
			exit 1; \
		fi; \
	done
	@echo "✓ All files compile successfully (syntax check passed)"
	@echo "Note: No object files created in project directory"

# Memory leak detection with Valgrind
valgrind: $(TARGET)
	@echo "🔍 Running Valgrind memory leak detection..."
	@echo "============================================="
	@if command -v $(VALGRIND) > /dev/null 2>&1; then \
		$(VALGRIND) $(VALGRIND_FLAGS) ./$(TARGET); \
		echo ""; \
		echo "✅ Valgrind analysis completed"; \
		echo "💡 Check output above for any memory leaks or errors"; \
	else \
		echo "❌ Valgrind not found. Install with:"; \
		echo "   Ubuntu/Debian: sudo apt install valgrind"; \
		echo "   macOS: brew install valgrind"; \
		echo "   CentOS/RHEL: sudo yum install valgrind"; \
	fi

# Comprehensive Valgrind analysis
valgrind-full: $(TARGET)
	@echo "🔍 Running comprehensive Valgrind analysis..."
	@echo "=============================================="
	@if command -v $(VALGRIND) > /dev/null 2>&1; then \
		$(VALGRIND) --leak-check=full --show-leak-kinds=all \
		--track-origins=yes --verbose --log-file=valgrind-report.txt \
		./$(TARGET); \
		echo ""; \
		echo "✅ Full Valgrind analysis completed"; \
		echo "📄 Detailed report saved to: valgrind-report.txt"; \
		echo "💡 Summary of report:"; \
		echo "=================="; \
		if [ -f valgrind-report.txt ]; then \
			tail -n 10 valgrind-report.txt; \
		fi; \
	else \
		echo "❌ Valgrind not found. Install with:"; \
		echo "   Ubuntu/Debian: sudo apt install valgrind"; \
		echo "   macOS: brew install valgrind"; \
		echo "   CentOS/RHEL: sudo yum install valgrind"; \
	fi

# Valgrind with custom maze size
valgrind-test: $(TARGET)
	@echo "🔍 Running Valgrind with test maze sizes..."
	@echo "==========================================="
	@if command -v $(VALGRIND) > /dev/null 2>&1; then \
		echo "Testing with 5x5 maze:"; \
		$(VALGRIND) $(VALGRIND_FLAGS) ./$(TARGET) 5 5; \
		echo ""; \
		echo "Testing with 10x8 maze:"; \
		$(VALGRIND) $(VALGRIND_FLAGS) ./$(TARGET) 10 8; \
		echo ""; \
		echo "✅ Valgrind testing completed with multiple sizes"; \
	else \
		echo "❌ Valgrind not found"; \
	fi

# Clean all build artifacts including Valgrind reports
clean:
	@rm -f *.o $(TARGET) valgrind-report.txt
	@echo "✓ Cleaned: removed *.o, $(TARGET), and valgrind reports"

# Clean and rebuild
rebuild: clean all

# Test - compile and run
test: $(TARGET)
	@echo "Running basic test..."
	./$(TARGET)

# Run with custom arguments
run: $(TARGET)
	@echo "Running $(TARGET)..."
	./$(TARGET)

# Test with different maze sizes
test-sizes: $(TARGET)
	@echo "Testing with different maze sizes..."
	@echo "===================================="
	@echo "Small maze (5x5):"
	./$(TARGET) 5 5
	@echo ""
	@echo "Medium maze (10x8):"
	./$(TARGET) 10 8
	@echo ""
	@echo "Large maze (15x12):"
	./$(TARGET) 15 12

# Debug version
debug: CFLAGS += -DDEBUG -O0
debug: clean $(TARGET)
	@echo "✓ Debug version compiled with extra debugging info"

# Release version with optimizations
release: CFLAGS += -O2 -DNDEBUG
release: clean $(TARGET)
	@echo "✓ Release version compiled with optimizations"

# Show project information
info:
	@echo "Maze Generation Project"
	@echo "======================"
	@echo "Found sources: $(SOURCES)"
	@echo "Object files: $(OBJECTS)"
	@echo "Headers: $(HEADERS)"
	@echo "Target: $(TARGET)"
	@echo "Compiler: $(CC) $(CFLAGS)"
	@echo "Valgrind: $(shell which $(VALGRIND) 2>/dev/null || echo 'Not installed')"

# Count lines of code
count:
	@echo "Lines of code statistics:"
	@echo "========================"
	@wc -l *.c *.h 2>/dev/null | sort -n || echo "No source files found"

# Install Valgrind (Ubuntu/Debian)
install-valgrind:
	@echo "Installing Valgrind..."
	@if command -v apt > /dev/null 2>&1; then \
		sudo apt update && sudo apt install -y valgrind; \
		echo "✅ Valgrind installed successfully"; \
	elif command -v brew > /dev/null 2>&1; then \
		brew install valgrind; \
		echo "✅ Valgrind installed successfully"; \
	elif command -v yum > /dev/null 2>&1; then \
		sudo yum install -y valgrind; \
		echo "✅ Valgrind installed successfully"; \
	else \
		echo "❌ Automatic installation not supported on this system"; \
		echo "Please install Valgrind manually"; \
	fi

# Help
help:
	@echo "Maze Generation Project - Available Commands"
	@echo "============================================"
	@echo ""
	@echo "🔨 COMPILATION:"
	@echo "  make              - Compile the project (creates ./maze)"
	@echo "  make compile-only - Check syntax without linking"
	@echo "  make clean        - Remove all .o files and executable"
	@echo "  make rebuild      - Clean and recompile"
	@echo ""
	@echo "🚀 EXECUTION:"
	@echo "  make test         - Compile and run basic test"
	@echo "  make run          - Compile and run the program"
	@echo "  make test-sizes   - Test with different maze sizes"
	@echo ""
	@echo "🔍 MEMORY ANALYSIS:"
	@echo "  make valgrind     - Run Valgrind memory leak detection"
	@echo "  make valgrind-full - Run comprehensive Valgrind analysis"
	@echo "  make valgrind-test - Test multiple maze sizes with Valgrind"
	@echo ""
	@echo "⚙️  BUILD VARIANTS:"
	@echo "  make debug        - Compile with debug information"
	@echo "  make release      - Compile optimized version"
	@echo ""
	@echo "📊 PROJECT INFO:"
	@echo "  make info         - Show project information"
	@echo "  make count        - Count lines of code"
	@echo "  make help         - Show this help"
	@echo ""
	@echo "🛠️  SETUP:"
	@echo "  make install-valgrind - Install Valgrind (Ubuntu/Debian/macOS)"
	@echo ""
	@echo "💡 USAGE EXAMPLES:"
	@echo "  ./maze            - Run with default size (10x8)"
	@echo "  ./maze 20 15      - Run with custom size (20x15)"
	@echo ""
	@echo "📋 MEMORY ANALYSIS WORKFLOW:"
	@echo "  1. make valgrind     # Quick check"
	@echo "  2. make valgrind-full # Detailed analysis"
	@echo "  3. Check valgrind-report.txt for detailed results"

# Declare phony targets
.PHONY: all clean rebuild test run debug release info help count compile-only
.PHONY: valgrind valgrind-full valgrind-test test-sizes install-valgrind
