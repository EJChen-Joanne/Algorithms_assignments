#include<iostream>
#include<vector>
#include<algorithm>
#include<climits>
using namespace std;

int main()
{
    int N,T;
    cin >> N >> T;
    long long input[T][N];
    for(int i = 0;i < T;i++)
    {
        for(int j = 0;j < N;j++)
        {
            cin >> input[i][j];
        }
    }

    long long dp[T][N+2];
    for(int i = 0;i < T;i++)
    {
        for(int j = 0;j < N+2;j++)
        {
            dp[i][j] = LLONG_MIN;
        }
    }
    for(int i = 0;i < N;i++)
    {
        dp[0][i+1] = input[T-1][i];
    }
    
    for(int i = 1;i < T;i++)
    {
        for(int j = 1;j<=N;j++)
        {
            dp[i][j] = max(dp[i-1][j-1], max(dp[i-1][j], dp[i-1][j+1])) + input[T-i-1][j-1] ;
            //cout << "check: " << i << " " << j << " " << dp[i][j] <<endl;
        }
    }

    for(int i = 1;i <= N;i++)
    {
        cout << dp[T-1][i] << " ";
    }

    return 0;
}