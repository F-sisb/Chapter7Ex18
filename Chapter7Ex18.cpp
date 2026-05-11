/*
Programmer: Frank Sisbarro
Date: May 10 2026
Filename: Chapter7Ex16.cpp
Requirements:
Write a program that allows two players to play a game of tic-tac-toe.
Use a two-dimensional char array with three rows and three columns as the game board.
Each element of the array should be initialized with an asterisk (*).
The program should run a loop that does the following:
• Displays the contents of the board array.
• Allows player 1 to select a location on the board for an X. The program should ask the user to enter the row and column numbers.
• Allows player 2 to select a location on the board for an O. The program should ask the user to enter the row and column numbers.
• Determines whether a player has won, or a tie has occurred.
If a player has won, the program should declare that player the winner and end.
If a tie has occurred, the program should display an appropriate message and end.
Player 1 wins when there are three Xs in a row on the game board.
The Xs can appear in a row, in a column, or diagonally across the board.
Player 2 wins when there are three Os in a row on the game board.
The Os can appear in a row, in a column, or diagonally across the board.
A tie occurs when all of the locations on the board are full, but there is no winner.
1. Initialize the Game State
	1a. Create a 3 by 3 two-dimensional char array named board.
	1b. Use a nested loop to fill every cell in the board with an asterisk.
	1c. Create a boolean variable called gameActive and set it to True.
	1d. Create an integer variable called moveCount and set it to 0.
2. Start the Main Game Loop (Repeat while gameActive is True)
	2a. Display the current contents of the board array to the screen.
	2b. Determine which player is moving (Player 1 for X, Player 2 for O).
	2c. Prompt the user to enter a row number and a column number.
	2d. Check if the chosen cell is valid and currently contains an asterisk.
	2e. If the input is valid, place the player character (X or O) in the cell and increment moveCount.
	2f. If the input is invalid, display an error and ask the same player to try again.
3. Check Game Status After Each Move
	3a. Check all three rows to see if they contain three matching characters.
	3b. Check all three columns to see if they contain three matching characters.
	3c. Check both diagonals to see if they contain three matching characters.
	3d. If a match is found, set gameActive to False and declare the current player the winner.
	3e. If no winner is found and moveCount equals 9, set gameActive to False and declare a tie.
4. Finalize the Game
	4a. Display the final state of the board.
	4b. Print the final result message (Winner or Tie).
	4c. Exit the program.
*/

#include <iostream>

using namespace std;


void initializeBoard(char board[3][3]);
void displayBoard(char board[3][3]);
bool getPlayerInput(char board[3][3], char symbol, int playerNum);
bool checkWinner(char board[3][3], char symbol);
bool checkTie(int moves);

int main() {
    char board[3][3];
    int totalMoves = 0;
    bool gameFinished = false;

   
    initializeBoard(board);

    
    while (!gameFinished) {
        displayBoard(board);

        
        int playerNum = (totalMoves % 2 == 0) ? 1 : 2;
        char symbol = (playerNum == 1) ? 'X' : 'O';

        
        while (!getPlayerInput(board, symbol, playerNum)) {
            cout << "Invalid move! That spot is either taken or out of bounds. Try again." << endl;
        }

        totalMoves++;

       
        if (checkWinner(board, symbol)) {
            displayBoard(board);
            cout << "PLAYER " << playerNum << " (" << symbol << ") WINS!" << endl;
            gameFinished = true;
        }
        
        else if (checkTie(totalMoves)) {
            displayBoard(board);
            cout << "It's a TIE! The board is full." << endl;
            gameFinished = true;
        }
    }

    return 0;
}




void initializeBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = '*';
        }
    }
}


void displayBoard(char board[3][3]) {
    cout << "\n--- Current Board ---" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
    cout << "---------------------" << endl;
}




bool getPlayerInput(char board[3][3], char symbol, int playerNum) {
    int r, c;
    cout << "Player " << playerNum << " (" << symbol << "), enter row and column (0-2) separated by space: ";
    cin >> r >> c;

    
    if (r >= 0 && r < 3 && c >= 0 && c < 3 && board[r][c] == '*') {
        board[r][c] = symbol;
        return true;
    }
    return false;
}


bool checkWinner(char board[3][3], char s) {
 
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) || // Row
            (board[0][i] == s && board[1][i] == s && board[2][i] == s))   // Col
        {
            return true;
        }
    }
   
    if ((board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s))
    {
        return true;
    }
    return false;
}


bool checkTie(int moves) {
    return (moves >= 9);
}