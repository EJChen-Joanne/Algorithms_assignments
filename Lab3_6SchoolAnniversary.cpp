#include<iostream>
#include<utility>
#include<vector>
#include<algorithm>
#include<climits>
using namespace std;
long long ans = 0;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    long N,start,last;
    long long cost;
    long s,e;
    cin >> N >> cost;
    cin >> start >> last;

    vector<pair<long,long>> Intervals;
    for (int i = 0;i < N;i++)
    {
        cin >> s >> e;
        Intervals.push_back(make_pair(s,e));
    }
    sort(Intervals.begin(),Intervals.end());//sorted by the right bound in ascending order
    Intervals.push_back({INT_MAX,INT_MAX});

    long cur_last = start-1;

    for(int i = 0;i < N;i++)
    {
        while(Intervals[i].first <= start)
        {
            cur_last = max(Intervals[i].second,cur_last);
            i++;
        }

        start = cur_last;
        ans++;

        if(Intervals[i].first > cur_last || cur_last >= last)
        {
            break;
        }
        i--;
    }

    if (cur_last < last)//cannot cover all
    {
        cout << 0;
    }
    else
    {
        cout << (long long)(ans*cost);
    }

    return 0;
}