#include<iostream>
#include<vector>
#include<climits>
using namespace std;

int main()
{
    int N;
    cin >> N;
    vector<int> S(N);
    for(int i = 0;i < N;i++)
    {
        cin >> S[i];
    }
    vector<vector<int> > value(N+1,vector<int>(N+1,0));//calculate combination
    for(int i = 1;i <= N-2;i++)
    {
        for(int j = i;j <= N && j <= i+2;j++)
        {
            value[i][j] = value[i][j-1] + S[j-1];
        }
    }
    vector<vector<int> > dp(N,vector<int>(N));
    for(int i = 0;i < N;i++)
    {
        dp[i][i] = 0;
    }
    for (int len = 3; len <= N; ++len)
    {
        vector<int> nums;
        for(int temp = i;temp<=j;temp++)
        {
            nums.push_back(S[temp]);
        }
        for (int i = 0; i + len <= N; ++i)
        {
            int j = i + len - 1;
            dp[i][j] = INT_MIN;
            for (int t = i; t < j; t+=2)
            {
                dp[i][j] = max(dp[i][j], dp[i][t] + dp[t+1][j]);
            }
            if ((len-1)%2 == 0)
            {
                dp[i][j] += value[j+1] - value[i];
            }
        }
    }

    return 0;
}