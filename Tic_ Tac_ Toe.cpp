#include <iostream>
#include <string>
using namespace std;

// Function to display the game board
void displayBoard(char board[3][3]) {
    cout << "\n";
    cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << endl;
    cout << "---+---+---" << endl;
    cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << endl;
    cout << "---+---+---" << endl;
    cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << endl;
    cout << "\n";
}

// Function to check if a player has won
bool checkWin(char board[3][3], char player) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return true;
        }
    }

    // Check columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return true;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return true;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return true;
    }

    return false;
}

// Function to check if the board is full (tie game)
bool checkTie(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                return false;  // Found an empty space, game not tied yet
            }
        }
    }
    return true;  // No empty spaces, it's a tie
}

int main() {

    char board[3][3];
    string player1Name;
    string player2Name;
    int row, col;
    int moveCount = 0;
    char currentPlayer;
    bool gameOver = false;
    char playAgain;

    cout << "=================================" << endl;
    cout << "     WELCOME TO TIC-TAC-TOE!     " << endl;
    cout << "=================================" << endl;


    cout << "Enter Player 1's name (X): ";
    getline(cin, player1Name);
    cout << "Enter Player 2's name (O): ";
    getline(cin, player2Name);


    do {

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                board[i][j] = ' ';
            }
        }

        moveCount = 0;
        gameOver = false;
        currentPlayer = 'X';

        cout << "\n" << player1Name << " (X) vs " << player2Name << " (O)" << endl;
        cout << "Here's the board with position numbers:" << endl;
        cout << " 1 | 2 | 3 " << endl;
        cout << "---+---+---" << endl;
        cout << " 4 | 5 | 6 " << endl;
        cout << "---+---+---" << endl;
        cout << " 7 | 8 | 9 " << endl;
        cout << "\nEnter the number of the cell where you want to place your mark.\n";


        while (!gameOver) {

            displayBoard(board);


            if (currentPlayer == 'X') {
                cout << player1Name << "'s turn (X)" << endl;
            } else {
                cout << player2Name << "'s turn (O)" << endl;
            }


            int position;
            cout << "Enter position (1-9): ";
            cin >> position;


            if (position < 1 || position > 9) {
                cout << "Invalid position! Please enter a number between 1 and 9." << endl;
                continue;
            }


            row = (position - 1) / 3;
            col = (position - 1) % 3;


            if (board[row][col] != ' ') {
                cout << "That cell is already taken! Choose another one." << endl;
                continue;
            }


            board[row][col] = currentPlayer;
            moveCount++;


            if (checkWin(board, currentPlayer)) {
                displayBoard(board);


                if (currentPlayer == 'X') {
                    cout << "🎉 " << player1Name << " wins! Congratulations! 🎉" << endl;
                } else {
                    cout << "🎉 " << player2Name << " wins! Congratulations! 🎉" << endl;
                }

                gameOver = true;
            }

            else if (checkTie(board)) {
                displayBoard(board);
                cout << "It's a tie! Well played both players! 🤝" << endl;
                gameOver = true;
            }


            if (!gameOver) {
                if (currentPlayer == 'X') {
                    currentPlayer = 'O';
                } else {
                    currentPlayer = 'X';
                }
            }
        }


        cout << "\nDo you want to play again? (y/n): ";
        cin >> playAgain;


        if (playAgain != 'y' && playAgain != 'Y' && playAgain != 'n' && playAgain != 'N') {
            cout << "Invalid input. Please enter 'y' or 'n': ";
            cin >> playAgain;
        }


        cin.ignore();

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "\n=================================" << endl;
    cout << "      Thanks for playing!         " << endl;
    cout << "=================================" << endl;

    return 0;
}
