#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <iomanip>

#define SIZE 9

// Predefined easy puzzles and their solutions
std::vector<std::vector<std::vector<int>>> easyPuzzles = {
    {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    },
    // Add more easy puzzles here
};

std::vector<std::vector<std::vector<int>>> easySolutions = {
    {
        {5, 3, 4, 6, 7, 8, 9, 1, 2},
        {6, 7, 2, 1, 9, 5, 3, 4, 8},
        {1, 9, 8, 3, 4, 2, 5, 6, 7},
        {8, 5, 9, 7, 6, 1, 4, 2, 3},
        {4, 2, 6, 8, 5, 3, 7, 9, 1},
        {7, 1, 3, 9, 2, 4, 8, 5, 6},
        {9, 6, 1, 5, 3, 7, 2, 8, 4},
        {2, 8, 7, 4, 1, 9, 6, 3, 5},
        {3, 4, 5, 2, 8, 6, 1, 7, 9}
    },
    // Add corresponding solutions here
};

// Similarly, define mediumPuzzles, mediumSolutions, hardPuzzles, hardSolutions

class Sudoku {
private:
    std::vector<std::vector<int>> board;
    std::vector<std::vector<int>> solution;

public:
    Sudoku(const std::vector<std::vector<int>>& puzzle, const std::vector<std::vector<int>>& sol)
        : board(puzzle), solution(sol) {}

    void displayBoard() {
        std::cout << "\n--------- Welcome to Sudoku ---------\n";
        std::cout << "Rules:\n";
        std::cout << "- Fill numbers from 1 to 9.\n";
        std::cout << "- No repetition in rows, columns, or 3x3 boxes.\n";
        std::cout << "- Enter -1 as row to view solution and quit.\n";
        std::cout << "-------------------------------------\n\n";

        for (int i = 0; i < SIZE; ++i) {
            if (i % 3 == 0 && i != 0)
                std::cout << "------+-------+------\n";

            for (int j = 0; j < SIZE; ++j) {
                if (j % 3 == 0 && j != 0)
                    std::cout << "|";

                std::cout << std::setw(2)
                          << (board[i][j] == 0 ? '.' : board[i][j]);
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

    void displaySolution() {
        std::cout << "\n--------- Sudoku Solution ---------\n";
        for (int i = 0; i < SIZE; ++i) {
            if (i % 3 == 0 && i != 0)
                std::cout << "------+-------+------\n";

            for (int j = 0; j < SIZE; ++j) {
                if (j % 3 == 0 && j != 0)
                    std::cout << "|";

                std::cout << std::setw(2) << solution[i][j];
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

    bool isValidMove(int row, int col, int num) {
        for (int i = 0; i < SIZE; ++i) {
            if (board[row][i] == num || board[i][col] == num)
                return false;
        }

        int startRow = row - row % 3;
        int startCol = col - col % 3;

        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[startRow + i][startCol + j] == num)
                    return false;

        return true;
    }

    void playGame() {
        auto start = std::chrono::steady_clock::now();

        while (true) {
            displayBoard();
            int row, col, num;
            std::cout << "Enter row (1-9), column (1-9), number(1-9) or -1 for solution: ";
            std::cin >> row;

            if (row == -1) {
                std::cout << "Here is the solution:\n";
                displaySolution();
                break;
            }

            std::cin >> col >> num;
            row--; col--;

            if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || num < 1 || num > 9) {
                std::cout << "Invalid input. Please enter numbers between 1 and 9.\n";
                continue;
            }

            if (board[row][col] != 0) {
                std::cout << "Cell is already filled. Please try again.\n";
            }
            else if (!isValidMove(row, col, num)) {
                std::cout << "Invalid move! Try again...\n";
            }
            else {
                board[row][col] = num;

                // Check if the board matches the solution
                if (board == solution) {
                    auto end = std::chrono::steady_clock::now();
                    std::chrono::duration<double> elapsed_seconds = end - start;
                    std::cout << "Congratulations! You nailed it!\n";
                    std::cout << "Time taken: " << elapsed_seconds.count() << " seconds\n";
                    break;
                }
            }
        }
    }
};

int main() {
    srand(time(0));

    std::cout << "Welcome to Sudoku!\n";
    std::cout << "Select the difficulty level:\n1. Easy\n2. Medium\n3. Hard\n";
    int choice;
    std::cin >> choice;

    std::vector<std::vector<int>> puzzle, solution;

    // Select puzzle based on the difficulty level
    switch (choice) {
        case 1:
            puzzle = easyPuzzles[0];
            solution = easySolutions[0];
            break;
        case 2:
            // Add Medium puzzles and solutions
            break;
        case 3:
            // Add Hard puzzles and solutions
            break;
        default:
            std::cout << "Invalid choice! Exiting...\n";
            return 0;
    }

    Sudoku game(puzzle, solution);
    game.playGame();

    return 0;
}
