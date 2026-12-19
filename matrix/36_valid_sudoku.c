bool valid_row(char **board, int row)
{
        char freq[9] = { 0 };
        for (int i = 0; i < 9; i++) {
                char c = board[row][i];
                if (isdigit(c))
                        freq[c - '1']++;
        }
        for (int i = 0; i < 9; i++)
                if (freq[i] > 1)
                        return false;
        return true;
}

bool valid_col(char **board, int col)
{
        char freq[9] = { 0 };
        for (int i = 0; i < 9; i++) {
                char c = board[i][col];
                if (isdigit(c))
                        freq[c - '1']++;
        }
        for (int i = 0; i < 9; i++)
                if (freq[i] > 1)
                        return false;
        return true;
}

bool valid_sqr(char **board, int i, int j)
{
        i *= 3;
        j *= 3;
        char freq[9] = { 0 };
        for (int k = 0; k < 3; k++)
                for (int l = 0; l < 3; l++) {
                        char c = board[i + k][j + l];
                        if (isdigit(c))
                                freq[c - '1']++;
                }
        for (int i = 0; i < 9; i++)
                if (freq[i] > 1)
                        return false;
        return true;
}

bool isValidSudoku(char **board, int stuff, int *more_stuff)
{
        for (int i = 0; i < 9; i++) {
                if (!valid_row(board, i))
                        return false;
                if (!valid_col(board, i))
                        return false;
                if (!valid_sqr(board, i / 3, i % 3))
                        return false;
        }
        return true;
}

