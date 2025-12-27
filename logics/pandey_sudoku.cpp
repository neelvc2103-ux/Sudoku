#include "sudoku.h"
// Implement the ReplaceCharacterFile Member Function from testing AI Codes

sudoku::sudoku()
{
               // constructor
}
//To do: Complete Sudoku Whole designed

//PrintBoard is complemented
void sudoku::printBoard(unsigned char board[MAXROW][MAXCOLUMN]) { // https://stackoverflow.com/questions/8767166/passing-a-2d-array-to-a-c-function/17569578#17569578
    // Open the file in read mode
    formatObject.clearScreen();
    string puzzleOutput;
    std::ifstream file(filename);
    if (!file.is_open())
        std::cout << "failed to open " << filename << '\n';
    else{
            std::cout<<"\n\n\n\n\n";
            int lineCount=0;
            string holder;
            for(int i=0; i<37;i++)
            {
                getline(file, puzzleOutput);
                if(lineCount==2||lineCount==(2+(4*((i-1)/4))))
                {
                    for(int j=0;j<9; j++)
                    {
                        holder = board[(i-1)/4][j]; // value to print from puzzle
                        puzzleOutput.replace((5+(j*10)),1,holder); // syntax: position, amount of characters to replace with, replacing character
                    }
                }
//              formatObject.setColor(GREEN);
//              std::cout <<std::setw(150)<<puzzleOutput<<std::endl;
//              formatObject.setColor(RESET_COLOR);
// Replace this with a for loop which would allow me to replace the individual components text color
                std::cout<<std::setw(65);
                for(char i=0; i<=puzzleOutput.length(); i++)
                {
                    bool condition = puzzleOutput[i]=='1'||puzzleOutput[i]=='2'||puzzleOutput[i]=='3'||puzzleOutput[i]=='4'||puzzleOutput[i]=='5'||puzzleOutput[i]=='6'||puzzleOutput[i]=='7'||puzzleOutput[i]=='8'||puzzleOutput[i]=='9';
                    if(condition){
                        formatObject.setColor(GREEN);
                        std::cout<<puzzleOutput[i];
                        formatObject.setColor(RESET_COLOR);
                    }
                    else if(puzzleOutput[i]=='?'){
                        formatObject.setColor(RED);
                        std::cout<<puzzleOutput[i];
                        formatObject.setColor(RESET_COLOR);
                    }
                    else{
                        formatObject.setColor(DARKGRAY);
                        std::cout<<puzzleOutput[i];
                        formatObject.setColor(RESET_COLOR);
                    }
                }
                std::cout<<std::endl;
                lineCount++;
            }
    }
}

bool sudoku::isSolvedCompletely(unsigned char board[MAXROW][MAXCOLUMN], unsigned char solution[MAXROW][MAXCOLUMN]){
    for (int row = 0; row < MAXROW; row++)
        for (int col = 0; col < MAXCOLUMN; col++)
            if (board[row][col] == '?' || solution[row][col] != board[row][col])
                return false;

    return true;
}

//move validation member
bool sudoku::isSafe(unsigned char board[MAXROW][MAXCOLUMN], unsigned char row, unsigned char col, unsigned char num) {
    // Check if 'num' is already in the same row
    for (unsigned char i = 0; i < MAXROW; i++){
        if (board[row][i] == num){
               return false;
           }
        }
    // Check if 'num' is already in the same column
    for (unsigned char i = 0; i < MAXCOLUMN; i++){
        if (board[i][col] == num){
            return false;
            }
        }
    // Check if 'num' is already in the same 3x3 box
    int boxRowStart = 3*(row/3); //get if it is the 0,1 or 2 3x3 square then *3
    int boxColStart = 3*(col/3);
    for (char i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (board[i + boxRowStart][j + boxColStart] == num){
                return false;
            }
        }
    }
    return true;
}

void sudoku::replaceElement(unsigned char arr[MAXROW][MAXCOLUMN], unsigned char rowChar, unsigned char colChar, unsigned char newChar){
    int row = rowChar - '0'; // Note: converts char into integer equivalent
    int col = colChar - '0';

    if (row >= 0 && row < MAXROW && col >= 0 && col < MAXCOLUMN) {
        arr[row][col] = newChar;
    } else {
        cout << "Invalid row or column character!" << endl;
    }
 }

void sudoku::start(unsigned char board[MAXROW][MAXCOLUMN]){
    //int ch;
    unsigned char num, row, col;
    while(true){
        formatObject.clearScreen();
        printBoard(board);
        cout << endl << endl;
        cout << "Unable to solve? Enter 0 as row, col and number to view the solved sudoku."<<endl;
        cout << "Enter row: "<<endl;
        cin >> row;
        cout << "Enter column: "<<endl;
        cin >> col;
        cout << "Enter number: "<<endl;
        cin >> num;

        if(row == '0' && col == '0' && num == '0'){
            printBoard(solution1);
            cout << endl;
            cout << "Better luck next time!!!" << endl;
            system("pause");
            break;
        }
        if (isSolvedCompletely(board, solution1))
            break;
        row--;
        col--;
        if (!isSafe(board, row, col, num)) {
            cout << "Invalid move. Try again." << endl;
            continue;
        }
        //board[row][col] = num;
        replaceElement(board, row, col, num);
    }

    // Check if the user has solved it correctly or not
    bool solved = true;
    for (unsigned char i = 0; i < MAXROW; i++) {
        for (unsigned char j = 0; j < MAXCOLUMN; j++) {
            if (board[i][j] == '?' ) {
                solved = false;
                break;
            }
        }
    }

    if (solved) {
        cout << "Congratulations! You have solved the puzzle." << endl;
        printBoard(board);
    }
    else {
        cout << "Puzzle not solved. Better luck next time." << endl;
    }
}

void sudoku::mainMenu()
{
    string sudokuMainMenuGameOption1 = "1.) Start the game";
    string sudokuMainMenuGameOption2 = "3.) Exit to main menu";
    formatObject.clearScreen(); // clears the screen

    formatObject.fileTextCenter(formatObject.sudokuWelcomeMessageFilePath);
    formatObject.ShowConsoleCursor(false);

    int selectedOption = 0; // Start with the first option selected
    const int totalOptions = 2; // There are 2 options in the menu
    formatObject.ShowConsoleCursor(false);
    while (true) {
        // Highlight the selected option
        formatObject.clearScreen();  // Clear the screen to refresh the menu
        formatObject.setColor(RESET_COLOR);  // Reset to normal color
        formatObject.fileTextCenter(formatObject.sudokuWelcomeMessageFilePath);

        cout << "\n\n\n\n\n\n\n\n"; // temporary fix for maintaining space vertically;
        formatObject.leftPaddedText(80, "--------------------------------------------");
        formatObject.leftPaddedText(80, "--------------------------------------------");

        for (int i = 0; i < totalOptions; ++i) {
            if (i == selectedOption) {
                // Highlight the selected option
                formatObject.setColor(GREEN);  // Use green for highlighting
                cout<<"    ";
            } else {
                formatObject.setColor(RESET_COLOR);  // Reset to normal color
                cout << "  ";
            }

            // Print the options and box

            if (i == 0) {formatObject.leftPaddedText(90, sudokuMainMenuGameOption1);}
            else if (i == 1) {formatObject.leftPaddedText(90, sudokuMainMenuGameOption2);}
        }
        formatObject.setColor(RESET_COLOR);
        formatObject.leftPaddedText(80, "--------------------------------------------");
        formatObject.leftPaddedText(80, "--------------------------------------------");

        // Wait for user input (W, S for navigation, Enter for selection)
        char userInput = _getch(); // Capture a keypress

        if (userInput == 'w' || userInput == 'W') {
            // Move up
            selectedOption = (selectedOption - 1 + totalOptions) % totalOptions;
        } else if (userInput == 's' || userInput == 'S') {
            // Move down
            selectedOption = (selectedOption + 1) % totalOptions;
        } else if (userInput == 13) { // 'Enter' key is pressed (ASCII 13)
            if (selectedOption == 2) {
                // Exit the game
                cout << "Exiting game..." << endl;
                formatObject.ShowConsoleCursor(true);
                exit(0);
            } else {
                // Execute the selected option
                selectedOption = selectedOption + 1; // Set the chosen option
                formatObject.ShowConsoleCursor(true);
                break; // Exit the loop and start the selected game
            }
        }
    }
    if(selectedOption==1){start(puzzle1);} // randomly choose a puzzle from choices if possible


//system("pause"); used this for debugging purposes and testing purposes
}

void sudoku::rules()
{
    //rules and how to play implementation here
}

sudoku::~sudoku()
{
    //dtor
}