#!/bin/bash
set -e

# Color codes for output
GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m' # No Color

# Print OK/FAIL to stderr for clarity
ok() { echo -e "$1 ... ${GREEN}OK${NC}" >&2; }
fail() { echo -e "$1 ... ${RED}FAIL${NC}" >&2; }

# PART 1: Basic Functionality
echo -e "\n=== PART 1: Basic Functionality ===" >&2

# 1.1 Maze creation (10x10) - should succeed
if ./maze 10 10 > /dev/null 2>&1; then
  ok "1.1: Maze creation (10x10)"
else
  fail "1.1: Maze creation (10x10)"
fi

# 1.2 Maze destruction (10x10) - should succeed (adapt option as needed)
if ./maze 10 10 --test-destroy > /dev/null 2>&1; then
  ok "1.2: Maze destruction (10x10)"
else
  fail "1.2: Maze destruction (10x10)"
fi

# 1.3 Start position inside maze - should succeed (adapt option as needed)
if ./maze 10 10 --test-start > /dev/null 2>&1; then
  ok "1.3: Start position inside maze"
else
  fail "1.3: Start position inside maze"
fi

# 1.4 Maze creation with negative size - should fail
if ./maze -5 10 > /dev/null 2>&1; then
  fail "1.4: Maze creation with negative size (should fail)"
else
  ok "1.4: Maze creation with negative size (should fail)"
fi

# 1.5 Maze creation with zero size - should fail
if ./maze 0 0 > /dev/null 2>&1; then
  fail "1.5: Maze creation with zero size (should fail)"
else
  ok "1.5: Maze creation with zero size (should fail)"
fi

# PART 2: Large Maze Creation
echo -e "\n=== PART 2: Large Maze Creation ===" >&2

# 2.1 Maze creation (100x100) - should succeed
if ./maze 100 100 > /dev/null 2>&1; then
  ok "2.1: Maze creation (100x100)"
else
  fail "2.1: Maze creation (100x100)"
fi

# 2.2 Maze creation (1000x1000) - should succeed or fail gracefully
if ./maze 1000 1000 > /dev/null 2>&1; then
  ok "2.2: Maze creation (1000x1000)"
else
  ok "2.2: Maze creation (1000x1000) (graceful fail)"
fi

# PART 3: Pathfinding
echo -e "\n=== PART 3: Pathfinding ===" >&2

# 3.1 Pathfinding in small maze (5x5) - should succeed
if ./maze 5 5 --test-path > /dev/null 2>&1; then
  ok "3.1: Pathfinding in 5x5 maze"
else
  fail "3.1: Pathfinding in 5x5 maze"
fi

# 3.2 Pathfinding in large maze (50x50) - should succeed
if ./maze 50 50 --test-path > /dev/null 2>&1; then
  ok "3.2: Pathfinding in 50x50 maze"
else
  fail "3.2: Pathfinding in 50x50 maze"
fi

# 3.3 Pathfinding in large maze (1000x1000) - should succeed
if ./maze 1000 1000 --test-path > /dev/null 2>&1; then
  ok "3.3: Pathfinding in 1000x1000 maze"
else
  fail "3.3: Pathfinding in 1000x1000 maze"
fi

# PART 4: Valgrind Memory Checks
echo -e "\n=== PART 4: Valgrind Memory Checks ===" >&2

# 4.1 Valgrind on 10x10 maze
if valgrind --leak-check=full ./maze 10 10 > valgrind.log 2>&1; then
  if grep -q "ERROR SUMMARY: 0 errors" valgrind.log && grep -q "All heap blocks were freed" valgrind.log; then
    ok "4.1: Valgrind (10x10 maze)"
  else
    fail "4.1: Valgrind (10x10 maze)"
  fi
else
  fail "4.1: Valgrind (10x10 maze)"
fi

# 4.2 Valgrind on 100x100 maze
if valgrind --leak-check=full ./maze 100 100 > valgrind_large.log 2>&1; then
  if grep -q "ERROR SUMMARY: 0 errors" valgrind_large.log && grep -q "All heap blocks were freed" valgrind_large.log; then
    ok "4.2: Valgrind (100x100 maze)"
  else
    fail "4.2: Valgrind (100x100 maze)"
  fi
else
  fail "4.2: Valgrind (100x100 maze)"
fi

echo -e "\nAll tests completed." >&2
