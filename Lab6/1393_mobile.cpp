//implementation of Floyed_Warshall Algorithm
#include<iostream>
#include<vector>
#include<climits>
using namespace std;
vector<vector<long long> > dp;

void floyd_warshall(int n)
{
    for(int t = 0;t < n;t++)
    {
        for(int i = 0;i < n;i++)
        {
            for(int j = 0;j < n;j++)
            {
                if((dp[i][j] > dp[i][t]+dp[t][j]) && dp[i][t] != LLONG_MAX && dp[t][j] != LLONG_MAX)
                {
                    dp[i][j] = dp[i][t]+dp[t][j];
                }
            }
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N,M,u,v,k;
    long long cost;
    cin >> N >> M;
    dp = vector<vector<long long> >(N,vector<long long>(N,LLONG_MAX));
    for(int i = 0;i < M;i++)
    {
        cin >> u >> v >> cost;
        if(u != v)
        {
            dp[u][v] = dp[u][v] <= cost ? dp[u][v] : cost;
        }
    }

    floyd_warshall(N);
    cin >> k;
    for(int i = 0;i < k;i++)
    {
        cin >> u >> v;
        long long ans = (dp[u][v] == LLONG_MAX) ? -1 : dp[u][v];
        cout << ans << '\n';
    }

    return 0;
}