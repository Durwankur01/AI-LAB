// #include <iostream>

// using namespace std;

// char board[3][3];  


// void initializeBoard() {
//     char c = '1';
//     for (int i = 0; i < 3; i++) {
//         for (int j = 0; j < 3; j++) {
//             board[i][j] = c++;
//         }
//     }
// }

// void displayBoard() {
//     cout << "\n";
//     for (int i = 0; i < 3; i++) {
//         cout << " ";
//         for (int j = 0; j < 3; j++) {
//             cout << board[i][j];
//             if (j < 2) cout << " | ";
//         }
//         cout << "\n";
//         if (i < 2) cout << "---|---|---\n";
//     }
//     cout << "\n";
// }

// bool checkWin(char player) {

//     for (int i = 0; i < 3; i++) {
//         if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
//             return true;
//         if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
//             return true;
//     }

//     if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
//         return true;
//     if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
//         return true;

//     return false;
// }

// bool isDraw() {
//     for (int i = 0; i < 3; i++)
//         for (int j = 0; j < 3; j++)
//             if (board[i][j] != 'X' && board[i][j] != 'O')
//                 return false;
//     return true;
// }

// int main() {
//     initializeBoard();
//     char player = 'X';
//     int choice;
//     int row, col;

//     cout << "Welcome to Tic-Tac-Toe (XO Game)!\n";
//     displayBoard();

//     while (true) {
//         cout << "Player " << player << ", enter a number (1-9): ";
//         cin >> choice;

//         if (choice < 1 || choice > 9) {
//             cout << "Invalid move! Try again.\n";
//             continue;
//         }

//         row = (choice - 1) / 3;
//         col = (choice - 1) % 3;

//         if (board[row][col] == 'X' || board[row][col] == 'O') {
//             cout << "Cell already taken! Try again.\n";
//             continue;
//         }

//         board[row][col] = player;

//         displayBoard();

//         if (checkWin(player)) {
//             cout << "Player " << player << " wins!\n";
//             break;
//         }

//         if (isDraw()) {
//             cout << "It's a draw!\n";
//             break;
//         }

//         player = (player == 'X') ? 'O' : 'X';
//     }

//     return 0;
// }

#include <iostream>
#include <limits>
using namespace std;

char board[3][3];  

void initializeBoard() {
    char c = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = c++;
        }
    }
}


void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---|---|---\n";
    }
    cout << "\n";
}

bool checkWin(char player) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;

    return false;
}


bool isDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
    return true;
}

int minimax(bool isMaximizing) {
    if (checkWin('O')) return +10; 
    if (checkWin('X')) return -10;  
    if (isDraw()) return 0;

    if (isMaximizing) {
        int bestScore = numeric_limits<int>::min();
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] != 'X' && board[i][j] != 'O') {
                    char temp = board[i][j];
                    board[i][j] = 'O';
                    int score = minimax(false);
                    board[i][j] = temp;
                    bestScore = max(bestScore, score);
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = numeric_limits<int>::max();
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] != 'X' && board[i][j] != 'O') {
                    char temp = board[i][j];
                    board[i][j] = 'X';
                    int score = minimax(true);
                    board[i][j] = temp;
                    bestScore = min(bestScore, score);
                }
            }
        }
        return bestScore;
    }
}

pair<int, int> bestMove() {
    int bestScore = numeric_limits<int>::min();
    pair<int, int> move = {-1, -1};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                char temp = board[i][j];
                board[i][j] = 'O';
                int score = minimax(false);
                board[i][j] = temp;
                if (score > bestScore) {
                    bestScore = score;
                    move = {i, j};
                }
            }
        }
    }
    return move;
}

int main() {
    initializeBoard();
    char player = 'X';
    int choice, row, col;

    cout << "Welcome to Tic-Tac-Toe with AI!\n";
    displayBoard();

    while (true) {
        if (player == 'X') {
            cout << "Player X (You), enter a number (1-9): ";
            cin >> choice;

            if (choice < 1 || choice > 9) {
                cout << "Invalid move! Try again.\n";
                continue;
            }

            row = (choice - 1) / 3;
            col = (choice - 1) % 3;

            if (board[row][col] == 'X' || board[row][col] == 'O') {
                cout << "Cell already taken! Try again.\n";
                continue;
            }

            board[row][col] = 'X';
        } else {
            cout << "AI (O) is making a move...\n";
            pair<int, int> move = bestMove();
            board[move.first][move.second] = 'O';
        }

        displayBoard();

        if (checkWin(player)) {
            cout << "🎉 Player " << player << " wins!\n";
            break;
        }
        if (isDraw()) {
            cout << "It's a draw!\n";
            break;
        }

        player = (player == 'X') ? 'O' : 'X';
    }

    return 0;
}

