//TIC TAC TOE GAME using c++

#include <iostream>
#include <vector>

using namespace std;


// Structure


char board[3][3] = {
    {' ', ' ', ' '},
    {' ', ' ', ' '},
    {' ', ' ', ' '}
};

int inputs = 0;

char value;
int r, c;


// Winning Combinations


vector<pair<int, int>> row[3] = {
    {{0,0},{0,1},{0,2}},
    {{1,0},{1,1},{1,2}},
    {{2,0},{2,1},{2,2}}
};

vector<pair<int, int>> column[3] = {
    {{0,0},{1,0},{2,0}},
    {{0,1},{1,1},{2,1}},
    {{0,2},{1,2},{2,2}}
};

vector<pair<int,int>> diagonal = {
    {0,0},
    {1,1},
    {2,2}
};

vector<pair<int,int>> antiDiagonal = {
    {0,2},
    {1,1},
    {2,0}
};


// Display Board


void display_board()
{
    cout << "\n";

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            cout<<" "<<board[i][j]<<" ";

            if(j!=2)
                cout<<"|";
        }

        cout<<"\n";

        if(i!=2)
            cout<<"---+---+---\n";
    }

    cout<<"\n";
}


// Show Result


void show_result(vector<pair<int,int>> arr)
{
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            board[i][j]=' ';
        }
    }

    for(auto it:arr)
    {
        board[it.first][it.second]=value;
    }

    display_board();
}


// Input Functions


void input_fun();

void input_validation()
{
    if(r<0 || r>2 || c<0 || c>2)
    {
        cout<<"Invalid indices.\n";
        input_fun();
        return;
    }

    if(board[r][c]!=' ')
    {
        cout<<"Cell already occupied.\n";
        input_fun();
        return;
    }
}

void input_fun()
{
    cout<<"Player "<<value<<" enter row and column indices : ";
    cin>>r>>c;

    input_validation();
}

int main()
{
    cout << "Who will start? (X/O): ";
    cin >> value;

    while (1)
    {
        display_board();

        // Tie Condition
        if (inputs == 9)
        {
            cout << "Game Tie\n";
            break;
        }

        // Input
        input_fun();

        inputs++;

        // Update
        board[r][c] = value;

        
        // Column Check
        

        int cmatch = 0;

        for (auto it : column[c])
        {
            if (board[it.first][it.second] == value)
            {
                cmatch++;
            }
        }

        if (cmatch == 3)
        {
            cout << "Game won by Player " << value << "\n";
            show_result(column[c]);
            break;
        }

        
        // Row Check
        

        int rmatch = 0;

        for (auto it : row[r])
        {
            if (board[it.first][it.second] == value)
            {
                rmatch++;
            }
        }

        if (rmatch == 3)
        {
            cout << "Game won by Player " << value << "\n";
            show_result(row[r]);
            break;
        }

        
        // Main Diagonal Check
        

        if (r == c)
        {
            int dmatch = 0;

            for (auto it : diagonal)
            {
                if (board[it.first][it.second] == value)
                {
                    dmatch++;
                }
            }

            if (dmatch == 3)
            {
                cout << "Game won by Player " << value << "\n";
                show_result(diagonal);
                break;
            }
        }

        
        // Anti-Diagonal Check
        

        if ((r == 0 && c == 2) ||
            (r == 2 && c == 0) ||
            (r == 1 && c == 1))
        {
            int admatch = 0;

            for (auto it : antiDiagonal)
            {
                if (board[it.first][it.second] == value)
                {
                    admatch++;
                }
            }

            if (admatch == 3)
            {
                cout << "Game won by Player " << value << "\n";
                show_result(antiDiagonal);
                break;
            }
        }

        
        // Switch Player
        

        if (value == 'X')
        {
            value = 'O';
        }
        else
        {
            value = 'X';
        }
    }

    return 0;
}