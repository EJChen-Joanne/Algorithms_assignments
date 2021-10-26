#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int N,input;
    cin >> N;
    vector<int> Con;

    for (int i = 0;i<N;i++)
    {
        cin >> input;
        Con.push_back(input);
    }

    std::sort(Con.begin(),Con.end(),greater<int>());

    long int result = 1;
    int idx =0;

    for (int a = N; a > 0;a--)
    {
        for (;idx<N;idx++)
        {
            if (Con[idx] < a)
            {
                break;
            }
        }
        result *= (idx-(N-a));
        if (result == 0) break;
        result %= 1000000007;
    }

    cout << result;

    Con.clear();

    return 0;
}
