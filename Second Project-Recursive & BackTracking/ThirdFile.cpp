#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int LEN = 7;
const char PLAYER = 'N';
const char PIT = 'X';
const char EMPTY = 'O';
void read_input(vector<string> &board);
bool is_player_in_the_mid(const vector<string> &board);
bool has_only_one_player(const vector<string> &board);
string cell_name(int r, int c);
bool is_game_ended(const vector<string> &board);
void print_steps(const vector<string> &steps, int i);
vector<string> where_player_exists(const vector<string> &board, int r, int c);
bool is_move_possible(const vector<string> &board, int r, int c, const string &move);
void do_move(vector<string> &board, vector<string> &steps, int r, int c, const string &where);
bool solve(vector<string> &board, vector<string> &steps);
int main()
{
    vector<string> board;
    vector<string> steps;
    read_input(board);
    if (!solve(board, steps))
    {
        cout << "Loser" << endl;
        return -1;
    }
    return 0;
}
void read_input(vector<string> &board)
{
    for (int i = 0; i < LEN; i++)
    {
        string row_str;
        cin >> row_str;
        board.push_back(row_str);
    }
}
bool is_player_in_the_mid(const vector<string> &board)
{
    if (board[3][3] == PLAYER)
    {
        return true;
    }
    return false;
}
bool has_only_one_player(const vector<string> &board)
{
    int counter = 0;
    for (int i = 0; i < LEN; i++)
    {
        for (int j = 0; j < LEN; j++)
        {
            if (board[i][j] == PLAYER)
            {
                counter++;
            }
        }
    }
    return counter == 1;
}
string cell_name(int r, int c)
{
    char row = 'A' + r;
    char col = '1' + c;
    return string(1, row) + col;
}
bool is_game_ended(const vector<string> &board)
{
    return has_only_one_player(board) && is_player_in_the_mid(board);
}
void print_steps(const vector<string> &steps, int i = 0)
{
    if (i == steps.size())
    {
        return;
    }
    cout << steps[i] << endl;
    print_steps(steps, i + 1);
}
vector<string> where_player_exists(const vector<string> &board, int r, int c)
{
    vector<string> player_locations;
    if (r > 0 && board[r - 1][c] == PLAYER)
    {
        player_locations.push_back("UP");
    }
    if (r < 6 && board[r + 1][c] == PLAYER)
    {
        player_locations.push_back("DOWN");
    }
    if (c > 0 && board[r][c - 1] == PLAYER)
    {
        player_locations.push_back("LEFT");
    }
    if (c < 6 && board[r][c + 1] == PLAYER)
    {
        player_locations.push_back("RIGHT");
    }
    return player_locations;
}
bool is_move_possible(const vector<string> &board, int r, int c, const string &move)
{
    if (move == "RIGHT")
    {
        if (c + 2 > 6 || board[r][c + 2] != EMPTY)
        {
            return false;
        }
    }
    else if (move == "LEFT")
    {
        if (c - 2 < 0 || board[r][c - 2] != EMPTY)
        {
            return false;
        }
    }
    else if (move == "UP")
    {
        if (r - 2 < 0 || board[r - 2][c] != EMPTY)
        {
            return false;
        }
    }
    else if (move == "DOWN")
    {
        if (r + 2 > 6 || board[r + 2][c] != EMPTY)
        {
            return false;
        }
    }
    return true;
}
void do_move(vector<string> &board, vector<string> &steps, int r, int c, const string &where)
{
    if (where == "RIGHT")
    {
        board[r][c + 1] = EMPTY;
        board[r][c + 2] = PLAYER;
        board[r][c] = EMPTY;
    }
    else if (where == "LEFT")
    {
        board[r][c - 1] = EMPTY;
        board[r][c - 2] = PLAYER;
        board[r][c] = EMPTY;
    }
    else if (where == "UP")
    {
        board[r - 1][c] = EMPTY;
        board[r - 2][c] = PLAYER;
        board[r][c] = EMPTY;
    }
    else if (where == "DOWN")
    {
        board[r + 1][c] = EMPTY;
        board[r + 2][c] = PLAYER;
        board[r][c] = EMPTY;
    }
    string movestr = cell_name(r, c) + " " + where;
    steps.push_back(movestr);
}
bool solve(vector<string> &board, vector<string> &steps)
{
    if (is_game_ended(board))
    {
        print_steps(steps);
        return true;
    }
    for (int r = 0; r < LEN; r++)
    {
        for (int c = 0; c < LEN; c++)
        {
            if (board[r][c] != PLAYER)
            {
                continue;
            }
            vector<string> answers = where_player_exists(board, r, c);
            for (int i = 0; i < answers.size(); i++)
            {
                if (!is_move_possible(board, r, c, answers[i]))
                {
                    continue;
                }
                vector<string> boards_old_shape = board;
                vector<string> steps_old_shape = steps;
                do_move(board, steps, r, c, answers[i]);
                if (solve(board, steps))
                {
                    return true;
                }
                board = boards_old_shape;
                steps = steps_old_shape;
            }
        }
    }
    return false;
}