#include <iostream>
#include <vector>

using namespace std;

class NQueens {
    int n;
    vector<vector<int>> board;
    int solutionCount = 0;

public:
    // Constructor
    NQueens(int size) {
        n = size;
        board.resize(n, vector<int>(n, 0));
    }

    // Check if queen placement is safe
    bool isSafe(int row, int col) {

        // Check left side row
        for (int i = 0; i < col; i++) {
            if (board[row][i] == 1)
                return false;
        }

        // Check upper-left diagonal
        for (int i = row, j = col;
             i >= 0 && j >= 0;
             i--, j--) {

            if (board[i][j] == 1)
                return false;
        }

        // Check lower-left diagonal
        for (int i = row, j = col;
             i < n && j >= 0;
             i++, j--) {

            if (board[i][j] == 1)
                return false;
        }

        return true;
    }

    // Print one solution
    void printBoard() {

        cout << "\nSolution "
             << ++solutionCount << ":\n\n";

        for (int i = 0; i < n; i++) {

            for (int j = 0; j < n; j++) {

                cout << board[i][j] << " ";
            }

            cout << endl;
        }
    }

    // Solve using Backtracking
    void solve(int col) {

        // If all queens placed
        if (col == n) {

            printBoard();
            return;
        }

        // Try every row
        for (int row = 0; row < n; row++) {

            if (isSafe(row, col)) {

                // Place queen
                board[row][col] = 1;

                // Recur for next column
                solve(col + 1);

                // Backtrack
                board[row][col] = 0;
            }
        }
    }

    // Display total solutions
    void totalSolutions() {

        if (solutionCount == 0)
            cout << "\nNo Solution Exists!\n";
        else
            cout << "\nTotal Solutions: "
                 << solutionCount << endl;
    }
};

int main() {

    int n;

    cout << "Enter value of N: ";
    cin >> n;

    NQueens q(n);

    // Find all solutions
    q.solve(0);

    // Print total count
    q.totalSolutions();

    return 0;
}