// ldd: -lncurses
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

int board[4][4];
int score = 0;

void init_board()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            board[i][j] = 0;
}

int count_empty()
{
    int count = 0;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (board[i][j] == 0)
                count++;
    return count;
}

void add_tile()
{
    int empty = count_empty();
    if (empty == 0)
        return;
    int n = rand() % empty;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == 0)
            {
                if (n == 0)
                {
                    board[i][j] = 2;
                    return;
                }
                n--;
            }
        }
    }
}

void display_board()
{
    clear();
    printw("====== 2048 ======\n");
    printw("Score: %d\n\n", score);

    printw("+------+------+------+------+\n");
    for (int i = 0; i < 4; i++)
    {
        printw("|");
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == 0)
                printw("      |");
            else
                printw("%5d |", board[i][j]);
        }
        printw("\n");
        printw("+------+------+------+------+\n");
    }

    printw("\nfleches = deplacer  |  q = quitter\n");
    refresh();
}

int shift_left()
{
    int moved = 0;
    for (int i = 0; i < 4; i++)
    {
        int temp[4] = {0, 0, 0, 0};
        int pos = 0;
        for (int j = 0; j < 4; j++)
            if (board[i][j] != 0)
                temp[pos++] = board[i][j];
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] != temp[j])
                moved = 1;
            board[i][j] = temp[j];
        }
    }
    return moved;
}

int update_left()
{
    int changed = shift_left();
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] != 0 && board[i][j] == board[i][j + 1])
            {
                board[i][j] *= 2;
                score += board[i][j];
                board[i][j + 1] = 0;
                changed = 1;
            }
        }
    }
    shift_left();
    return changed;
}

void reverse_rows()
{
    for (int i = 0; i < 4; i++)
    {
        int tmp;
        tmp = board[i][0]; board[i][0] = board[i][3]; board[i][3] = tmp;
        tmp = board[i][1]; board[i][1] = board[i][2]; board[i][2] = tmp;
    }
}

void transpose()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = i + 1; j < 4; j++)
        {
            int tmp = board[i][j];
            board[i][j] = board[j][i];
            board[j][i] = tmp;
        }
    }
}

int move_left()  { return update_left(); }
int move_right() { reverse_rows(); int c = update_left(); reverse_rows(); return c; }
int move_up()    { transpose();    int c = update_left(); transpose();    return c; }
int move_down()
{
    transpose();
    reverse_rows();
    int c = update_left();
    reverse_rows();
    transpose();
    return c;
}

int can_move()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == 0) return 1;
            if (j < 3 && board[i][j] == board[i][j + 1]) return 1;
            if (i < 3 && board[i][j] == board[i + 1][j]) return 1;
        }
    return 0;
}

int main()
{
    initscr();
    raw();
    keypad(stdscr, TRUE);
    noecho();
    srand(time(NULL));

    init_board();
    add_tile();
    add_tile();
    display_board();

    int key;
    while ((key = getch()) != 'q')
    {
        int changed = 0;
        if      (key == KEY_LEFT)  changed = move_left();
        else if (key == KEY_RIGHT) changed = move_right();
        else if (key == KEY_UP)    changed = move_up();
        else if (key == KEY_DOWN)  changed = move_down();

        if (changed)
            add_tile();

        display_board();

        if (!can_move())
        {
            printw("\nGAME OVER — Score final: %d\n", score);
            printw("Appuyez sur une touche...\n");
            refresh();
            getch();
            break;
        }
    }

    endwin();
    return 0;
}