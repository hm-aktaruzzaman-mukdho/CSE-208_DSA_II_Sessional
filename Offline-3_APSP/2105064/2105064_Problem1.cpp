#include <bits/stdc++.h>
using namespace std;

class Graph
{
    int vertex_count;
    int **dist;

public:
    Graph(int V)
    {
        this->vertex_count = V;
        dist = new int *[vertex_count];
        for (int i = 0; i < vertex_count; i++)
            dist[i] = new int[vertex_count];

        for (int i = 0; i < vertex_count; i++)
            for (int j = 0; j < vertex_count; j++)
                dist[i][j] = INT_MAX;
    }

    void make_edge_undirected(int v1, int v2, int wt)
    {
        dist[v1][v2] = wt;
        dist[v2][v1] = wt;
    }

    void build_distance_matrix()
    {
        for (int i = 0; i < vertex_count; i++)
            dist[i][i] = 0;

        for (int k = 0; k < vertex_count; k++)
        {
            for (int i = 0; i < vertex_count; i++)
            {
                for (int j = 0; j < vertex_count; j++)
                {
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && ((dist[i][k] + dist[k][j]) < dist[i][j]))
                        dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    void printanswer(int cost)
    {
        build_distance_matrix();

        vector<int> city_count(vertex_count,0);

        for (int i = 0; i < vertex_count; i++)
        {
            for (int j = 0; j < vertex_count; j++)
            {
                //cout<<dist[i][j]<<" ";
                if (dist[i][j] <= cost &&i!=j)
                {
                    city_count[i]++;
                }
            }
            //cout<<endl;
        }

        int mincount = INT_MAX;
        for (int i = 0; i < vertex_count; i++)
        {
            //cout<<city_count[i]<<" "<<endl;
            if (city_count[i] != 0 && mincount > city_count[i])
                mincount = city_count[i];
        }

        for (int i = 0; i < vertex_count; i++)
        {
            if (city_count[i] == mincount)
                cout << (i + 1) << " ";
        }
    }
};

int main()
{
    freopen("Question1/in5.txt", "r", stdin);
    int N, M;
    cin >> N >> M;
    Graph g(N);

    for (int i = 0; i < M; i++)
    {
        int v1, v2, wt;
        cin >> v1 >> v2 >> wt;
        g.make_edge_undirected(v1 - 1, v2 - 1, wt);
    }
    int cost;
    cin >> cost;

    g.printanswer(cost);

    return 0;
}