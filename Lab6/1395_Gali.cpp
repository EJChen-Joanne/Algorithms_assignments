#include<iostream>
#include<vector>
#include<queue>
#include<climits>
#include<limits>
#include<utility>
#include<algorithm>
using namespace std;
vector<vector<int> > adj;//undirected graph represents both original and reversed edges
vector<vector<int> > capacity;//residual capacity
vector<int> parent;
int a = std::numeric_limits<int>::max();
int bfs(int s,int t)//choose augmenting path
{
    fill(parent.begin(),parent.end(),-1);
    parent[s] = -2;
    queue<pair<int,int> > Q;
    Q.push(make_pair(s,a));
    while(!Q.empty())
    {
        int cur = Q.front().first;
        int flow = Q.front().second;
        Q.pop();
        for(int next : adj[cur])
        {
            if(parent[next] == -1 && capacity[cur][next])
            {
                parent[next] = cur;
                int new_flow = min(flow, capacity[cur][next]);
                if(next == t) return new_flow;
                Q.push(make_pair(next,new_flow));
            }
        }
    }
    return 0;
}

int maxflow(int s,int t)
{
    int flow = 0, new_flow;
    while(new_flow = bfs(s,t))
    {
        flow += new_flow;
        int cur = t;
        while(cur != s)
        {
            int prev = parent[cur];
            capacity[prev][cur] -= new_flow;
            capacity[cur][prev] += new_flow;
            cur = prev;
        }
    }
    return flow;
}

int main()
{
    ios_base::sync_with_stdio(false);
    int F,N,M,C,T;
    int input,K;
    int u,v,F_idx = 1,N_idx,M_idx;
    cin >> F >> N >> M;
    int node_len = F*2+N*2+M+2;
    adj.resize(node_len);
    parent.resize(node_len);
    capacity = vector<vector<int> >(node_len,vector<int>(node_len,0));
    for(int i = 0;i < F;i++)
    {
        cin >> input;
        adj[0].push_back(F_idx);
        adj[F_idx].push_back(0);
        capacity[0][F_idx] = INT_MAX;
        adj[F_idx].push_back(F_idx+F);
        adj[F_idx+F].push_back(F_idx);
        capacity[F_idx][F_idx+F] = input;
        F_idx++;
    }
    N_idx = F_idx+F;
    for(int i = 0;i < N;i++)
    {
        cin >> input;
        adj[N_idx].push_back(N_idx+N);
        adj[N_idx+N].push_back(N_idx);
        capacity[N_idx][N_idx+N] = input;
        N_idx++;
    }
    M_idx = N_idx+N;
    for(int i = 0;i < M;i++)
    {
        cin >> input;
        adj[M_idx].push_back(node_len-1);
        adj[node_len-1].push_back(M_idx);
        capacity[M_idx][node_len-1] = input;
        M_idx++;
    }
    cin >> C;
    N_idx -= N;
    for(int i = 0;i < C;i++)//F_idx -> N_idx
    {
        cin >> u >> v >> input;
        adj[F_idx+u-1].push_back(N_idx+v-1);
        adj[N_idx+v-1].push_back(F_idx+u-1);
        capacity[F_idx+u-1][N_idx+v-1] = input;
    }
    cin >> T;
    N_idx += N;
    M_idx -= M;
    for(int i = 0;i < T;i++)//N_idx -> M_idx
    {
        cin >> u >> v >> input;
        adj[N_idx+u-1].push_back(M_idx+v-1);
        adj[M_idx+v-1].push_back(N_idx+u-1);
        capacity[N_idx+u-1][M_idx+v-1] = input;
    }
    cin >> K;

    int ans = maxflow(0,node_len-1);
    cout << (ans <= K ? ans : K);

    return 0;
}