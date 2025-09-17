#include <iostream>
#include <cstring>
#include <queue>
#include <vector>
#include <tuple>

using namespace std;

int BFS_Path(int **graph_in, int *parent, int src, int dest, int vcount)
{
    bool isvisited[vcount];
    memset(isvisited, false, sizeof(isvisited));

    queue<int> bfsq;
    bfsq.push(src);
    parent[src] = -1;
    isvisited[src] = true;

    while (!bfsq.empty())
    {
        int u = bfsq.front();
        bfsq.pop();
        for (int i = 0; i < vcount; i++)
        {
            if (graph_in[u][i] > 0 && !isvisited[i])
            {
                isvisited[i] = true;
                parent[i] = u;
                if (i == dest)
                    return true;
                bfsq.push(i);
            }
        }
    }
    return false;
}

int Ford_fulkerson(int **graph, int src, int sink, int vcount)
{
    int **rgraph = new int *[vcount];
    for (int i = 0; i < vcount; i++)
        rgraph[i] = new int[vcount];

    for (int i = 0; i < vcount; i++)
        for (int j = 0; j < vcount; j++)
            rgraph[i][j] = graph[i][j];

    int max_flow = 0;

    int parent[vcount];
    while (BFS_Path(rgraph, parent, src, sink, vcount))
    {
        int min_weight = INT_MAX;
        int u = sink;
        // while (parent[u] != -1)
        // {
        //     min_weight = min(min_weight, rgraph[parent[u]][u]);
        //     u = parent[u];
        // }

        // u = sink;

        // For bipartite matching the min weight is 1.So looping through all of those path is unnecessary.
        min_weight = 1;

        while (parent[u] != -1)
        {
            rgraph[parent[u]][u] -= min_weight;
            rgraph[u][parent[u]] += min_weight;
            u = parent[u];
        }

        max_flow += min_weight;
    }

    return max_flow;
}

int main()
{

    freopen("Problem2/in1.txt", "r", stdin);
    int M, F;
    cin >> M >> F;

    vector<tuple<int, int, int>> male_list;
    vector<tuple<int, int, int>> female_list;

    for (int i = 0; i < M; i++)
    {
        int h, a, s;
        cin >> h >> a >> s;
        male_list.push_back(make_tuple(h, a, s));
    }
    for (int i = 0; i < F; i++)
    {
        int h, a, s;
        cin >> h >> a >> s;
        female_list.push_back(make_tuple(h, a, s));
    }

    // build graph
    int vcount = M + F + 2;
    int src = 0, sink = M + F + 1;

    int **graph = new int *[vcount];
    for (int i = 0; i < vcount; i++)
    {
        graph[i] = new int[vcount];
        memset(graph[i], 0, sizeof(int) * vcount);
    }

    for (int i = 1; i <= M; i++) // Connecting source.
        graph[src][i] = 1;

    for (int i = 1; i <= F; i++) // Connecting sink
        graph[M + i][sink] = 1;

    int mh, ma, ms, fh, fa, fs;
    for (int i = 0; i < M; i++)
    {
        mh = get<0>(male_list[i]);
        ma = get<1>(male_list[i]);
        ms = get<2>(male_list[i]);
        for (int j = 0; j < F; j++)
        {
            fh = get<0>(female_list[j]);
            fa = get<1>(female_list[j]);
            fs = get<2>(female_list[j]);
            if (abs(fa - ma) <= 5 && abs(fh - mh) <= 10 && fs == ms)
                graph[i + 1][M + j + 1] = 1;
        }
    } // Graph building ends.

    // for(int i=0;i<vcount;i++)
    // {
    //     for(int j=0;j<vcount;j++)
    //     {
    //         cout<<graph[i][j]<<" ";
    //     }
    //     cout<<endl;
    // }

    // Using ford-fulkerson on the new graph to find the maximum matching.
    cout << Ford_fulkerson(graph, src, sink, vcount);
}