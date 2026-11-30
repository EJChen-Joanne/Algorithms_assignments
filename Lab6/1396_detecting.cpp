#include<iostream>
#include<map>
#include<vector>
#include<climits>
#include<utility>
using namespace std;
long long** graph;
int N;
map<int,pair<int,int> > edge;

long long Floyd()
{
    for(int k = 0;k < N;k++)
    {
        for(int i = 0;i < N;i++)
        {
            for(int j = 0;j < N;j++)
            {
                if((graph[i][j] > graph[i][k]+graph[k][j]) && graph[i][k] != INT_MAX && graph[k][j] != INT_MAX)
                {
                    graph[i][j] = graph[i][k] + graph[k][j];
                }
            }
        }
    }
    
    return graph[0][N-1];
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int M,u,v;
    long long c;
    cin >> N >> M;
    graph = new long long*[N];
    for(int i = 0;i < N;i++)
    {
        graph[i] = new long long[N];
    }
    for(int i = 0;i < N;i++)
    {
        for(int j = 0;j < N;j++)
        {
            graph[i][j] = (i == j ? 0 : INT_MAX);
        }
    }

    for(int i = 0;i < M;i++)
    {
        cin >> u >> v;
        cin >> graph[u-1][v-1];
        edge.insert(make_pair(i,make_pair(u-1,v-1)));
    }

    long long sp = Floyd();

    map<int,pair<int,int> >::iterator it = edge.begin();
    long long dev;
    for(;it!=edge.end();++it)
    {
        bool check = false;
        u = it->second.first;
        v = it->second.second;
        if(u!=0 && v!=N-1)
        {
            if(graph[0][u] == INT_MAX || graph[u][v] == INT_MAX || graph[v][N-1]==INT_MAX) check = true;
            else dev = graph[0][u] + graph[u][v] + graph[v][N-1];
        }
        else if(u == 0 && v==N-1)
        {
            if(graph[u][v] == INT_MAX) check = true;
            else dev = graph[u][v];
        }
        else if(u == 0 && v != N-1)
        {
            if(graph[0][v] == INT_MAX || graph[v][N-1] == INT_MAX) check = true;
            else dev = graph[0][v] + graph[v][N-1];
        }
        else if(u != 0 && v == N-1)
        {
            if(graph[0][u] == INT_MAX || graph[u][v] == INT_MAX) check = true;
            else dev = graph[0][u] + graph[u][v];
        }

        if(check) cout << -1 << '\n';//there is no path
        else
        {
            dev -= sp;
            cout << ((graph[u][v] - dev) < 0 ? -1 : dev) << '\n';
        }
    }

    return 0;
}