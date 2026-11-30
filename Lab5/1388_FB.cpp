#include<iostream>
#include<vector>
#include<utility>
#include<set>
using namespace std;
vector<int> decessor;
vector<bool> visited;
vector<set<int> > adj_list;
vector<pair<char,pair<int,int> > > Event;
vector<bool> Ans;
vector<int> Set_size;

void add_edge(int u,int v)
{
    adj_list[u].insert(v);
    //adj_list[v].insert(u);
}

void remove_edge(int u,int v)
{
    auto it = adj_list[u].find(v);
    adj_list[u].erase(it);
}

int root(int i)
{
    if(decessor[i] != i) decessor[i] = root(decessor[i]);
    return decessor[i];
}

void union_opeation(int a,int b)
{
    int root_a = root(a);
    int root_b = root(b);
    if(root_a == root_b) return;

    if (Set_size[root_a] > Set_size[root_b])
    {
        decessor[root_b] = decessor[root_a];
        Set_size[root_a] += Set_size[root_b];
    }
    else
    {
        decessor[root_a] = decessor[root_b];
        Set_size[root_b] += Set_size[root_a];
    }
}

void check_connect(int a,int b)
{
    if(root(a)==root(b)) Ans.push_back(true);
    else Ans.push_back(false);
}
/*
void DFS(int start,int before)
{
    visited[start] = true;
    union_opeation(start,before);
    set<int>::iterator it = adj_list[start].begin();
    for(;it!=adj_list[start].end();++it)
    {
        if(!visited[*it])
        {
            DFS(*it,start);
        }
    }
}

void DFS_driver(int N)
{
    for(int i = 0; i < N;i++)
    {
        if(!visited[i])
        {
            DFS(i,i);//-1 represents it is the root
        }
    }
}
*/

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int N,M,Q;
    cin >> N >> M >> Q;
    visited = vector<bool>(N,false);
    adj_list.resize(N);
    int u,v;
    for(int i = 0;i < M;i++)
    {
        cin >> u >> v;
        if(u <= v) add_edge(u,v);
        else add_edge(v,u);
    }

    for(int i = 0;i < N;i++)
    {
        decessor.push_back(i);
        Set_size.push_back(1);
    }

    char event;
    for(int i = 0;i < Q;i++)
    {
        cin >> event >> u >> v;
        if(event == 'U')
        {
            if(u <= v) remove_edge(u,v);
            else remove_edge(v,u);
        }
        Event.push_back(make_pair(event,make_pair(u,v)));
    }

    //DFS_driver(N);
    //init//
    for(int i = 0;i < N;i++)
    {
        for(auto &a : adj_list[i])
        {
            union_opeation(i,a);
        }
    }

    for(auto it = Event.rbegin();it != Event.rend();it++)
    {
        int a = it->second.first, b = it->second.second;
        if(it->first == 'A') check_connect(a,b);
        else if(it->first == 'U') union_opeation(a,b);
    }

    for(auto it = Ans.rbegin();it!=Ans.rend();++it)
    {
        if(*it == true) cout << "YES"<<'\n';
        else cout << "NO"<<'\n';
    }

    return 0;
}