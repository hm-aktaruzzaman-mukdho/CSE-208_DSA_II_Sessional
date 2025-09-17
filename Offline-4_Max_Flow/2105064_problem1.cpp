#include <iostream>
#include <cstring>
#include <queue>
#include <iomanip>

using namespace std;

class Graph
{
    int V;
    int **adj_mat;
    // 0 -> No edge

public:
    Graph(int V)
    {
        this->V = V;
        adj_mat = new int *[V];
        for (int i = 0; i < V; i++)
        {
            adj_mat[i] = new int[V];
            memset(adj_mat[i], 0, sizeof(int) * V);
        }
    }

    void make_edge_directed(int s, int d, int wt)
    {
        adj_mat[s][d] = wt;
    }

    void printgraph()
    {
        cout << V << endl;
        for (int i = 0; i < V; i++)
        {
            for (int j = 0; j < V; j++)
            {
                cout << setw(3) << adj_mat[i][j];
            }
            cout << endl;
        }
    }

    bool bfs_path(int **rgraph, int *parent, int src, int dest)
    {
        bool visited[V];
        memset(visited, false, sizeof(visited));

        queue<int> bfsq;
        bfsq.push(src);
        visited[src] = true;
        parent[src] = -1;
        while (!bfsq.empty())
        {
            int u = bfsq.front();
            bfsq.pop();

            for (int i = 0; i < V; i++)
            {
                if (rgraph[u][i] > 0 && !visited[i])
                {
                    parent[i] = u;
                    // cout << u << "-->" << i << endl;
                    bfsq.push(i);
                    visited[i] = true;
                    if (i == dest)
                    {
                        return true;
                    }
                }
            }
        }

        return false;
    }

    int ford_fulkerson(int source, int sink)
    {
        int *parent = new int[V];
        int **rgraph = new int *[V];
        for (int i = 0; i < V; i++)
            rgraph[i] = new int[V];

        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                rgraph[i][j] = adj_mat[i][j];

        int max_flow = 0;

        while (bfs_path(rgraph, parent, source, sink))
        {
            int to = sink;
            int path_min = INT_MAX;
            while (parent[to] != -1)
            {
                int from = parent[to];
                path_min = min(path_min, rgraph[from][to]);
                to = from;
            }

            to = sink;
            while (parent[to] != -1)
            {
                int from = parent[to];
                rgraph[from][to] -= path_min;
                rgraph[to][from] += path_min;
                to = from;
            }

            max_flow += path_min;
        }

        // Finding the node with maximum inflow or out flow.
        find_max_node_flow(rgraph, source, sink);
        // Finding the min-cut.
        print_mincut(rgraph, source, sink);
        cout<<max_flow<<"\n";
        return max_flow;
    }

    void find_max_node_flow(int **rgraph, int source, int sink)
    {
        int node_flow[V];
        memset(node_flow, 0, sizeof(node_flow));

        for (int i = 0; i < V; i++)
        {
            for (int j = 0; j < V; j++)
            {
                if (adj_mat[i][j] > 0)
                {
                    node_flow[i] += rgraph[j][i];
                }
            }
        }

        int min_flow = 0;
        int index = 0;
        for (int i = 0; i < V; i++)
        {
            //cout<<node_flow[i]<<" ";
            if (node_flow[i] > min_flow && i != source && i != sink)
            {
                min_flow = node_flow[i];
                index = i;
            }
        }
        cout<<"a)"<<endl;
        cout << index + 1 << "," << min_flow << endl;
    }

    void print_mincut(int **rgraph, int src, int sink)
    {
        int visited[V];
        memset(visited, false, sizeof(visited));

        queue<int> bfsq;
        bfsq.push(src);
        visited[src] = true;

        while (!bfsq.empty())
        {
            int u = bfsq.front();
            bfsq.pop();

            for (int i = 0; i < V; i++)
            {
                if (rgraph[u][i] && !visited[i])
                {
                    visited[i] = true;
                    bfsq.push(i);
                }
            }
        }
        cout<<"b)"<<endl;
        cout << "[{" << src + 1;
        for (int i = 0; i < V; i++)
        {
            if (i != src && visited[i])
                cout << "," << i + 1;
        }
        cout << "},{";
        for (int i = 0; i < V; i++)
        {
            if (i != sink && !visited[i])
                cout << i + 1 << ",";
        }
        cout << sink + 1 << "}]" << endl;
    }
};

int main()
{
    //freopen("Problem1/in1.txt", "r", stdin);
    int N, M;
    cin >> N >> M;
    Graph g(N);
    for (int i = 0; i < M; i++)
    {
        int v1, v2, wt;
        cin >> v1 >> v2 >> wt;
        g.make_edge_directed(v1 - 1, v2 - 1, wt);
    }
    int source, sink;
    cin >> source >> sink;

    g.ford_fulkerson(source - 1, sink - 1);

    return 0;
}