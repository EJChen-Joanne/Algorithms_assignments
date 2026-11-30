#include<iostream>
#include<vector>
#include<cmath>
#include<algorithm>
using namespace std;

class Disjoint
{
public:
    vector<int> parent;
    vector<int> rank;
    int n;
    Disjoint(int n)
    {
        this->n = n;
        for(int i = 0;i < n;i++)
        {
            rank.push_back(0);
            parent.push_back(i);
        }
    }
    int find(int a)
    {
        if(parent[a] != a)//it's not root
        {
            parent[a] = find(parent[a]);
        }
        return parent[a];
    }
    void merge(int a,int b)
    {
        int x = find(a);
        int y = find(b);
        if(rank[x] > rank[y])
        {
            parent[y] = x;
        }
        else//rank[x] <= rank[y]
        {
            parent[x] = y;
        }

        if(rank[x] == rank[y]) rank[y]++;
    }
    bool check_connect()
    {
        vector<int>::iterator itr = max_element(this->rank.begin(),this->rank.end());
        int idx = distance(this->rank.begin(),itr);
        for(int i = 0;i < n;i++)
        {
            if(parent[idx] != find(i)) return false;
        }
        return true;
    }
};

class Edge
{
public:
    int source;
    int dest;
    long long cost;
    Edge(int a,int b,long long c):source(a),dest(b),cost(c){}
};

bool cmp(Edge* a,Edge* b)
{
    return a->cost < b->cost;//sort from small to large
}
class Kruskal
{
private:
    bool kruskal_min()
    {
        sort(this->edge_list.begin(),this->edge_list.end(),cmp);
        Disjoint ds(V);
        for(auto &a : edge_list)
        {
            int s = a->source;
            int d = a->dest;
            int root_s = ds.find(s), root_d = ds.find(d);
            if(root_s != root_d)
            {
                ans_min += a->cost;
                ds.merge(root_s,root_d);
            }
        }
        if(!ds.check_connect()) return false;
        return true;
    }
    bool kruskal_max()
    {
        Disjoint ds(V);
        for(int i = E-1; i >= 0;i--)
        {
            int s = edge_list[i]->source;
            int d = edge_list[i]->dest;
            int root_s = ds.find(s), root_d = ds.find(d);
            if(root_s != root_d)
            {
                ans_max += edge_list[i]->cost;
                ds.merge(root_s,root_d);
            }
        }
        if(!ds.check_connect()) return false;
        return true;
    }
public:
    vector<Edge*> edge_list;
    int V,E;
    long long ans_min,ans_max;
    Kruskal(int v,int e)
    {
        this->V = v;
        this->E = e;
        this->ans_min = 0;
        this-> ans_max = 0;
    }
    void add_edge(int a,int b,long long c)
    {
        Edge* e = new Edge(a,b,c);
        edge_list.push_back(e);
    }
    bool kruskalDrive(long long k)
    {
        bool flag = false;
        if(this->kruskal_min()) flag = true;
        if(this->kruskal_max()) flag = true;

        if(k > ans_max || k < ans_min || flag == false) return false;
        return true;
    }
};

bool check_exist(long long F,long long S,long long k,int N)
{
    double x;
    if(F != S)
    {
        x = (double)(k - (S*(long long)(N-1))) / (double)(F-S);
        x = abs(x);
        long long temp = floor(x);
        return (x == temp);
    }
    else return (k == S*(long long)(N-1));
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    long long K,F,S;
    int T,N,M,u,v;
    char C;
    cin >> T;
    for(int i = 0;i < T;i++)
    {
        cin >> N >> M >> K >> F >> S;
        Kruskal kru(N,M);
        for(int j = 0;j < M;j++)
        {
            cin >> u >> v >> C;
            if(C == 'F') kru.add_edge(u,v,F);
            else if(C == 'S') kru.add_edge(u,v,S);
        }
        if(!check_exist(F,S,K,N))
        {
            cout << "No" << '\n';
        }
        else
        {
            if(kru.kruskalDrive(K))
            {
                cout << "Yes" << '\n';
            }
            else cout << "No" << '\n';
        }
    }
    return 0;
}