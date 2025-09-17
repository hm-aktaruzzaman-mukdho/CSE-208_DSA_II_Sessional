#include <bits/stdc++.h>
using namespace std;

class Graph
{

    int vertex_count;
    int edge_count;
    vector<tuple<int, int, int>> edge_list;

public:
    Graph(int V, int E)
    {
        this->vertex_count = V;
        this->edge_count = E;
    }

    void make_edge_directed(int source, int destination, int weight)
    {
        edge_list.push_back(make_tuple(source, destination, weight));
    }

    int bellman_ford(int source, int destination)
    {
        int distance[vertex_count];

        for (int i = 0; i < vertex_count; i++)
        {
            distance[i] = INT_MAX;
        }

        distance[source] = 0;
        // Calculating distance.
        for (int i = 1; i <= (vertex_count - 1); i++)
        {
            for (int j = 0; j < edge_list.size(); j++)
            {
                int src = get<0>(edge_list[j]);
                int dest = get<1>(edge_list[j]);
                int weight = get<2>(edge_list[j]);

                if ((distance[src] != INT_MAX) && (distance[dest] > (distance[src] + weight)))
                    distance[dest] = distance[src] + weight;
            }
        }

        // Checking if the graph has negative cycle or not
        for (int j = 0; j < edge_list.size(); j++)
        {
            int src = get<0>(edge_list[j]);
            int dest = get<1>(edge_list[j]);
            int weight = get<2>(edge_list[j]);

            if ((distance[src] != INT_MAX) && (distance[dest] > (distance[src] + weight)))
                return INT_MAX;
        }

        return distance[destination];
    }

    void find_lowest_weight(int vertex1, int vertex2, int lowerlimit, int upperlimit, int source, int destination)
    {
        int initial_dist=bellman_ford(source,destination);
        int mindistance = INT_MAX;
        int minweight;

        for (int i = lowerlimit; i <= upperlimit; i++)
        {
            edge_list.push_back(make_tuple(vertex1, vertex2, i)); // Creating new edge between given vertices
            this->edge_count++;
            int dist = bellman_ford(source, destination);
            //cout << dist << endl;
            
            if (dist < mindistance)
            {
                mindistance = dist;
                minweight = i;
            }
            edge_list.pop_back();
            this->edge_count--;
        }
        if (mindistance >=initial_dist)
        {
            cout << "Impossible" << endl;
            return;
        }
        else
            cout << minweight << " " << mindistance << endl;
    }
};

int main()
{
    freopen("Question_2/in6.txt", "r", stdin);
    int N, M;
    cin >> N >> M;
    Graph g(N, M);
    for (int i = 0; i < M; i++)
    {
        int s, d, wt;
        cin >> s >> d >> wt;
        g.make_edge_directed(s - 1, d - 1, wt);
    }

    int vertex_choice1, vertex_choice2;
    int lowerlimit, upperlimit;
    int source, destination;
    cin >> vertex_choice1 >> vertex_choice2;
    cin >> lowerlimit >> upperlimit;
    cin >> source >> destination;
    g.find_lowest_weight(vertex_choice1 - 1, vertex_choice2 - 1, lowerlimit, upperlimit, source - 1, destination - 1);

    return 0;
}