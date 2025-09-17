#include<bits/stdc++.h>
#include "Graph.cpp"
using namespace std;
// #include <iostream>
// #include <vector>
// #include <tuple>
// #include <algorithm>
// #include <map>

// using namespace std;

// class DSU
// {
//     int V;
//     int *parent;
//     int *rank;

// public:
//     DSU(int V)
//     {
//         this->V = V;
//         this->parent = new int[V];
//         this->rank = new int[V];
//         for (int i = 0; i < V; i++)
//         {
//             parent[i] = i;
//             rank[i] = 1;
//         }
//     }

//     int find(int x)
//     {
//         if (parent[x] == x)
//         {
//             return x;
//         }
//         else
//         {
//             int res = find(parent[x]);
//             parent[x] = res;
//             return res;
//         }
//     }

//     void combine(int x, int y)
//     {
//         int xpar = find(x);
//         int ypar = find(y);

//         if (xpar == ypar)
//             return;
//         else
//         {
//             if (rank[x] < rank[y])
//             {
//                 parent[xpar] = ypar;
//             }
//             else if (rank[x] > rank[y])
//             {
//                 parent[ypar] = xpar;
//             }
//             else
//             {
//                 parent[ypar] = xpar;
//                 rank[xpar]++;
//             }
//         }
//     }

//     ~DSU()
//     {
//         delete[] parent;
//         delete[] rank;
//     }
// };

// class Graph
// {
//     int V;
//     int mstweight = 0;
//     vector<tuple<int, int, int>> edge_list;

// public:
//     map<tuple<int, int, int>, int> count;
//     vector<vector<tuple<int, int, int>>> mst_edges;

//     Graph(int V)
//     {
//         this->V = V;
//     }

//     void add_edge(int v1, int v2, int wt)
//     {
//         tuple<int, int, int> edge = make_tuple(wt, v1, v2);
//         edge_list.push_back(edge);
//         count[edge] = 0;
//     }

//     void Kruskal_MST()
//     {
//         sort(edge_list.begin(), edge_list.end());

//         DSU checker(V);

//         for (int i = 0; i < edge_list.size(); i++)
//         {
//             int vertex1, vertex2;
//             vertex1 = get<1>(edge_list[i]);
//             vertex2 = get<2>(edge_list[i]);

//             if (checker.find(vertex1) != checker.find(vertex2))
//             {
//                 checker.combine(vertex1, vertex2);
//                 mstweight += get<0>(edge_list[i]);
//             }
//         }

//         // cout<<mstweight<<endl;
//     }

//     void Kruskal_MST_Checker(vector<tuple<int, int, int>> check_edges)
//     {
//         int check_weight = 0;
//         DSU checker(V);

//         for (int i = 0; i < check_edges.size(); i++)
//         {
//             int vertex1, vertex2;
//             vertex1 = get<1>(check_edges[i]);
//             vertex2 = get<2>(check_edges[i]);

//             if (checker.find(vertex1) != checker.find(vertex2))
//             {
//                 checker.combine(vertex1, vertex2);
//                 check_weight += get<0>(check_edges[i]);
//             }
//         }
//         //Filtering by weight.
//         if (check_weight != mstweight)
//             return;
//         // Check if the graph is connected
//         int rep = checker.find(0);
//         for (int i = 1; i < this->V; i++)
//         {
//             if (checker.find(i) != rep)
//                 return;
//         }
//         // counting which edges are taken.
//         for (auto x : check_edges)
//         {
//             count[x]++;
//         }
//         mst_edges.push_back(check_edges);
//     }

//     void All_MST()
//     {
//         Kruskal_MST();
//         vector<tuple<int, int, int>> tempstorage((this->V) - 1, make_tuple(0, 0, 0));
//         combination(tempstorage, 0, 0);
//     }

//     void combination(vector<tuple<int, int, int>> tempstorage, int index, int i)
//     {
//         if (index == (V - 1))
//         {
//             Kruskal_MST_Checker(tempstorage);
//             return;
//         }

//         if (i >= edge_list.size())
//             return;

//         tempstorage[index] = edge_list[i];
//         combination(tempstorage, index + 1, i + 1);
//         combination(tempstorage, index, i + 1);
//     }

//     void print_edge_count()
//     {
//         map<tuple<int, int, int>, int>::iterator it = count.begin();
//         int mstcount = mst_edges.size();
//         while (it != count.end())
//         {
//             cout << get<1>(it->first) << "--" << get<2>(it->first) << " " << get<0>(it->first) << "    ";
//             if (it->second == 0)
//                 cout << "None" << endl;
//             else if (it->second == mstcount)
//                 cout << "Any" << endl;
//             else
//                 cout << "At least One" << endl;
//             it++;
//         }
//     }

//     void print_Critical_Edge()
//     {
//         map<tuple<int, int, int>, int>::iterator it = count.begin();
//         int mstcount = mst_edges.size();
//         cout<<"Critical Edge"<<endl;
//         while(it!=count.end())
//         {
//             if(it->second==mstcount)
//                 cout << "[" << get<1>(it->first) << "--" << get<2>(it->first) << " " << get<0>(it->first) << "]  ";
//             it++;
//         }
//         it=count.begin();
//         cout<<"\nPseudo-critical Edge"<<endl;
//         while(it!=count.end())
//         {
//             if(it->second<mstcount&&it->second>0)
//                 cout << "[" << get<1>(it->first) << "--" << get<2>(it->first) << " " << get<0>(it->first) << "]  ";
//             it++;
//         }
//     }

//     void print_MSTs()
//     {
//         for (auto li : mst_edges)
//         {
//             for (auto tup : li)
//             {
//                 cout << "[" << get<1>(tup) << "--" << get<2>(tup) << " " << get<0>(tup) << "]  ";
//             }
//             cout << endl;
//         }
//     }
// };

int main()
{
    FILE *fp1 = freopen("Question1/in2.txt", "r", stdin);
    FILE *fp2 = freopen("out.txt", "w", stdout);

    int N, M, v1, v2, weight;
    cin >> N >> M;
    Graph g(N);
    for (int i = 0; i < M; i++)
    {
        cin >> v1 >> v2 >> weight;
        g.add_edge(v1, v2, weight);
    }

    // g.Kruskal_MST();
    g.All_MST();
    g.print_MSTs();
    //g.print_edge_count();
    //g.print_Critical_Edge();

    fclose(fp1);
    fclose(fp2);
}