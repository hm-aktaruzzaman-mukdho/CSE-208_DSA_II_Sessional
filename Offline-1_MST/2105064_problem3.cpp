#include<iostream>
#include "Graph.cpp"
using namespace std;

int main()
{
    FILE *fp1 = freopen("Question3/in1.txt", "r", stdin);
    FILE *fp2 = freopen("out.txt", "w", stdout);

    int N, M, v1, v2, weight;
    cin >> N >> M;
    Graph g(N);
    for (int i = 0; i < M; i++)
    {
        cin >> v1 >> v2 >> weight;
        g.add_edge(v1, v2, weight);
    }
    g.All_MST();
    g.print_Critical_Edge();

    fclose(fp1);
    fclose(fp2);
}