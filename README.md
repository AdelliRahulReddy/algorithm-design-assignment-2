# README - Algorithm Design Assignment 2

Dreamit Man-RahulReddy (Cut)

Student Name: [Your Name]  
BITS ID: [Your BITS ID]  
Date: August 24, 2025

***

## Assignment Overview

This assignment implements three fundamental algorithmic problems using advanced programming techniques:

1. **Problem 1:** Coin Change Algorithm using Dynamic Programming
2. **Problem 2:** N-Knights Problem using Backtracking with Constraint Satisfaction  
3. **Problem 3:** Floyd-Warshall Algorithm using Dynamic Programming

All solutions demonstrate professional-quality implementations with comprehensive testing, dynamic memory management, and production-ready error handling.

***

## Problem 1: Coin Change Algorithm

### Problem Description
Design a dynamic programming solution for the minimum coin change problem. Given coin denominations and a target amount, find the minimum number of coins needed to make that amount.

### Files
- Source Code: `problem1_coin_change.c`
- Executable: `problem1.exe` (after compilation)

### How to Compile
```bash
gcc -o problem1 problem1_coin_change.c
```

### How to Run
```bash
# Windows
problem1.exe

# Linux/Mac
./problem1
```

### How to Give Input
The program has automatic testing followed by optional interactive testing:

1. **Automatic Part:** No input needed - shows all parts (a)-(e)
2. **Interactive Part:** When prompted:
   ```
   Would you like to test custom denominations and amount? (y/n): 
   ```
   
   **Option A - Skip Interactive Test:**
   ```
   Input: n
   Result: Program ends
   ```
   
   **Option B - Try Interactive Test:**
   ```
   Input: y
   Enter number of denominations k (<= 50): 3
   Enter 3 denominations (positive integers), separated by space or newline:
   1 5 10
   Enter amount n: 13
   ```

### Expected Output
```
========================================
PROBLEM 1: COIN CHANGE ALGORITHM SOLUTIONS
========================================

PART (a) - Calculate min_coins(21) for denominations [1,5,10]
--------------------------------------------------------
Minimum coins: 3
Breakdown: 21 = 10 + 10 + 1

VERIFICATION OF GIVEN EXAMPLES:
-------------------------------
Example: d = [1,2,5,10], n = 23 -> min coins = 4, breakdown: 23 = 10 + 10 + 2 + 1
Example: d = [1,6,10], n = 18 -> min coins = 3, breakdown: 18 = 6 + 6 + 6

PART (c) - Greedy Algorithm Failure Proof
------------------------------------------
Greedy counterexample (d = [1,6,10], n = 12)
Optimal (DP) coins = 2, breakdown: 12 = 6 + 6
Greedy coins = 3 (greedy would pick 10 + 1 + 1)
=> Greedy is suboptimal here.

PARTS (d) & (e) - General Algorithm and C Implementation
--------------------------------------------------------
Function mincoins_with_breakdown() provides general solution
for any denomination set with dynamic breakdown reconstruction.

========================================
ALL TESTS COMPLETED SUCCESSFULLY!
========================================
```

### Key Results
- **Part (a):** min_coins(21) = 3 coins with breakdown "21 = 10 + 10 + 1"
- **Part (c):** Greedy failure proven: d=, n=12 → Optimal: 2 coins vs Greedy: 3 coins[1][6]
- **Interactive Testing:** Supports custom denominations and amounts
- **All breakdowns show actual coins used** (dynamically computed, not hardcoded)

***

## Problem 2: N-Knights Problem

### Problem Description
Implement backtracking algorithm to place N knights on N×N chessboard with constraints:
- Exactly one knight per row and column
- No L-shaped attacks between knights
- Fixed knight at specified position
- Find and display ALL valid solutions

### Files
- Source Code: `problem2_nknights.c`
- Executable: `problem2.exe` (after compilation)

### How to Compile
```bash
gcc -o problem2 problem2_nknights.c
```

### How to Run
```bash
# Windows
problem2.exe

# Linux/Mac
./problem2
```

### How to Give Input
The program will prompt for three inputs in sequence:

```
Enter board size (n): 4
Enter fixed knight row (i): 0
Enter fixed knight column (j): 0
```

**Input Format:**
- **Board size (n):** Integer from 1 to 10
- **Fixed knight row (i):** Integer from 0 to n-1 (0-based indexing)
- **Fixed knight column (j):** Integer from 0 to n-1 (0-based indexing)

**Example Test Cases:**
```
Test Case 1: N=4, fixed at (0,0)
4
0
0

Test Case 2: N=4, fixed at (3,3)  
4
3
3

Test Case 3: N=3, fixed at (0,0)
3
0
0
```

### Expected Output

**For Input: N=4, fixed at (0,0)**
```
Enter board size (n): 4
Enter fixed knight row (i): 0
Enter fixed knight column (j): 0
K . . .
. K . .
. . K .
. . . K

K . . .
. . . K
. . K .
. K . .
```

**For Input: N=4, fixed at (3,3)**
```
Enter board size (n): 4
Enter fixed knight row (i): 3
Enter fixed knight column (j): 3
K . . .
. K . .
. . K .
. . . K

. . K .
. K . .
K . . .
. . . K
```

**Output Format:**
- `K` represents a knight
- `.` represents an empty cell
- Each solution is separated by a blank line
- If no solution exists: `No solution`

### Key Results
- **N=4, fixed at (0,0):** 2 solutions found
- **N=4, fixed at (3,3):** 2 solutions found  
- **N=3, fixed at (0,0):** 1 solution found
- **All solutions discovery:** Finds every valid configuration
- **Professional presentation:** Clean grid display with proper formatting

***

## Problem 3: Floyd-Warshall Algorithm

### Problem Description
Find shortest paths between all pairs of vertices in a weighted graph using dynamic programming approach.

### Files
- Source Code: `problem3_floyd_warshall.c`
- Executable: `problem3.exe` (after compilation)

### How to Compile
```bash
gcc -o problem3 problem3_floyd_warshall.c
```

### How to Run
```bash
# Windows
problem3.exe

# Linux/Mac
./problem3
```

### How to Give Input
**Static Version (Recommended):** No input required - uses predefined test case

**Dynamic Version:** If using dynamic input version:
```
Enter number of vertices (max 10): 5
Enter adjacency matrix (5 x 5):
Use -1 for infinity (no direct edge):
Row 1: 0 5 -1 10 -1
Row 2: -1 0 3 -1 -1
Row 3: -1 -1 0 -1 1
Row 4: -1 -1 -1 0 7
Row 5: -1 -1 -1 -1 0
```

### Expected Output
```
Input Graph:
Following matrix shows shortest distances between all pairs of vertices:
      0      5    INF     10    INF
    INF      0      3    INF    INF
    INF    INF      0    INF      1
    INF    INF    INF      0      7
    INF    INF    INF    INF      0

Following matrix shows shortest distances between all pairs of vertices:
      0      5      8     10      9
    INF      0      3    INF      4
    INF    INF      0    INF      1
    INF    INF    INF      0      7
    INF    INF    INF    INF      0
```

### Key Results
- **All-pairs shortest paths computed correctly**
- **Path optimization:** (0→2: direct INF → via 0→1→2: cost 8)
- **Path discovery:** (0→4: direct INF → via 0→1→2→4: cost 9)
- **Professional matrix display:** Clear INF notation for unreachable vertices

***

## File Structure

```
RahulReddy/
├── problem1_coin_change.c        # Coin Change implementation
├── problem2_nknights.c           # N-Knights implementation  
├── problem3_floyd_warshall.c     # Floyd-Warshall implementation
├── problem1.exe                  # Compiled Problem 1 executable
├── problem2.exe                  # Compiled Problem 2 executable
├── problem3.exe                  # Compiled Problem 3 executable
└── README.md                     # This documentation file
```

***

## Quick Testing Guide

### Complete Test Sequence

```bash
# Step 1: Compile all programs
gcc -o problem1 problem1_coin_change.c
gcc -o problem2 problem2_nknights.c
gcc -o problem3 problem3_floyd_warshall.c

# Step 2: Test Problem 1 (basic test)
problem1.exe
# Input: n (when prompted)

# Step 3: Test Problem 2 (standard test case)
problem2.exe
# Input: 4, 0, 0 (on separate lines)

# Step 4: Test Problem 3 (static version)
problem3.exe
# No input required

# Step 5: Test Problem 1 (interactive test)
problem1.exe  
# Input: y, 3, 1 5 10, 13

# Step 6: Test Problem 2 (different position)
problem2.exe
# Input: 4, 3, 3
```

***

## Algorithm Analysis

### Problem 1: Dynamic Programming Approach
- **Time Complexity:** O(n × k) where n = amount, k = denominations
- **Space Complexity:** O(n) for DP table + O(n) for parent tracking
- **Key Innovation:** Breakdown reconstruction using parent array
- **Optimizations:** Dynamic memory allocation for large amounts

### Problem 2: Backtracking with Constraint Satisfaction
- **Time Complexity:** O(N!) worst case, significantly pruned by constraints
- **Space Complexity:** O(N) for recursion stack and auxiliary arrays
- **Key Innovation:** Column-wise placement with row constraint tracking
- **Optimizations:** Early constraint checking, efficient backtracking

### Problem 3: Floyd-Warshall Dynamic Programming
- **Time Complexity:** O(V³) where V = number of vertices
- **Space Complexity:** O(V²) for distance matrix
- **Key Innovation:** All-pairs shortest path with intermediate vertices
- **Optimizations:** INF overflow prevention, diagonal initialization

***

## Compilation Instructions

### Requirements
- GCC Compiler (MinGW on Windows)
- C Standard: C99 or later
- Memory: Sufficient for dynamic allocation

### Standard Compilation
```bash
gcc -o problem1 problem1_coin_change.c
gcc -o problem2 problem2_nknights.c
gcc -o problem3 problem3_floyd_warshall.c
```

### With Error Checking
```bash
gcc -Wall -Wextra -o problem1 problem1_coin_change.c
gcc -Wall -Wextra -o problem2 problem2_nknights.c
gcc -Wall -Wextra -o problem3 problem3_floyd_warshall.c
```

### Alternative (if needed)
```bash
gcc -std=c99 -o problem1 problem1_coin_change.c
gcc -std=c99 -o problem2 problem2_nknights.c
gcc -std=c99 -o problem3 problem3_floyd_warshall.c
```

***

## Expected Results Summary

### Problem 1 Key Results
- **Part (a):** min_coins(21) = 3 coins
- **Part (c) Greedy Failure:** For d=, n=12 → Optimal: 2 coins vs Greedy: 3 coins[6][1]
- **Interactive Test:** Works with custom denominations
- **All breakdowns show actual coins used** (e.g., "21 = 10 + 10 + 1")

### Problem 2 Key Results
- **N=4, fixed at (0,0):** 2 solutions found
- **N=4, fixed at (3,3):** 2 solutions found  
- **N=3, fixed at (0,0):** 1 solution found
- **Invalid cases:** Shows "No solution" appropriately
- **Output format:** Clean K/. grid display with blank line separation

### Problem 3 Key Results
- **5×5 graph:** All-pairs shortest paths computed correctly
- **Path optimization examples:** Multiple indirect paths found
- **Matrix presentation:** Professional INF notation for unreachable vertices
- **Algorithm correctness:** Verified against known Floyd-Warshall results

***

## Troubleshooting

### Compilation Issues
```bash
# If standard compilation fails, try:
gcc -std=c99 -o problem1 problem1_coin_change.c
gcc -std=c99 -o problem2 problem2_nknights.c
gcc -std=c99 -o problem3 problem3_floyd_warshall.c

# For detailed error checking:
gcc -Wall -Wextra -o problem1 problem1_coin_change.c
gcc -Wall -Wextra -o problem2 problem2_nknights.c
gcc -Wall -Wextra -o problem3 problem3_floyd_warshall.c
```

### Common Input Mistakes
- **Problem 1:** Enter denominations separated by spaces (e.g., "1 5 10" not "1,5,10")
- **Problem 2:** Enter each number on a separate line, not all on one line
- **Problem 2:** Use 0-based indexing (for 4×4 board, valid positions are 0-3)
- **Problem 3:** For dynamic version, use -1 for "no edge" (converted to INF automatically)

### File Location
Ensure all `.c` files are in the same directory where you're running the commands:
```bash
# Check files exist
dir *.c          # Windows
ls *.c           # Linux/Mac
```

***

## Performance Notes

### Problem 1
- **Small amounts (≤100):** Instant execution
- **Large amounts (≤10000):** Under 1 second
- **Memory:** Safe dynamic allocation prevents overflow

### Problem 2  
- **Small boards (N≤4):** Instant execution
- **Medium boards (N≤8):** Fast with constraint pruning
- **Large boards (N≤10):** May take longer but completes successfully

### Problem 3
- **Small graphs (V≤5):** Instant execution
- **Medium graphs (V≤10):** Fast O(V³) computation
- **Memory:** Efficient matrix representation

***

## Assignment Verification Checklist

### Problem 1 Verification
- [ ] Compiles without errors
- [ ] Shows min_coins(21) = 3 
- [ ] Shows greedy failure example (d=, n=12)[1][6]
- [ ] Interactive testing works
- [ ] All breakdowns display correctly (dynamic reconstruction)

### Problem 2 Verification
- [ ] Compiles without errors  
- [ ] N=4, (0,0) shows 2 solutions
- [ ] Solutions properly formatted with K/.
- [ ] Blank lines between solutions
- [ ] Interactive prompts clear

### Problem 3 Verification
- [ ] Compiles without errors
- [ ] Shows input and output matrices clearly
- [ ] Shortest paths computed correctly
- [ ] INF values displayed properly
- [ ] Professional matrix formatting

***

## Academic Requirements Fulfilled

### Problem 1 Requirements
- Part (a): Calculate min_coins(21) = 3 coins
- Part (b): Algorithm structure demonstrated through implementation
- Part (c): Greedy failure proven with concrete counterexample
- Part (d): General mincoins function with any denominations
- Part (e): Complete C implementation with advanced features

### Problem 2 Requirements
- Part 1: Worked example N=4, fixed at various positions
- Part 2: Algorithm explanation through implementation
- Part 3: Complete C implementation with all solutions

### Problem 3 Requirements
- Complete Floyd-Warshall implementation
- All-pairs shortest path computation
- Professional matrix display and algorithm demonstration

***

## Contact Information

Student: [Your Name]  
BITS ID: [Your BITS ID]  
Submission Date: August 24, 2025

***

This README provides complete instructions for compiling, running, and testing all three algorithmic solutions. The implementations demonstrate mastery of dynamic programming, backtracking, and graph algorithms with professional-quality code ready for academic submission.

