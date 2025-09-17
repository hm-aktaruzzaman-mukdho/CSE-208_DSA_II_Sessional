#include <bits/stdc++.h>

using namespace std;

class Graph
{
    // class State
    // {
    // public:
    //     int vertex, capacity;
    //     State() {}
    //     State(int vertex, int capacity)
    //     {
    //         this->vertex = vertex;
    //         this->capacity = capacity;
    //     }
    // };

    int vertex_count, capacity;
    vector<pair<int, int>> *adj_list;
    vector<int> fuelcost;

    //vector<pair<int, State>> *stategraph;

public:
    Graph(int V, int capacity)
    {
        this->vertex_count = V;
        this->capacity = capacity;
        adj_list = new vector<pair<int, int>>[vertex_count];

        // stategraph= new vector<pair<int, State>>[vertex_count*capacity];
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

    void make_state_graph()
    {
    }

    void Shortest_path_cost(int source, int destination)
    {
        //Creating minheap for dijkstra's algorithm
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        //vector to store the smallest distance of each vertex from source.
        vector<int> dist(vertex_count, INT_MAX);

        pq.push(make_pair(0, source));
        dist[source] = 0;

        while (!pq.empty())
        {
            int u = pq.top().second;
            pq.pop();

            for (auto i : adj_list[u])
            {
                int v = i.first;
                int weight = i.second;

                if (dist[v] > (dist[u] + weight))
                {
                    dist[v] = dist[u] + weight;
                    pq.push(make_pair(dist[v],v));
                }
            }
        }
        cout<<dist[destination]<<endl;
    }
};

int main()
{
    freopen("Question_1/in.txt","r",stdin);
    int N,M,C;
    cin>>N>>M>>C;
    Graph g(N,C);
    for(int i=0;i<N;i++)
    {
        int cost;
        cin>>cost;
        g.add_fuel_cost(cost);
    }

    for(int i=0;i<M;i++)
    {
        int v1,v2,wt;
        cin>>v1>>v2>>wt;
        g.add_edge_undirected(v1-1,v2-1,wt);
    }
    int source,destination;
    cin>>source>>destination;
    g.Shortest_path_cost(source-1,destination-1); 
}