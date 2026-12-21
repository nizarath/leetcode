int findCenter(int **edges, int nedges, int *nedges_col)
{       
        int try1 = edges[0][0];
        int try2 = edges[0][1];
        if (edges[1][0] == try1 || edges[1][1] == try1)
                return try1;
        else
                return try2;
}       

