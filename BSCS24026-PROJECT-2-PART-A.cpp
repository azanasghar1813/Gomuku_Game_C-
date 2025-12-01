#include <iostream>
using namespace std;

#define MAXROW 100
#define MAXCOL 200
#define MAX_PLAYER 5

char Board[MAXROW][MAXCOL];      
char PNames[MAX_PLAYER][50];       
char PSym[MAX_PLAYER];             
int num_of_player;                     
int R;                       
int C;                       
int winC;                 
int Turn;   
bool gameOver = false;

void init()
{
    system("cls");

    cout << "Enter number of players (min : 2 , max : " << MAX_PLAYER << "): ";
    cin >> num_of_player;

    if (num_of_player < 2)
    {
        num_of_player = 2;
    }
    if (num_of_player > MAX_PLAYER)
    {
        num_of_player = MAX_PLAYER;
    }

    cin.ignore(100, '\n'); 

    for (int i = 0; i < num_of_player; i++)
    {
        cout << "Enter name of player " << (i + 1) << ": ";
        cin.getline(PNames[i], 50);

        PSym[i] = PNames[i][0];  

        cout << "Symbol for player will be: " << PSym[i] << endl;
        cout << endl;
    }

    cout << "What will be the board size?" << endl;
    cout << "Enter number of rows (1 to " << MAXROW << "): ";
    cin >> R;
    if (R < 1)
        R = 1;
    if (R > MAXROW)
        R = MAXROW;

    cout << "Enter number of columns (1 to " << MAXCOL << "): ";
    cin >> C;
    if (C < 1)
        C = 1;
    if (C > MAXCOL)
        C = MAXCOL;

    cout << "Enter winning condition (players in a line) : ";
    cin >> winC;
    if (winC < 1)
        winC = 1;
    if (winC > R && winC > C)
    {
    }

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            Board[i][j] = '-';
        }
    }

    int t = time(0);
    srand(t);
    Turn = rand() % num_of_player;
   
    cout << "\nPress Enter to start the game...";
    cin.ignore(100, '\n');
    cin.get();
}

void displayBoard()
{
    
    if (!gameOver)
        system("cls");

    cout << "    ";
    for (int col = 0; col < C; col++)
    {
        if (col < 10)
        {
            cout << " " << col << " ";
        }
        else if (col < 100)
        {
            cout << col << " ";
        }
        else
        {
            cout << col << " ";
        }
    }
    cout << "\n";

    cout << "   ";
    for (int col = 0; col < C; col++)
    {
        cout << "---";
    }
    cout << "\n";

    for (int row = 0; row < R; row++)
    {
        if (row < 10)
        {
            cout << " " << row << " |";
        }
        else
        {
            cout << row << " |";
        }

        for (int col = 0; col < C; col++)
        {
            cout << " " << Board[row][col] << " ";
        }
        cout << "\n";
    }

    cout << "\n";
}

void displayMsg()
{
    cout << "Turn: " << Turn + 1 << "    ";
    cout << "Player: " << PNames[Turn] << "    ";
    cout << "Symbol: " << PSym[Turn] << "\n";
}

bool isValid(int r, int c)
{
    if (r < 0)
        return false;
    if (r >= R)
        return false;
    if (c < 0)
        return false;
    if (c >= C)
        return false;

    if (Board[r][c] == '-')
    {
        return true;
    }
    else
    {
        return false;
    }
}

void SelectPos(int& p_row, int& p_col)
{
    while (true)
    {
        cout << "Enter row (0 to " << (R - 1) << "): ";
        cin >> p_row;
        cout << "Enter column (0 to " << (C - 1) << "): ";
        cin >> p_col;

        if (p_row < 0 || p_row >= R)
        {
            cout << "Row not correct. Enter again.\n";
            continue;
        }
        if (p_col < 0 || p_col >= C)
        {
            cout << "Column not correct. Enter again.\n";
            continue;
        }

        if (isValid(p_row, p_col) == false)
        {
            cout << "Position is already selected. Choose another position.\n";
            continue;
        }

        break;
    }
}

void updateBoard(int r, int c)
{
    Board[r][c] = PSym[Turn];
}

void TurnChange()
{
    Turn = Turn + 1;
    if (Turn >= num_of_player)
    {
        Turn = 0;
    }
}

bool isWin(int r, int c)
{
    char sym = Board[r][c];

    int dirR[4];
    int dirC[4];

    dirR[0] = 0; dirC[0] = 1;   
    dirR[1] = 1; dirC[1] = 0;   
    dirR[2] = 1; dirC[2] = 1;   
    dirR[3] = 1; dirC[3] = -1;  

    for (int d = 0; d < 4; d++)
    {
        int count = 1; 

        for (int step = 1; step < winC; step++)
        {
            int rr = r + step * dirR[d];
            int cc = c + step * dirC[d];

            if (rr < 0) 
                break;
            if (rr >= R)
                break;
            if (cc < 0)
                break;
            if (cc >= C)
                break;

            if (Board[rr][cc] == sym)
            {
                count = count + 1;
            }
            else
            {
                break;
            }
        }

        for (int step = 1; step < winC; step++)
        {
            int rr = r - step * dirR[d];
            int cc = c - step * dirC[d];

            if (rr < 0)
                break;
            if (rr >= R)
                break;
            if (cc < 0)
                break;
            if (cc >= C)
                break;

            if (Board[rr][cc] == sym)
            {
                count = count + 1;
            }
            else
            {
                break;
            }
        }

        if (count >= winC)
        {
            return true;
        }
    }

    return false;
}

bool isDraw()
{
    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            if (Board[i][j] == '-')
            {
                return false;
            }
        }
    }
    return true;
}

int main()
{
    cout << "=========== (-_-) Welcome to Gomoku (-_-) ===========\n";
    cout << "Maximum " << MAX_PLAYER << " players can play.\n";
    cout << "Press Enter to continue...";
    cin.get();

    init();

    
    int lastR = -1;
    int lastC = -1;

    while (gameOver == false)
    {
        displayBoard();
        displayMsg();

        int pr = 0;
        int pc = 0;
        SelectPos(pr, pc);

        updateBoard(pr, pc);

        lastR = pr;
        lastC = pc;

        displayBoard();

        if (isWin(lastR, lastC) == true)
        {
            cout << "\n---------------(-_-)---------------\n";
            cout << "   WINNER: " << PNames[Turn] << "\n";
            cout << "   SYMBOL: " << PSym[Turn] << "\n";
            cout << "---------------------------------\n";

            gameOver = true;
            break;
        }

        if (isDraw() == true)
        {
            cout << "Ops! Game is a DRAW.\n";
            gameOver = true;
            break;
        }

        TurnChange();
    }

    cout << "\nFinal board:\n";
    displayBoard();
    cout << "Thank you for playing Gomoku.\n";

    return 0;
}
