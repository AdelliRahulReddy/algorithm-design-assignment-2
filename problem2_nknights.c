#include<stdio.h>
#include<stdbool.h>

#define MAX_N 10

bool isSafe(int board[MAX_N][MAX_N], int n, int row, int col) {
    int moveRow[] = {-2, -2, -1, -1, 1, 1, 2, 2};
    int moveCol[] = {-1, 1, -2, 2, -2, 2, -1, 1};
    
    for(int i = 0; i < 8; i++) {
        int newRow = row + moveRow[i];
        int newCol = col + moveCol[i];
        
        if(newRow >= 0 && newRow < n && newCol >= 0 && newCol < n) {
            if(board[newRow][newCol] == 1) {
                return false;
            }
        }
    }
    return true;
}

void printBoard(int board[MAX_N][MAX_N], int n) {
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            printf("%c ", (board[i][j] == 1) ? 'K' : '.');
        }
        printf("\n");
    }
}

int solutionCount = 0;

void solveAllKnights(int board[MAX_N][MAX_N], int n, int col, int fixedRow, int fixedCol, bool rowUsed[MAX_N]) {
    if(col == n) {
        if(solutionCount > 0) {
            printf("\n");  // Blank line between solutions
        }
        printBoard(board, n);
        solutionCount++;
        return;
    }
    
    if(col == fixedCol) {
        solveAllKnights(board, n, col + 1, fixedRow, fixedCol, rowUsed);
        return;
    }
    
    for(int row = 0; row < n; row++) {
        if(rowUsed[row]) continue;
        
        if(isSafe(board, n, row, col)) {
            board[row][col] = 1;
            rowUsed[row] = true;
            
            solveAllKnights(board, n, col + 1, fixedRow, fixedCol, rowUsed);
            
            board[row][col] = 0;
            rowUsed[row] = false;
        }
    }
}

int main() {
    int n, fixedRow, fixedCol;
    int board[MAX_N][MAX_N] = {0};
    bool rowUsed[MAX_N] = {false};
    
    // Interactive input with prompts
    printf("Enter board size (n): ");
    scanf("%d", &n);
    printf("Enter fixed knight row (i): ");
    scanf("%d", &fixedRow);  
    printf("Enter fixed knight column (j): ");
    scanf("%d", &fixedCol);
    
    // Validate input
    if(fixedRow < 0 || fixedRow >= n || fixedCol < 0 || fixedCol >= n) {
        printf("No solution\n");
        return 0;
    }
    
    // Place fixed knight
    board[fixedRow][fixedCol] = 1;
    rowUsed[fixedRow] = true;
    solutionCount = 0;
    
    // Find all solutions
    solveAllKnights(board, n, 0, fixedRow, fixedCol, rowUsed);
    
    // If no solutions found
    if(solutionCount == 0) {
        printf("No solution\n");
    }
    
    return 0;
}
