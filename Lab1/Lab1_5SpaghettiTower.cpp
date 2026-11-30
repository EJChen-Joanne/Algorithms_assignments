#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int N,k,Q;
    unsigned long long x,l;
    cin >> N >> k;
    int num;
    vector<int> S;

    for (int i = 0;i < N;i++)
    {
        cin >> num;
        S.push_back(num);
    }

    std::sort(S.begin(),S.end());

    cin >> Q;
    for (int i =0;i <Q;i++)
    {
        cin >> x >> l;
        long long upper = std::min(l,k*x);

        auto up_it = std::upper_bound(S.begin(),S.end(),upper);
        auto low_it = std::lower_bound(S.begin(),S.end(),x);

        long long ans = (long long)0;

        for (auto j = 1;j <= k;j++)
        {
            if (low_it < up_it)
            {
                auto it = upper_bound(low_it,up_it,x*(j+1)-1);
                long long temp = distance(low_it,it);
                ans+=(long long)(temp*j);
                low_it = it;
            }
        }
        cout << ans<< '\n';
    }

    S.clear();

    return 0;
}
