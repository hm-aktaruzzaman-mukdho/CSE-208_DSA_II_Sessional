#include <iostream>
#include <vector>
#include <utility>
#include <tuple>
#include <cstring>
#include <algorithm>

using namespace std;

class Graph
{
    int vertex_count;
    int **adj_mat;

    int w1, w2;

public:
    Graph(int V)
    {
        this->vertex_count = V;

        adj_mat = new int *[vertex_count];
        for (int i = 0; i < vertex_count; i++)
            adj_mat[i] = new int[vertex_count];

        for (int i = 0; i < vertex_count; i++)
            for (int j = 0; j < vertex_count; j++)
                adj_mat[i][j] = INT_MAX;
    }

    void add_edge(int v1, int v2, int wt)
    {
        adj_mat[v1][v2] = wt;
        adj_mat[v2][v1] = wt;
    }

    void add_wallstreet(int w1, int w2)
    {
        this->w1 = w1;
        this->w2 = w2;
    }

    void floyd_warshell()
    {
        for (int i = 0; i < vertex_count; i++)
            adj_mat[i][i] = 0;

        for (int k = 0; k < vertex_count; k++)
        {
            for (int i = 0; i < vertex_count; i++)
            {
                for (int j = 0; j < vertex_count; j++)
                {
                    if (adj_mat[i][k]!=INT_MAX&&adj_mat[k][j]!=INT_MAX&&((adj_mat[i][k] + adj_mat[k][j] )< adj_mat[i][j]))
                    {
                        adj_mat[i][j] = adj_mat[i][k] + adj_mat[k][j];
                    }
                }
            }
        }

        for (int i = 0; i < vertex_count; i++)
        {
            for (int j = 0; j < vertex_count; j++)
            {
                cout << adj_mat[i][j] << " ";
            }
            cout << endl;
        }
    }
};

int main()
{
    freopen("in.txt", "r", stdin);

    int N, M;
    cin>>N>>M;
    Graph g(N);

    for (int i = 0; i < M; i++)
    {
        int v1, v2, wt;
        cin >> v1 >> v2 >> wt;
        g.add_edge(v1 - 1, v2 - 1, wt);
    }

    g.floyd_warshell();

    return 0;
}