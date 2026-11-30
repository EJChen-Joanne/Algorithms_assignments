//Dinic's Algorithm
#include<iostream>
#include<vector>
#include<queue>
#include<list>
#include<climits>
using namespace std;

class Edge
{
public:
	int v ;
	long long flow ;
	long long C;
	int rev ;
    Edge(int a,long long b,long long c,int d):v(a),flow(b),C(c),rev(d){}
};

class Graph
{
	int V;
	int *level;
	vector<Edge> *adj;
public :
	Graph(int V)
	{
		adj = new vector<Edge>[V];
		this->V = V;
		level = new int[V];
	}
	void add_edge(int u, int v, long long C)
	{
		Edge a(v, 0, C, adj[v].size());
		Edge b(u, 0, 0, adj[u].size());
		adj[u].push_back(a);
		adj[v].push_back(b);
	}
    bool BFS(int,int);
	long long sendFlow(int s, long long flow, int t, int ptr[]);
	long long DinicMaxflow(int s, int t);
};

bool Graph::BFS(int s, int t)
{
    for (int i = 0 ; i < V ; i++) level[i] = -1;
  
    level[s] = 0;
    queue<int> q;
    q.push(s);
    vector<Edge>::iterator i ;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (i = adj[u].begin(); i != adj[u].end(); i++)
        {
            Edge &e = *i;
            if (level[e.v] < 0  && e.flow < e.C)
            {
                level[e.v] = level[u] + 1;
                q.push(e.v);
            }
        }
    }

    return level[t] < 0 ? false : true ;
}

long long Graph::sendFlow(int u, long long flow, int t, int start[])
{
    if (u == t)
        return flow;
    
    for (  ; start[u] < adj[u].size(); start[u]++)
    {
        Edge &e = adj[u][start[u]]; 
                                      
        if (level[e.v] == level[u]+1 && e.flow < e.C)
        {
            long long curr_flow = min(flow, e.C - e.flow);
  
            long long temp_flow = sendFlow(e.v, curr_flow, t, start);
  
            if (temp_flow > 0)
            {
                e.flow += temp_flow;
                adj[e.v][e.rev].flow -= temp_flow;
                return temp_flow;
            }
        }
    }

    return 0;
}

long long Graph::DinicMaxflow(int s, int t)
{ 
    long long total = 0;
  
    while (BFS(s, t) == true)
    {
        int *start = new int[V+1];
        for(int i = 0;i < V+1;i++) start[i] = 0;
        while (long long flow = sendFlow(s, 1e9, t, start)) total += flow;
    }
    return total;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int N,Q,u,v;
    long long cost;
    cin >> N;
    Graph g(N+2);
    for(int i = 1;i <= N;i++)
    {
        cin >> cost;
        g.add_edge(0,i,cost);
    }
    for(int i = 1;i <= N;i++)
    {
        cin >> cost;
        g.add_edge(i,N+1,cost);
    }
    cin >> Q;
    for(int i = 0;i < Q;i++)
    {
        cin >> u >> v >> cost;
        g.add_edge(u,v,cost);
        g.add_edge(v,u,cost);
    }

    cout << g.DinicMaxflow(0,N+1);

    return 0;
}