#include<iostream>
#include<map>
#include<vector>
#include<tuple>
#include<utility>
#include<bits/stdc++.h>

using namespace std;

class Graph
{
    int vertex_count;
    vector<pair<int, int>> *adj_list;
    vector<int> taxes;

    //int *parent;

    int *price;

public:
    Graph(int V)
    {
        this->vertex_count = V;
        adj_list = new vector<pair<int, int>>[vertex_count];

        //parent=new int[vertex_count];
        price=new int[vertex_count];

    }

    void add_tax_cost(int cost)
    {
        taxes.push_back(cost);
    }

    void add_edge_undirected(int vertex1, int vertex2, int weight)
    {
        adj_list[vertex1].push_back(make_pair(vertex2, weight));
        adj_list[vertex2].push_back(make_pair(vertex1, weight));
    }

    void dijkstra()
    {

        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
        pq.push(make_pair(0,0));
        //parent[0]=-1;
        price[0]=0;
        while(!pq.empty())
        {
            pair<int,int> s=pq.top();
            pq.pop();
            int cost=s.first;
            int vertex=s.second;

            if(vertex==(vertex_count-1))
                {
                    cout<<cost;
                    break;
                }//new condition added

            for(auto v:adj_list[vertex])
            {
                //parent[v.first]=vertex;
                price[v.first]=cost+taxes[v.first];
                pq.push(make_pair(cost+taxes[v.first],v.first));
            }
        }

        //cout<<price[vertex_count-1];
        //output statement commented

    }

    // void print_path()
    // {
    //     print(vertex_count-1);
    // }

    // void print(int v)
    // {
    //     if(v==-1)
    //         return;
    //     print(parent[v]);
    //     cout<<"->"
    // }
};

int main()
{
    //freopen("Question_1/in1.txt", "r", stdin);
    int N, M;
    cin >> N >> M;
    Graph g(N);
    for (int i = 0; i < N; i++)
    {
        int cost;
        cin >> cost;
        g.add_tax_cost(cost);
    }

    for (int i = 0; i < M; i++)
    {
        int v1, v2, wt;
        cin >> v1 >> v2;
        g.add_edge_undirected(v1 - 1, v2 - 1, 0);
    }//input format fixed.no need to take input weight
    g.dijkstra();
    //g.print_path();
    return 0;
}
