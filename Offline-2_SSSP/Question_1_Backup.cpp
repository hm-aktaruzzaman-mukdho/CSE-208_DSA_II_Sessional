#include <bits/stdc++.h>

using namespace std;

class Graph
{
    int vertex_count, capacity;
    vector<pair<int, int>> *adj_list;
    vector<int> fuelcost;

    int **distances;

public:
    Graph(int V, int capacity)
    {
        this->vertex_count = V;
        this->capacity = capacity;
        adj_list = new vector<pair<int, int>>[vertex_count];

        distances = new int *[vertex_count];
        for (int i = 0; i < vertex_count; i++)
        {
            distances[i] = new int[capacity];
        }
    }

    void add_fuel_cost(int cost)
    {
        fuelcost.push_back(cost);
    }

    void add_edge_undirected(int vertex1, int vertex2, int weight)
    {
        adj_list[vertex1].push_back(make_pair(vertex2, weight));
        adj_list[vertex2].push_back(make_pair(vertex1, weight));
    }

    int dijkstra(int source, int destination)
    {
        for (int i = 0; i < vertex_count; i++)
        {
            for (int j = 0; j < capacity; j++)
                distances[i][j] = INT_MAX;
        }

        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        pq.push(make_tuple(0, source, 0));

        while (!pq.empty())
        {
            tuple<int, int, int> s = pq.top();
            pq.pop();
            int vertex = get<1>(s);
            int state = get<2>(s);
            int dist = get<0>(s);
            if (distances[vertex][state] > dist)
                distances[vertex][state] = dist;

            for (auto p : adj_list[vertex])
            {
                //cout<<"New edge taken"<<endl;
                int v = p.first, w = p.second;
                for (int i = capacity - state; i >= 0 && state + i - w >= 0; i--)
                {
                    //cout<<"Capacity: "<<capacity<<" State: "<<state<<" Weight: "<<w<<" Value i: "<<i<<endl;
                    if (distances[v][state + i - w] > dist + i * fuelcost[vertex])
                    {
                        //cout<<"--Changing Distance.";
                        distances[v][state + i - w] = dist + i * fuelcost[vertex];
                        //cout<<distances[v][state + i - w]<<endl;
                        pq.push(make_tuple(dist + i * fuelcost[vertex], v, state + i - w));
                    }
                }
            }
        }

        return distances[destination][0];
    }
};

int main()
{
    freopen("Question_1/in1.txt", "r", stdin);
    int N, M, C;
    cin >> N >> M >> C;
    Graph g(N, C);
    for (int i = 0; i < N; i++)
    {
        int cost;
        cin >> cost;
        g.add_fuel_cost(cost);
    }

    for (int i = 0; i < M; i++)
    {
        int v1, v2, wt;
        cin >> v1 >> v2 >> wt;
        g.add_edge_undirected(v1 - 1, v2 - 1, wt);
    }
    int source, destination;
    cin >> source >> destination;
    int cost = g.dijkstra(source - 1, destination - 1);
    if (cost == INT_MAX)
        cout << "Impossible" << endl;
    else
        cout << cost;
    int x;
    cin>>x;
    return 0;
}