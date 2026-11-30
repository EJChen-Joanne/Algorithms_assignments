#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <utility>
#include <list>
#include <queue>
#include<climits>
#define N 200100
using namespace std;
long long mod = 1000000007;
typedef pair<int,int> pi;//first = adjacent vertex, second = the weight of edge<u,v>

class Graph
{
public:
    int num; //total number of vertex//
    long long res;
    vector<list<pi> > adj_list;
    vector< vector<pi> > g;
    vector<int> subsize;
    Graph(int);
    void add_edge(int,int,int);
    void Prim();
    void dfs(int,int,int);
};

Graph::Graph(int v)
{
    this->num = v;
    res = 0;
    adj_list.resize(num);
    g.resize(N);
    subsize = vector<int>(N,0);
}

void Graph::add_edge(int u,int v,int c)
{
    adj_list[u].push_back(make_pair(v,c));
    adj_list[v].push_back(make_pair(u,c));
}

void Graph::dfs(int node,int cost,int parent)
{
    subsize[node] = 1; //subsize of each node starts with one
    for(auto it = g[node].begin();it != g[node].end();++it)
    {
        int next=it->first;
        int c = it->second;
        if(next!=parent)
        {
            dfs(next,c,node);
            subsize[node] += subsize[next]; //subsize[node]+=(subsize[of all of it's child node)
        }
    }
    res = ((((((long long)(num-subsize[node])%mod) * ((long long)subsize[node]%mod))%mod) * (((long long)cost)%mod))%mod + res%mod)%mod;
}

void Graph::Prim()
{
    vector<int> key(num, INT_MAX);
    vector<int> parent(num, -1);
    vector<bool> visited(num, false);
    key[0] = 0;
    parent[0] = 0;

    priority_queue< pi,vector<pi>,greater<pi> > PQ;//ordered by the 1st value: key//
    for (int i = 0;i < num;i++)
    {
        PQ.push(make_pair(key[i],i));
    }

    while (!PQ.empty())
    {
        pi top = PQ.top();//vertex with min key//
        int u = top.second;//picked vertex
        PQ.pop();
        visited[u] = true;

        list<pi>::iterator it;
        for (it = adj_list[u].begin(); it != adj_list[u].end() ; ++it)
        {
            int v = it->first; //adjacent vertex//
            int v_weight = it-> second; //weight of edge<u,v>

            if (visited[v] == false && v_weight < key[v])//visited[v] == false && v.key > v.weight
            {
                parent[v] = u;
                key[v] = v_weight;
                PQ.push(make_pair(key[v],v));//reset PQ//
            }
        }
    }

    for(int i = 0;i < num;i++)
    {
        if(parent[i] == -1)
        {
            cout << -1;
            return;
        }
    }

    for(int i = 0;i < num;i++)
    {
        //cout << "check: " << i << " " << parent[i] << " " << key[i]<<endl;
        if(i != parent[i])
        {
            g[i+1].push_back(make_pair(parent[i]+1,key[i]));
            g[parent[i]+1].push_back(make_pair(i+1,key[i]));
        }
    }

    dfs(1,0,-1);

    long long MST = 0;

    vector<int>::iterator i;
    for (i = key.begin();i != key.end();i++)
    {
        MST = (MST + (long long)(*i)) % mod;
    }

    cout << (MST*2) % mod << " ";

    cout << (res*2)%mod;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,m;//n vertex, m edges//
    int u,v,cost;
    cin >> n >> m;
    Graph graph(n);
    for(int i = 0;i < m;i++)
    {
        cin >> u >> v >> cost;
        graph.add_edge(u-1,v-1,cost);
    }

    if(m < n-1)
    {
        cout << -1;
        return 0;
    }

    graph.Prim();

    return 0;
}