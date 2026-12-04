#include <iostream>
#include <limits>
using namespace std;

// Function declarations
void initializeBoard(char board[3][3]); //Creates a borad
void displayBoard(char board[3][3]); //Displays the board
bool checkWinner(char board[3][3]); //Checks if there is a win
bool isDraw(char board[3][3]); //Checks if there is a draw
void playGame(); //Runs the game.


// 1. Initialize the board
void initializeBoard(char board[3][3]) {

    char position = '1';

    for (int row = 0; row < 3; row++) {

        for (int col = 0; col < 3; col++) {

            board[row][col] = position;
            position++;
        }
    }
}


// 2. Display the board
void displayBoard(char board[3][3]) {

    cout << "\n";

    for (int row = 0; row < 3; row++) {

        for (int col = 0; col < 3; col++) {

            cout << " " << board[row][col] << " ";

            if (col < 2) {
                cout << "|";
            }
        }

        cout << endl;

        if (row < 2) {
            cout << "---+---+---" << endl;
        }
    }

    cout << endl;
}


// 3. Check whether a player has won
bool checkWinner(char board[3][3]) {

    // Check rows
    for (int row = 0; row < 3; row++) {

        if (board[row][0] == board[row][1] &&
            board[row][1] == board[row][2]) {

            return true;
        }
    }


    // // Check main diagonal (top-left to bottom-right)
    for (int col = 0; col < 3; col++) {

        if (board[0][col] == board[1][col] &&
            board[1][col] == board[2][col]) {

            return true;
        }
    }


    // Check first diagonal
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2]) {

        return true;
    }
// Check anti-diagonal (top-right to bottom-left)

    // Check second diagonal
    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0]) {

        return true;
    }

    return false;
}


// 4. Check whether the game is a draw
bool isDraw(char board[3][3]) {

    for (int row = 0; row < 3; row++) {

        for (int col = 0; col < 3; col++) {

            if (board[row][col] != 'X' &&
                board[row][col] != 'O') {

                return false;
            }
        }
    }

    return true;
}


// 5. Control the game
void playGame() {

    char board[3][3];

    char currentPlayer = 'X';

    int move;

    initializeBoard(board);

    cout << "\nTIC-TAC-TOE GAME\n";

    displayBoard(board);


    while (true) {

        cout << "Player " << currentPlayer
             << ", enter a position (1-9): ";

        // Validate that the input is an integer
        if (!(cin >> move)) {

            cout << "Invalid input! Enter a number.\n";

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }


        // Validate the selected position
        if (move < 1 || move > 9) {

            cout << "Invalid position! Choose between 1 and 9.\n";

            continue;
        }


        // Convert the position into array indexes
        int row = (move - 1) / 3;
        int col = (move - 1) % 3;


        // Check whether the selected cell is occupied
        if (board[row][col] == 'X' ||
            board[row][col] == 'O') {

            cout << "That position is already taken!\n";

            continue;
        }


        // Place the player's symbol
        board[row][col] = currentPlayer;


        // Display the updated board
        displayBoard(board);


        // Check for a winner
        if (checkWinner(board)) {

            cout << "Player " << currentPlayer << " wins!\n";

            break;
        }


        // Check for a draw
        if (isDraw(board)) {

            cout << "The game is a draw!\n";

            break;
        }


        // Switch players
        if (currentPlayer == 'X') {

            currentPlayer = 'O';

        } else {

            currentPlayer = 'X';
        }
    }
}


// 6. Main function: allow replay
int main() {

    char choice;

    do {

        playGame();

        cout << "\nDo you want to play again? (Y/N): ";

        cin >> choice;

    } while (choice == 'Y' || choice == 'y');


    cout << "\nThank you for playing!\n";

    return 0;
}
