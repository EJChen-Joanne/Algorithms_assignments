#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    unsigned long long N,L,k;
    unsigned long long weight;
    cin >> N >> L >> k;
    vector<unsigned long long> A;

    for (int i =0;i < N;i++)
    {
        cin >> weight;
        A.push_back(weight);
    }

    std::sort(A.begin(),A.end(),greater<unsigned long long>());
    unsigned long long times = 0;
    int last = A.size()-1;

    for (int i = 0;i < A.size() && i <= last;i++)
    {
        if (A[i]+A[last] <= L)//find a pair
        {
            times++;
            last--;
        }
        else//cannot find a pair
        {
            times++;
        }
    }

    cout << (k*times*2);

    A.clear();
    return 0;
}
