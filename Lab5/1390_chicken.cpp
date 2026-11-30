#include<iostream>
#include <list>
#include <stack>
#include<vector>
#include<algorithm>
#include<queue>
#define NIL -1
using namespace std;
vector<int> number;
vector<bool> Vis;
int Max_num = 0;
//vector<list<int> > scc_list;

class Graph
{
	int V;
	vector<list<int> > adj;
	void SCCUtil(int u, int disc[], int low[], stack<int> *st, bool stackMember[]);
	void DFSUtil(int);
public:
	Graph(int V);
	void addEdge(int v, int w);
	void SCC();
	void DFS();
};

Graph::Graph(int V)
{
	this->V = V;
	adj.resize(V);
}

void Graph::DFSUtil(int a)
{
	int temp = 0;
	temp += number[a];
	queue<int> Q;
	Q.push(a);
	while(!Q.empty())
	{
		int k = Q.front();
		Q.pop();
		for(auto &aa : adj[k])
		{
			if(Vis[aa] == false) temp += number[aa];
			Q.push(aa);
		}
	}

	Max_num = max(Max_num,temp);
}

void Graph::DFS()
{
	for(int i = 0;i < V;i++)
	{
		if(!Vis[i] && number[i]>0)//different start point
		{
			cout << "root: " << i << endl;
			DFSUtil(i);
		}
	}
}

void Graph::addEdge(int v, int w)
{
	adj[v].push_back(w);
}

void Graph::SCCUtil(int u, int disc[], int low[], stack<int> *st, bool stackMember[])
{
	static int time = 0;
	disc[u] = low[u] = ++time;
	st->push(u);
	stackMember[u] = true;
	list<int>::iterator i;
	for (i = adj[u].begin(); i != adj[u].end(); ++i)
	{
		int v = *i;
		if (disc[v] == -1)
		{
			SCCUtil(v, disc, low, st, stackMember);
			low[u] = min(low[u], low[v]);
		}
		else if (stackMember[v] == true) low[u] = min(low[u], disc[v]);
	}

	int w = 0;
	int root, scc_num = 0;
	bool flag = false;
	//list<int> temp;
	if (low[u] == disc[u])
	{
		while (st->top() != u)
		{
			w = (int) st->top();
			scc_num++;
			if(!flag)
			{
				root = w;
				flag = true;
			}
			cout << "check1: " << w << " ";
			//temp.push_back(w);
			stackMember[w] = false;
			st->pop();
		}
		w = (int) st->top();
		scc_num++;
		if(!flag)
		{
			root = w;
			flag = true;
		}
		cout << "check2: " << w << "\n";
		//temp.push_back(w);
		stackMember[w] = false;
		st->pop();
	}

	//scc_list.push_back(temp);
	Vis[root] = false;
	number[root] = scc_num;
}

void Graph::SCC()
{
	int *disc = new int[V];
	int *low = new int[V];
	bool *stackMember = new bool[V];
	stack<int> *st = new stack<int>();

	for (int i = 0; i < V; i++)
	{
		disc[i] = NIL;
		low[i] = NIL;
		stackMember[i] = false;
	}

	for (int i = 0; i < V; i++)
		if (disc[i] == NIL)
			SCCUtil(i, disc, low, st, stackMember);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N,M,u,v;
    cin >> N >> M;
    Graph g(N);

	for(int i = 0;i < N;i++)
	{
		Vis.push_back(true);
		number.push_back(0);
	}

    for(int i = 0;i < M;i++)
    {
        cin >> u >> v;
        g.addEdge(u,v);
    }
	
    g.SCC();
	g.DFS();
	cout << Max_num;

	return 0;
}