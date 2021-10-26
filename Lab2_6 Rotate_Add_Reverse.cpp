#include<iostream>
#include<vector>
#include<cmath>
#include<algorithm>
using namespace std;


vector<int> Add(vector<int> Arr,int k)
{
    int p;
    p = pow(2,k-1);

    for (int i = 0;i < p;i++)
    {
        Arr[i] = Arr[i]+p;
    }

    return Arr;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;

    vector<int> A = {1};//S0
    int j = 1;

    while(N > 0)
    {
        vector<int> temp1 = Add(A,j);
        reverse(A.begin(),A.end());
        A.insert(A.begin(),temp1.begin(),temp1.end());
        N--;
        j++;
    }

    for (auto &a : A)
    {
        cout << a << " ";
    }

    A.clear();

    return 0;
}
