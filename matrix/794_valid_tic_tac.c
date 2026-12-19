static bool won_row(char **arr, int row, char p)
{
        for (int i = 0; i < 3; i++)
                if (arr[row][i] != p)
                        return false;
        return true;
}

static bool won_col(char **arr, int col, char p)
{
        for (int i = 0; i < 3; i++)
                if (arr[i][col] != p)
                        return false;
        return true;
}

static bool won_dig(char **arr, int dig, char p)
{
        for (int i = 0; i < 3; i++) {
                int col = (dig == 0) ? i : 2 - i;
                if (arr[i][col] != p)
                        return false;
        }
        return true;
}

static bool has_won(char **arr, char p)
{
        for (int i = 0; i < 3; i++) {
                if (won_row(arr, i, p) || won_col(arr, i, p))
                        return true;
                if (i < 2 && won_dig(arr, i, p))
                        return true;
        }
        return false;
}

bool validTicTacToe(char **arr, int n)
{
        int nx = 0, no = 0;
        for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                        if (arr[i][j] == 'X')
                                nx++;
                        else if (arr[i][j] == 'O')
                                no++;
                }
        }

        if (!(nx == no || nx == no + 1))
                return false;

        bool x_won = has_won(arr, 'X');
        bool o_won = has_won(arr, 'O');

        if (x_won && o_won)
                return false;
        if (x_won && nx != no + 1)
                return false;
        if (o_won && nx != no)
                return false;

        return true;
}

