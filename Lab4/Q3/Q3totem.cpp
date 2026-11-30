#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
unsigned int mod = 1000000007;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int T,N;
    cin >> T;
    vector<int> input;
    for (int i = 0; i < T; i++)
    {
        cin >> N;//column
        input.push_back(N);
    }
    vector<int>::iterator it = max_element(input.begin(),input.end());
    int max = *it;

    vector<vector<unsigned int> > table(3,vector<unsigned int>(max+1));

    table[0][0] = 0;//upper
    table[1][0] = 0;//lower
    table[2][0] = 1;//empty

    for(int i = 1;i <= max;i++)//any one orientation
    {
        table[0][i] = (table[2][i-1] + table[1][i-1]) % mod;
        table[1][i] = table[2][i-1] % mod;
        table[2][i] = (table[0][i-1] + table[1][i-1] + table[2][i-1]) % mod;
        //cout << "check: " << table[0][i] << " " << table[1][i] << " " << table[2][i] <<endl;
    }

    unsigned int ans;
    for(int i = 0;i < T;i++)
    {
        int col = input[i];
        ans = ((table[2][col]*4)%mod)-3;
        cout << ans << '\n';
    }

    return 0;
}