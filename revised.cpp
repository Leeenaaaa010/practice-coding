#include <iostream>
#include <tuple>
using namespace std;

bool gameOver;
char board[3][3];
char player;

void init(){
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            board[i][j] = '_';
        }
    }

    gameOver = false;
    player = 'X';
}

void draw_board(){
    cout << "\n";
    for (int i = 0; i < 3; i++ ){
        for (int j = 0; j < 3; j++){

            cout << " " << board[i][j] << " ";

            if (j != 2) cout << "|";
        }
        cout << "\n";
        if (i != 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

bool check_tie(){
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (board[i][j] == '_') return false;
        }
    }
    return true;
}

bool check_winner(int row, int col, char player){

    // check row
    if(board[row][0] == player && board[row][1] == player && board[row][2] == player){
        cout << player << " wins!\n";
        return true;
    }

    // check column
    if(board[0][col] == player && board[1][col] == player && board[2][col] == player){
        cout << player << " wins!\n";
        return true;
    }

    // diagonal top-left to bottom-right
    if(board[0][0] == player && board[1][1] == player && board[2][2] == player){
        cout << player << " wins!\n";
        return true;
    }

    // diagonal bottom-left to top-right
    if(board[2][0] == player && board[1][1] == player && board[0][2] == player){
        cout << player << " wins!\n";
        return true;
    }

    return false;
}

tuple<int, int> input(){
    int row, col;

    cout << "Enter the number of the row (1-3): ";
    while(!(cin >> row) || row > 3 || row < 1){
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Invalid play; Try again!\n";
        cout << "Enter the number of the row (1-3): ";
    }

    cout << "Enter the number of the column (1-3): ";
    while(!(cin >> col) || col > 3 || col < 1){
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Invalid play; Try again!\n";
        cout << "Enter the number of the column (1-3): ";
    }

    return {row, col};
}

void play(){
    while (!gameOver){

        auto [row, col] = input();

        while(board[row-1][col-1] != '_'){
            cout << "\nThat spot is already taken. Try again!\n";
            auto [r, c] = input();
            row = r;
            col = c;
        }

        board[row-1][col-1] = player;
        draw_board();

        if (check_winner(row-1, col-1, player)){
            gameOver = true;
        }
        else if (check_tie()){
            gameOver = true;
            cout << "It was a tie!\n";
        }
        else{
            if (player == 'X') player = 'O';
            else player = 'X';
        }
    }
}

int main(){
    init();
    draw_board();
    play();
}