#include<iostream>
#include<queue>
#include<iomanip>
using namespace std;
typedef pair<int,int> pi;
typedef pair<pi,int> P;
double help_fun(P &A)
{
    int q = A.first.second + A.second;
    if (q == 0) return (double)(A.first.first);
    else
    {
        return ((double)(A.second + 1) / (q + 1) - (double)A.second / q) * A.first.first;
    }
}

class cmp
{
public:
    bool operator()(P &a,P&b) const
    {
        return help_fun(a) < help_fun(b);
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    int N,k,c,p;
    double ans = 0;
    cin >> N >> k;
    priority_queue<P,vector<P>,cmp> Pq;
    for(int i = 0;i < N;i++)
    {
        cin >> c >> p;
        Pq.push(make_pair(make_pair(c,p),0));
    }
    
    while(k > 0)
    {
        P pi = Pq.top();
        Pq.pop();
        pi.second++;
        Pq.push(pi);
        k--;
    }
    
    while(!Pq.empty())
    {
        if(Pq.top().second != 0)
        {
            P p = Pq.top();
            ans += (double)p.second / (p.first.second+p.second) * p.first.first;
        }
        Pq.pop();
    }
    cout << fixed << setprecision(10) << ans;
    return 0;
}