//0/1 knaspack problem
#include<iostream>
#include<vector>
#include<utility>
#include<algorithm>
using namespace std;
typedef pair<int,int> PI;

bool cmp(const pair<PI,int> &a,const pair<PI,int> &b)
{
    return a.first.first < b.first.first;
}

int start = 0;
int countRange(vector<int> &Arr,int b1,int b2)
{
    int count = 0;
    int i;
    for(i = start;i < Arr.size();i++)
    {
        if(Arr[i]>=b1 && Arr[i] <= b2)
        {
            count++;
        }
        else if(Arr[i] > b2)
        {
            start = i;
            break;
        }
    }

    return count;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int N,M,S;
    cin >> N >> M >> S;
    vector<int> game;
    int year,num;
    for(int i = 0;i < N;i++)
    {
        cin >> year;
        game.push_back(year);
    }
    sort(game.begin(),game.end());

    int num1,num2,st;
    vector<pair<PI,int> > intervals;
    vector<int> value;//covered game
    vector<int> scientist;//needed scientist
    int total_st = 0, total_cover = 0, Q;
    for(int i = 0;i < M;i++)
    {
        cin >> num1 >> num2 >> st;
        total_st += st;
        intervals.push_back(make_pair(make_pair(num1,num2),st));
    }
    sort(intervals.begin(),intervals.end(),cmp);
    for(int i = 0;i < M;i++)
    {
        Q = countRange(game,intervals[i].first.first,intervals[i].first.second);
        value.push_back(Q);
        scientist.push_back(intervals[i].second);
        total_cover += Q;
    }

    if(S >= total_st) cout << N;
    else
    {
        int dp[M+1][S+1];
        for(int i = 0;i < M;i++)
        {
            for(int j = 0;j < S;j++)
            {
                dp[i][j] = 0;
            }
        }
        for(int i = 1;i <= M;i++)
        {
            for(int j = 1;j <= S;j++)
            {
                if(scientist[i-1] <= j)
                {
                    dp[i][j] = max(dp[i-1][j],value[i-1] + dp[i-1][j-scientist[i-1]]);
                }
                else dp[i][j] = dp[i-1][j];
            }
        }

        /*
        vector<int> dp(S+1,0);

        for(int i = 0;i < M;i++)
        {
            for(int j = S;j - scientist[i] >= 0;j--)
            {
                dp[j] = max(dp[j], dp[j - scientist[i]] + value[i]);
            }
        }
        */
        int unsaved = total_cover - dp[M][S];
        cout << N - unsaved;
    }

    return 0;
}