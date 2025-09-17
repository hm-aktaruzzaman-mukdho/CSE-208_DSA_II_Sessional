#include <iostream>
#include <cstring>
#include <queue>
#include <vector>
#include <tuple>
#include<iomanip>

using namespace std;

class Graph
{
    int vertex_no;
    int males;
    int females;
    int **graph;

    vector<tuple<int, int, int>> male_list;
    vector<tuple<int, int, int>> female_list;

public:
    Graph(int M, int F)
    {
        this->males = M;
        this->females = F;
    }

    void add_male(int height_inch, int age, int marriage_state)
    {
        male_list.push_back(make_tuple(height_inch, age, marriage_state));
    }

    void add_female(int height_inch, int age, int marriage_state)
    {
        female_list.push_back(make_tuple(height_inch, age, marriage_state));
    }

    void BuildGraph(int src, int sink)
    {
        this->vertex_no = males + females + 2;
        cout<<"Building graph"<<endl;
        graph = new int *[vertex_no];
        for (int i = 0; i < vertex_no; i++)
        {
            graph[i] = new int[vertex_no];
            memset(graph[i], 0, sizeof(int) * vertex_no);
        }

        for (int i = 1; i <= males; i++)
            graph[src][i] = 1;

        for (int i = 1; i <= females; i++)
            graph[males+i][sink] = 1;

        for (int i = 0; i < males; i++)
        {
            int mht, mage, mstate;
            mht = get<0>(male_list[i]);
            mage = get<1>(male_list[i]);
            mstate = get<2>(male_list[i]);
            for (int j = 0; j < females; j++)
            {
                int fht, fage, fstate;
                fht = get<0>(female_list[j]);
                fage = get<1>(female_list[j]);
                fstate = get<2>(female_list[j]);
                if (abs(mage - fage) <6 && abs(fht - mht) < 11 && mstate == fstate)
                {
                    graph[i + 1][males + j + 1] = 1;
                }
            }
        }

        for(int i=0;i<vertex_no;i++)
        {
            for(int j=0;j<vertex_no;j++)
            {
                cout<<setw(12)<<graph[i][j];
            }
            cout<<endl;
        }
        cout<<"Graph building finish"<<endl;
    }

    bool BFS_Path(int **rgraph, int *parent, int source, int dest)
    {
        cout<<"In bfs path"<<endl;
        bool isvisited[vertex_no];
        memset(isvisited, false, sizeof(isvisited));

        queue<int> bfsq;
        isvisited[source] = true;
        bfsq.push(source);
        parent[source] = -1;
        while (!bfsq.empty())
        {
            int v = bfsq.front();
            bfsq.pop();
            for (int i = 0; i < vertex_no; i++)
            {
                if (rgraph[v][i] > 0 && !isvisited[i])
                {
                    isvisited[i] = true;
                    parent[i] = v;
                    bfsq.push(i);
                    if (i == dest)
                        return true;
                }
            }
        }

        return false;
    }

    int ford_fulkerson(int **graph, int src, int sink)
    {
        // rgraph is the new graph we made.stored in graph.

        cout<<"In ford fulkerson"<<endl;
        int max_match = 0;
        int parent[vertex_no];

        while (BFS_Path(graph, parent, src, sink))
        {
            int to=sink;
            while(parent[to]!=-1)
            {
                int from=parent[to];
                cout<<to<<"<-"<<from<<" ";
                graph[from][to]--;
                graph[to][from]++;
                to=from;
                //cout<<"In loop"<<endl;
            }
            cout<<endl;
            max_match++;
        }

        cout<<max_match<<endl;
        return max_match;
    }

    void maximum_match()
    {
        cout<<"Maximum match"<<endl;
        int src = 0, sink = males + females + 1;
        BuildGraph(src, sink);
        ford_fulkerson(graph,src,sink);
    }
};

int main()
{
    freopen("Problem2/in2.txt", "r", stdin);

    int M, F;
    cin >> M >> F;
    Graph g(M, F);
    for (int i = 0; i < M; i++)
    {
        int height, age, state;
        cin >> height >> age >> state;
        //cout<<height<<age<<state<<endl;
        g.add_male(height, age, state);
    }
    for (int i = 0; i < F; i++)
    {
        int height, age, state;
        cin >> height >> age >> state;
        //cout<<height<<age<<state<<endl;
        g.add_female(height, age, state);
    }
    g.maximum_match();

    return 0;
}