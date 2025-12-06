#include <iostream>
#include <string>
#include <fstream>
#include <cmath>
#include <limits> //for the checking for integer input part.

using namespace std;

void loadBoardFromFile(string& filename, int board[9][9]);
void populateBoard(int numberInput, int board[9][9]);
bool isAvailable(int rowNum, int colNum, int digit, int board[9][9]);
void printBoard(int board[9][9]);
void initializeBoard(int board[9][9]);
bool isSolved();
bool isPreFilled(int row, int col);
void startMenu(int& userChoice, int board[9][9]);
bool solveSudoku(int board[9][9]);

int emptySpaces = 81;
int preFilledCount = 0; //To count how many pre given digits are there
int* preFilledPositions = nullptr; //Don't know what this is for yet though.

int main() {
    int board[9][9];
    string filename = "Sudoku.txt";

    int userInput = 0;

    cout << "\nWelcome to SUDOKU, have fun!\n";
    cout << "Numbers to the right of [ are pre given, you can't change them.\n";

    //initialize and populate the board, the initialize one might not be needed, might delete later
    initializeBoard(board);
    loadBoardFromFile(filename, board);

    printBoard(board);
    cout << "\nPlease enter 1 to start the game, 2 to see the solution, and 3 to exit the game:\n";
    cin >> userInput;
    startMenu(userInput, board);

    while(userInput != 9999 && !isSolved()) {
        //print the board and play round by round
        printBoard(board);
        cout << "Please enter which digit you want to change, in format row number, column number, and digit such as 316 to write 6 in row 3 column 6. Enter 9999 to quit.\n";
        cin >> userInput;
        cout << "\n"; //just for the aesthetics

        //For aesthetics, add some space between the curent board and the updated board
        for(int i = 0; i < 10; i++) {
            cout << "\n";
        }

        //when anything else then a integer was entered, an infinite loop triggered, so to fix it, I took and changed this code:
        //If the input is anything else than an integer, restart the while loop.
        if(cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please input an integer please.\n";
            continue;
        }

        populateBoard(userInput, board);
    }

    //Congratulate user if they solved it
    if(isSolved()) {
        cout << "CONGRATULATIONS! YOU SOLVED IT!\n";
    }

    //Bye Bye to the user
    else {
        cout << "Sad to see you go. Maybe next time?\n";
    }

    delete[] preFilledPositions; //clear up used memory.
    return 0;
}

//Populate the board from the file input, 0's mean blank space
void loadBoardFromFile(string& filename, int board[9][9]) {
    //Count how many empty spaces are there
    emptySpaces = 0;
    preFilledCount = 0;

    fstream inputStream;
    inputStream.open(filename);

    //loop to count how many pre given digits are there
    if(inputStream.is_open()) {
        for(int i = 0; i < 9; i++) {
            int rowData;
            inputStream >> rowData;
            for(int j = 0; j < 9; j++) {
                int currentDigit = (rowData / ((int) pow(10, 8 - j) ) % 10);
                if(currentDigit != 0) {
                    preFilledCount++;
                }
            }
        }
        inputStream.close(); //close the file so we can open again after this to start from the beginning again.
    }

    //create an array for the exact size of pre filled digits
    preFilledPositions = new int[preFilledCount];
    int currentIndex = 0; //track array index
    inputStream.open(filename);

    if(inputStream.is_open()){
        for(int row = 0; row<9; row++) {
            //go row by row, take one row from file, populate one row
            int inputRow;
            inputStream >> inputRow;

            for(int col = 0; col < 9; col++) {
                //finds that particular digit from the file row input data
                int tempDigit = (inputRow/((int)pow(10, 8-col)))%10;
                board[row][col] = tempDigit;

                if(tempDigit != 0) {
                    preFilledPositions[currentIndex] = (row + 1) * 10 + (col + 1);
                    currentIndex++;
                }

                else {
                    emptySpaces++;
                }
            }
        }
        inputStream.close(); //close the file as we don't need it anymore
    }

    else {
        cout << "File didn't open correctly, please fix and run the program again.\n";
    }
}

//Populate board based on user input
void populateBoard(int numberInput, int board[9][9]) {
    //check if user wants to exit, if so, no need for the stuff below.
    if(numberInput == 9999) {
        return;
    }

    //check if the row and column selections are correct, and the user isn't trying to enter blank space
    //Did more than needed, though simply I check so row number, column number, or the input digit isn't 0.
    else if(numberInput > 100 && numberInput < 1000 && ((numberInput/10)%10) != 0) {
        int rowNum = numberInput/100 - 1;
        int colNum = (numberInput/10) % 10 - 1;
        int digit = numberInput % 10;

        if(isPreFilled(rowNum, colNum)){
            cout << "You can't change a pre-filled slot. Try another position.\n";
            return;
        }

        //add number to the board if available, also decrease empty space amount.
        if(isAvailable(rowNum, colNum, digit, board)) {
            board[rowNum][colNum] = digit;
            if(digit == 0) {
                emptySpaces++;
            }
            else {
                emptySpaces--;
            }
        }
        else {
            cout << "This digit doesn't fit with the current numbers. Try another digit or change your old numbers. \n";
        }
    }
    else {
        cout << "You made a wrong entry. Please try again.\n";
    }

}

bool isAvailable(int rowNum, int colNum, int digit, int board[9][9]) {

    //If already a number exists, check if pre filled or not. If pre filled, return false, if not, user can change it, so true.
    if(board[rowNum][colNum] != 0) {
        if(isPreFilled(rowNum, colNum)) {
            return false;
        }
    }

    //Check if user tries to write the same number on top of itself. Can cause blank space count problems.
    if(board[rowNum][colNum] == digit) {
        cout << "You can't write the same number on top of itself. Try another digit";
        return false;
    }

    if(digit == 0) { // Make sure trying to input 0 doesn't cause problems.
        return true;
    }

    //If same number exists on the same row/column
    for(int i = 0; i < 9; i++) {
        if(board[i][colNum] == digit || board[rowNum][i] == digit) {
            return false;
        }
    }

    //Logic described in logbook. Allows to check subgrid
    int startRow = (rowNum/3) * 3;
    int startCol = (colNum/3) * 3;
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(board[startRow + i][startCol + j] == digit) {
                return false;
            }
        }
    }

    return true;
}



//set all board tiles to 0 just in case
void initializeBoard(int board[9][9]) {
     for(int i = 0; i < 9; i++) {
        for(int j = 0; j < 9; j++) {
            board[i][j] = 0;
        }
    }
}

//simple check if the game is solved
bool isSolved() {
    if (emptySpaces == 0) {
        return true;
    }
    return false;
}

//check if the position was given prefilled
bool isPreFilled(int row, int col) {
    int position = (row + 1) * 10 + (col + 1);
    for(int i = 0; i < preFilledCount; i++) {
        if(preFilledPositions[i] == position) {
            return true;
        } 
    }
    return false;
}

//New implementation inspired by AI 
//Also updated for pre filled as well
void printBoard(int board[9][9]) {
    cout << "   1 2 3   4 5 6   7 8 9\n";
    cout << " +-------+-------+-------+\n";

    for(int i = 0; i < 9; i++) {
        cout << i + 1 << "|";
        for(int j = 0; j < 9; j++) {
            //if blank space, put . instead of 0
            if(board[i][j] == 0) {
                cout << " .";
            }

            //If pre given
            else if (isPreFilled(i, j)) {
                cout << "[" << board[i][j]; 
            }

            //If user inputted
            else {
                cout << " " << board[i][j];
            }

            if(j == 2 || j == 5) {
                cout << " |";
            }
        }
        cout << " |\n";
        if(i==2 || i == 5) {
            cout << " +-------+-------+-------+\n";
        }
    }
    cout << " +-------+-------+-------+\n";
    //design explained in logbook.
}

//Old printBoard function
/*void printBoard(int board[9][9]) {
    cout << " ";
    //print the column indices
    for(int i = 1; i < 10; i++) {
        cout << i;
    }
    cout << "\n";

    for(int j = 0; j < 9; j++) {
        //print the column indices
        cout << (j+1);
        for(int k = 0; k < 9; k++) {
            cout << board[j][k];
        }
        cout << "\n";
    }
}
*/

void startMenu(int& userChoice, int board[9][9]) {
    if(userChoice == 1) {
        return;
    }

    else if(userChoice == 2) {
        if(solveSudoku(board)) {
            //printBoard(board);
        }
        else {
            cout << "Sudoku not solveable.";
        }
        cout << "Please enter 1 to play the game, or 3 to exit:\n";
        cin >> userChoice;
        startMenu(userChoice, board);
    }

    else if(userChoice == 3) {
        userChoice = 9999;
        return;
    }

    else {
        cout << "You made an incorrect selection. Please choose 1 to start the game, 2 to see the solution, 3 to exit.\n";
        cin >> userChoice;
        startMenu(userChoice, board);
    }
}

bool solveSudoku(int board[9][9]) {
    for(int i = 0; i < 9; i++) {
        for(int j = 0; j < 9; j++) {
            if(board[i][j] == 0) {
                for(int k = 1; k < 10; k++){
                    if(isAvailable(i, j, k, board)) {
                        board[i][j] = k;
                    }
                    if(solveSudoku(board)) {
                        return true;
                    }
                    else {
                        board[i][j] = 0;
                    }
                }
                return false;
            }
        }
    }
    printBoard(board);
    return true;
}