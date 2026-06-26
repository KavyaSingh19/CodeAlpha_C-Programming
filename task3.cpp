#include <iostream>

using namespace std;

// Define the size of the Sudoku grid
const int N = 9;

// Function to print the Sudoku grid with basic formatting
void printGrid(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        if (row % 3 == 0 && row != 0) {
            cout << "-----------------------\n";
        }
        for (int col = 0; col < N; col++) {
            if (col % 3 == 0 && col != 0) {
                cout << " | ";
            }
            if (grid[row][col] == 0) {
                cout << ". "; // Print dot for empty spaces
            } else {
                cout << grid[row][col] << " ";
            }
        }
        cout << endl;
    }
}

// Function to check if it's safe to place a number in a specific cell
bool isSafe(int grid[N][N], int row, int col, int num) {
    // 1. Check if the number already exists in the same row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) {
            return false;
        }
    }

    // 2. Check if the number already exists in the same column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num) {
            return false;
        }
    }

    // 3. Check if the number exists in the 3x3 subgrid
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }

    // If all checks pass, it is safe to place the number
    return true;
}

// Main backtracking algorithm to solve the Sudoku
bool solveSudoku(int grid[N][N]) {
    int row = -1;
    int col = -1;
    bool isEmpty = false;

    // Find the first empty cell (represented by 0)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                row = i;
                col = j;
                isEmpty = true;
                break;
            }
        }
        if (isEmpty) {
            break;
        }
    }

    // If no empty cell is found, the puzzle is solved!
    if (!isEmpty) {
        return true;
    }

    // Try placing numbers 1 through 9 in the empty cell
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            // Make a tentative assignment
            grid[row][col] = num;

            // Recursively try to solve the rest of the grid
            if (solveSudoku(grid)) {
                return true;
            }

            // If it leads to a dead end, backtrack (reset the cell to 0)
            grid[row][col] = 0;
        }
    }

    // Trigger backtracking to the previous cell
    return false;
}

int main() {
    // 0 represents empty cells in the Sudoku grid
    int grid[N][N] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    cout << "===========================\n";
    cout << "      SUDOKU PUZZLE        \n";
    cout << "===========================\n";
    printGrid(grid);
    cout << "\nSolving...\n\n";

    if (solveSudoku(grid)) {
        cout << "===========================\n";
        cout << "      SOLUTION FOUND!      \n";
        cout << "===========================\n";
        printGrid(grid);
    } else {
        cout << "No solution exists for the given Sudoku grid.\n";
    }

    return 0;
}