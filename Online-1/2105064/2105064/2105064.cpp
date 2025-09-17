#include<iostream>
#include <vector>
#include <tuple>
#include <algorithm>
#include<bits/stdc++.h>

using namespace std;
class DSU
{
    int V;
    int *parent;
    int *rank;

public:
    DSU(int V)
    {
        this->V = V;
        this->parent = new int[V];
        this->rank = new int[V];
        for (int i = 0; i < V; i++)
        {
            parent[i] = i;
            rank[i] = 1;
        }
    }

    int find(int x)
    {
        if (parent[x] == x)
        {
            return x;
        }
        else
        {
            int res = find(parent[x]);
            parent[x] = res;
            return res;
        }
    }

    void combine(int x, int y)
    {
        int xpar = find(x);
        int ypar = find(y);

        if (xpar == ypar)
            return;
        else
        {
            if (rank[x] < rank[y])
            {
                parent[xpar] = ypar;
            }
            else if (rank[x] > rank[y])
            {
                parent[ypar] = xpar;
            }
            else
            {
                parent[ypar] = xpar;
                rank[xpar]++;
            }
        }
    }

    ~DSU()
    {
        delete[] parent;
        delete[] rank;
    }
};
class Graph{
    int V;
    vector<pair<int,int>> pointlist;
    vector<tuple<int,int,int>> edge_list;
    int mstweight=0;
    public:
    Graph(int V)
    {
        this->V=V;
    }

    void take_point(int x,int y)
    {
        pointlist.push_back(make_pair(x,y));
    }

    void build_Graph()
    {
        for(int i=0;i<V;i++)
        {
            for(int j=i+1;j<V;j++)
            {
                int dist=abs(pointlist[i].first-pointlist[j].first)+abs(pointlist[i].second-pointlist[j].second);
                edge_list.push_back(make_tuple(dist,i,j));
            }
        }
    }

    void Kruskal_MST()
    {
        sort(edge_list.begin(), edge_list.end());

        DSU checker(V);

        for (int i = 0; i < edge_list.size(); i++)
        {
            int vertex1, vertex2;
            vertex1 = get<1>(edge_list[i]);
            vertex2 = get<2>(edge_list[i]);

            if (checker.find(vertex1) != checker.find(vertex2))
            {
                checker.combine(vertex1, vertex2);
                mstweight += get<0>(edge_list[i]);
            }
        }

        cout<<mstweight<<endl;
    }

};

int main()
{
    int n;
    cin>>n;
    Graph g(n);
    for(int i=0;i<n;i++)
    {
        int x,y;
        cin>>x>>y;
        g.take_point(x,y);
    }

    g.build_Graph();
    g.Kruskal_MST();

    return 0;
}