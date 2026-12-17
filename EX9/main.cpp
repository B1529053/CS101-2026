#include <iostream>
#include <limits>
using namespace std;

class TicTacToe {
private:
    char board[9];
    int player;

public:
    TicTacToe() {
        for (int i = 0; i < 9; i++) {
            board[i] = '1' + i;
        }
        player = 1;
    }

    void showBoard() {
        cout << "-- Tic Tac Toe -- CSIE&CGU" << endl;
        cout << "Player 1 (X) - Player 2 (O)" << endl;
        cout << endl;

        for (int i = 0; i < 9; i += 3) {
            cout << "    ██    ██    " << endl;

            cout << "  " << board[i]
                 << " ██ " << board[i+1]
                 << "  ██ " << board[i+2]
                 << endl;

            cout << "    ██    ██    " << endl;

            if (i < 6) {
                cout << "████████████████" << endl;
            }
        }

        cout << endl;
    }

    bool checkWin() {
        for (int i = 0; i < 9; i += 3) {
            if (board[i] == board[i+1] &&
                board[i+1] == board[i+2])
                return true;
        }

        for (int i = 0; i < 3; i++) {
            if (board[i] == board[i+3] &&
                board[i+3] == board[i+6])
                return true;
        }

        if (board[0] == board[4] &&
            board[4] == board[8])
            return true;

        if (board[2] == board[4] &&
            board[4] == board[6])
            return true;

        return false;
    }

    bool checkDraw() {
        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O')
                return false;
        }

        return true;
    }

    void clearScreen() {
        cout << "\033[2J\033[H";
    }

    void play() {
        int choice;

        while (true) {
            clearScreen();
            showBoard();

            cout << "Player " << player
                 << ", 請輸入「1~9」的數字：";

            if (!(cin >> choice)) {
                if (cin.eof())
                    return;

                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n');
                continue;
            }
            if (choice < 1 || choice > 9)
                continue;

            if (board[choice-1] == 'X' ||
                board[choice-1] == 'O')
                continue;

            if (player == 1)
                board[choice-1] = 'X';
            else
                board[choice-1] = 'O';

            if (checkWin()) {
                clearScreen();
                showBoard();

                cout << "Player " << player
                     << " 獲勝！" << endl;
                break;
            }

            if (checkDraw()) {
                clearScreen();
                showBoard();

                cout << "平手！" << endl;
                break;
            }

            if (player == 1)
                player = 2;
            else
                player = 1;
        }
    }
};

int main() {
    TicTacToe game;
    game.play();

    return 0;
}
