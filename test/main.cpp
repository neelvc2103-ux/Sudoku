#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
#include <conio.h>
#include <windows.h>

#define RESET_COLOR (7 | 8<<4)        // Light Gray
#define RED 4                // Dark Red
#define GREEN (10 |8<<4)             // Bright Green
#define YELLOW 14            // Yellow
#define BLUE 1               // Dark Blue
#define CYAN 3               // Aqua (Cyan-like)
#define LIGHTGRAY 7          // Light Gray
#define BROWN 6              // Brown/Yellowish
#define WHITE 15             // Bright White
#define LIGHTBLUE 9          // Bright Blue
#define DARKGRAY 8           // Dark Gray

unsigned int consoleWidth=0; // columns
unsigned int consoleHeight=0; // rows
using namespace std;

string emptyBoard = "resources/sudokuBoardEmpty.txt";
string sudokuWelcomeMessageFilePath = "resources/sudokuMainTitle.txt";

void GetConsoleSize(int &width, int &height) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    } else {
        width = 0;
        height = 0;
    }
}

GetConsoleSize(consoleWidth, consoleHeight);

void setConsoleBackgroundGray() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD count;
    DWORD cellCount;

    // Set the background to gray with white text temporarily
    SetConsoleTextAttribute(hConsole, 7 | (8 << 4));  // Foreground light gray, background dark gray

    if (GetConsoleScreenBufferInfo(hConsole, &csbi)) {
        cellCount = csbi.dwSize.X * csbi.dwSize.Y;
        COORD homeCoords = { 0, 0 };

        FillConsoleOutputCharacter(hConsole, ' ', cellCount, homeCoords, &count);
        FillConsoleOutputAttribute(hConsole, csbi.wAttributes, cellCount, homeCoords, &count);
        SetConsoleCursorPosition(hConsole, homeCoords);
    }
}

void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

vector<string> loadBoard(const string& filename) {
    vector<string> board;
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        board.push_back(line);
    }
    return board;
}

void loadPuzzle(vector<string>& board, const vector<vector<char>>& puzzle) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            int line = 2 + row * 4;
            int charIndex = 5 + col * 10;
            if (puzzle[row][col] != '0') {
                board[line][charIndex] = puzzle[row][col];
            }
        }
    }
}

vector<vector<bool>> buildFixedMap(const vector<vector<char>>& puzzle) {
    vector<vector<bool>> fixed(9, vector<bool>(9, false));
    for (int row = 0; row < 9; row++)
        for (int col = 0; col < 9; col++)
            if (puzzle[row][col] != '0')
                fixed[row][col] = true;
    return fixed;
}

void showCursor(vector<string>& board, int row, int col) {
    int line = 2 + row * 4;
    int charIndex = 5 + col * 10;
    if (line < board.size() && charIndex < board[line].size()) {
        if (board[line][charIndex] == '?') {
            board[line][charIndex] = 'X';
        }
    }
}

void printBoard(const vector<string>& board) {
    system("cls");
    cout << "\n\n\n\n\n\n\n";
    for (const auto& line : board) {
        cout << setw(65);
        for (char c : line) {
            if (c == 'X') {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10 | (8 << 4));  // Green on Dark Gray background
                cout << c;
            } else if (c >= '1' && c <= '9') {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 15 | (1 << 4));  // White on Blue background
                cout << c;
            } else if (c == '?') {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 4 | (0 << 4));   // Red on Black
                cout << c;
            } else {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7 | (0 << 4));   // Light gray on Black
                cout << c;
            }
        }
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);  // Reset after each line
        cout << endl;
    }
}

void moveCursor(int& row, int& col, int dRow, int dCol, const vector<vector<bool>>& fixed) {
    int newRow = row;
    int newCol = col;
    do {
        newRow += dRow;
        newCol += dCol;
        if (newRow < 0 || newRow > 8 || newCol < 0 || newCol > 8) return;
    } while (fixed[newRow][newCol]);
    row = newRow;
    col = newCol;
}

bool checkWin(const vector<string>& board) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            int line = 2 + row * 4;
            int charIndex = 5 + col * 10;
            char c = board[line][charIndex];
            if (c == '?' || c == 'X') {
                return false;
            }
        }
    }
    return true;
}

void fileTextCenter(const string& filePath)
{
    ifstream file(filePath);
    if (!file.is_open()) {
        cout << "Failed to open file: " << filePath << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        int lineLength = line.length();
        if (lineLength < consoleWidth) {
            int padding = (consoleWidth - lineLength) / 2;
            cout << string(padding, ' ') << line << endl;
        } else {
            cout << line << endl;
        }
    }

    file.close();
}

void start()
{
    vector<string> board = loadBoard("sudokuBoardEmpty.txt");
    vector<vector<char>> puzzle = {
        {'5','3','0','0','7','0','0','0','0'},
        {'6','0','0','1','9','5','0','0','0'},
        {'0','9','8','0','0','0','0','6','0'},
        {'8','0','0','0','6','0','0','0','3'},
        {'4','0','0','8','0','3','0','0','1'},
        {'7','0','0','0','2','0','0','0','6'},
        {'0','6','0','0','0','0','2','8','0'},
        {'0','0','0','4','1','9','0','0','5'},
        {'0','0','0','0','8','0','0','7','9'}
    };

    loadPuzzle(board, puzzle);
    vector<vector<bool>> fixed = buildFixedMap(puzzle);

    int row = 0, col = 0;
    if (fixed[row][col]) moveCursor(row, col, 0, 1, fixed);

    while (true) {
        vector<string> tempBoard = board;
        showCursor(tempBoard, row, col);
        printBoard(tempBoard);

        if (checkWin(board)) {
            cout << "\nCongratulations! You've completed the Sudoku!" << endl;
            break;
        }

        cout << "Use Arrow Keys or WASD to move, 1-9 to input, Q to quit." << endl;
        int ch = _getch();

        if (ch == 224) {
            ch = _getch();
            switch (ch) {
                case 72: moveCursor(row, col, -1, 0, fixed); break;
                case 80: moveCursor(row, col, 1, 0, fixed); break;
                case 75: moveCursor(row, col, 0, -1, fixed); break;
                case 77: moveCursor(row, col, 0, 1, fixed); break;
            }
        } else if (ch == 'w' || ch == 'W') {
            moveCursor(row, col, -1, 0, fixed);
        } else if (ch == 's' || ch == 'S') {
            moveCursor(row, col, 1, 0, fixed);
        } else if (ch == 'a' || ch == 'A') {
            moveCursor(row, col, 0, -1, fixed);
        } else if (ch == 'd' || ch == 'D') {
            moveCursor(row, col, 0, 1, fixed);
        } else if (ch >= '1' && ch <= '9') {
            int line = 2 + row * 4;
            int charIndex = 5 + col * 10;
            if (!fixed[row][col]) board[line][charIndex] = ch;
        } else if (ch == 'q' || ch == 'Q') {
            break;
        }
    }
}

void leftPaddedText(int padLength, const string& lineToPrint)
{
    cout << string(padLength, ' ') << lineToPrint << endl;
}
void clearScreen()
{
    system("cls");
}

void credits(){
    string sudokuMainMenuGameOption1 = "1.) patrojik.com";
    string sudokuMainMenuGameOption2 = "2.) stackoverflow";
    string sudokuMainMenuGameOption3 = "3.) ChatGpt";
    string sudokuMainMenuGameOption4 = "4.) geeksforgeeks";
    string sudokuMainMenuGameOption5 = "5.) Exit the game";

    clearScreen();  // Clean slate
    fileTextCenter(sudokuWelcomeMessageFilePath);

    int selectedOption = 0;
    const int totalOptions = 5;

    while (true) {
        clearScreen();  // Redraw the menu on top of gray background
        fileTextCenter(sudokuWelcomeMessageFilePath);

        cout << "\n\n\n\n\n\n\n\n";  // Vertical spacing

        leftPaddedText(80, "--------------------------------------------");
        leftPaddedText(80, "--------------------------------------------");

        for (int i = 0; i < totalOptions; ++i) {
            if (i == selectedOption) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);  // Green text
                cout << "    ";
            } else {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);   // Light gray text
                cout << "  ";
            }

            if (i == 0) {
                leftPaddedText(90, sudokuMainMenuGameOption1);
            } else if (i == 1) {
                leftPaddedText(90, sudokuMainMenuGameOption2);
            }  else if (i == 2) {
                leftPaddedText(90, sudokuMainMenuGameOption3);
            } else if (i == 3) {
                leftPaddedText(90, sudokuMainMenuGameOption4);
            } else if (i == 4) {
                leftPaddedText(90, sudokuMainMenuGameOption5);
            }


        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);  // Reset color
        leftPaddedText(80, "--------------------------------------------");
        leftPaddedText(80, "--------------------------------------------");

        char userInput = _getch();

        if (userInput == 'w' || userInput == 'W') {
            selectedOption = (selectedOption - 1 + totalOptions) % totalOptions;
        } else if (userInput == 's' || userInput == 'S') {
            selectedOption = (selectedOption + 1) % totalOptions;
        } else if (userInput == 13) {  // ENTER
            if (selectedOption == 4) {
                cout << "Exiting game..." << endl;
                exit(0);
            } else {
                break;  // Proceed to game
            }
        }
    }
}

int main() {
    ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);  // Maximize the console
    //setConsoleBackgroundGray();  // Fill background gray ONCE at the start

    string sudokuMainMenuGameOption1 = "1.) Start the game";
    string sudokuMainMenuGameOption2 = "2.) credits";
    string sudokuMainMenuGameOption3 = "3.) Exit to main menu";

    clearScreen();  // Clean slate
    fileTextCenter(sudokuWelcomeMessageFilePath);

    int selectedOption = 0;
    const int totalOptions = 3;

    while (true) {
        clearScreen();  // Redraw the menu on top of gray background
        fileTextCenter(sudokuWelcomeMessageFilePath);

        cout << "\n\n\n\n\n\n\n\n";  // Vertical spacing

        leftPaddedText(80, "--------------------------------------------");
        leftPaddedText(80, "--------------------------------------------");

        for (int i = 0; i < totalOptions; ++i) {
            if (i == selectedOption) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);  // Green text
                cout << "    ";
            } else {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);   // Light gray text
                cout << "  ";
            }

            if (i == 0) {
                leftPaddedText(90, sudokuMainMenuGameOption1);
            } else if (i == 1) {
                leftPaddedText(90, sudokuMainMenuGameOption2);
            }
            else if (i == 2) {
                leftPaddedText(90, sudokuMainMenuGameOption3);
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);  // Reset color
        leftPaddedText(80, "--------------------------------------------");
        leftPaddedText(80, "--------------------------------------------");

        char userInput = _getch();

        if (userInput == 'w' || userInput == 'W') {
            selectedOption = (selectedOption - 1 + totalOptions) % totalOptions;
        } else if (userInput == 's' || userInput == 'S') {
            selectedOption = (selectedOption + 1) % totalOptions;
        } else if (userInput == 13) {  // ENTER
            if (selectedOption == 2) {
                cout << "Exiting game..." << endl;
                exit(0);
            } else {
                break;  // Proceed to game
            }
        }
    }

    if (selectedOption == 0) {
        start();  // Launch your sudoku game logic
    }
    else if (selectedOption == 1) {
        credits();  // Launch your credits
    }

    return 0;
}
