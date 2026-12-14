
/*
// Definition for a QuadTree node.
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;

    Node() {
        val = false;
        isLeaf = false;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }

    Node(bool _val, bool _isLeaf) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }

    Node(bool _val, bool _isLeaf, 
        Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = _topLeft;
        topRight = _topRight;
        bottomLeft = _bottomLeft;
        bottomRight = _bottomRight;
    }
};
*/

class Solution {

private:
Node *do_construct(vector<vector<int>>& grid, int row, int col, int n)
{
        int val = grid[row][col];
        bool split = false;
        for (int i = row; i < row + n && !split; i++)
                for (int j = col; j < col + n && !split; j++)
                        if (grid[i][j] != val)
                                split = true;
        if (!split)
                return new Node(val, true);
        int half = n / 2;
        Node *lt = do_construct(grid, row, col, half);
        Node *rt = do_construct(grid, row, col + half, half);
        Node *lb = do_construct(grid, row + half, col, half);
        Node *rb = do_construct(grid, row + half, col + half, half);
        return new Node(true, false, lt, rt, lb, rb);
}

public:
Node *construct(vector<vector<int>>& grid)
{
        return do_construct(grid, 0, 0, grid.size());
}

};

