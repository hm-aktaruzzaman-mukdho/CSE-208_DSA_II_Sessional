#include <bits/stdc++.h>
using namespace std;

class Graph
{
    int vertex_count;
    int **edge;
    int *colour;
    // if edge[i][j]=0 then there is no edge

public:
    Graph(int vertex_count)
    {
        this->vertex_count = vertex_count;

        this->colour = new int[vertex_count];
        this->edge = new int *[vertex_count];
        for (int i = 0; i < vertex_count; i++)
        {
            edge[i] = new int[vertex_count];
            for (int j = 0; j < vertex_count; j++)
            {
                edge[i][j] = 0;
            }
        }
    }

    void make_edge(int vertex1, int vertex2)
    {
        edge[vertex1 - 1][vertex2 - 1] = 1;
        edge[vertex2 - 1][vertex1 - 1] = 1;
    }

    vector<pair<int, int>> print_extraedge()
    {
        // 0--White
        // 1--Grey
        // 2--Black

        for (int i = 0; i < vertex_count; i++)
        {
            colour[i] = 0;
        }

        vector<pair<int, int>> haha;

        stack<int> stk;
        colour[0] = 1;
        stk.push(0);

        while (!stk.empty())
        {
            int x = stk.top();
            stk.pop();

            for (int i = 0; i < vertex_count; i++)
            {
                if (edge[x][i] && colour[i] == 0)
                {
                    colour[i] = 1;
                    stk.push(i);
                }
                else if (edge[x][i] && colour[i] == 1)
                {
                    haha.push_back(make_pair(i + 1, x + 1));
                }
            }

            colour[x] = 2;
        }

        return haha;
    }
};

int main()
{
    int n, m;
    cin >> n >> m;
    Graph g(n);
    for (int i = 0; i < m; i++)
    {
        int v1, v2;
        cin >> v1 >> v2;
        g.make_edge(v1, v2);
    }

    vector<pair<int, int>> haha = g.print_extraedge();

    if (haha.empty())
    {
        cout << "NO";
    }
    else
    {
        cout << "YES" << endl;
        for (pair<int, int> p : haha)
        {
            cout << p.first << "--" << p.second << endl;
        }
    }
}