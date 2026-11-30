#include<iostream>
#include<cmath>
using namespace std;
const long long module = 1000000007;

long long fast_power(long long a,long long b)//calculate a^b % module
{
    long long ans = 1;
    a = a % module;

    while(b > 0)
    {
        if (b&1)//b is odd
        {
            ans = (ans * a) % module;
        }

        b = b >> 1;//b will be even
        a = (a*a) % module;
    }

    return ans;
}

long long geometric(long long i,long long a)
{
    long long res;
    long long temp = fast_power(a,i-1);
    temp--;
    long long m = module;
    long long in = fast_power(a-1,m-2);
    res = (temp * in) % module;

    return res;
}


int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    long long a,b,N;
    bool flag = 0;//if b ispositive
    cin >> a >> b >> N;
    if (b < 0)
    {
        flag = 1;
    }
    long long n;
    for (long long j = 0;j < N ;j++)
    {
        long long ans;
        cin >> n;
        if (n == 1)
        {
            cout << 1 << '\n';
        }
        else
        {
            long long part1 = fast_power(a,n-1);
            long long geo = geometric(n,a);
            long long part2 = ((abs(b) % module )*geo) % module;
            if (flag == 1)
            {
                part2 *= (-1);
                ans = (part1+part2) % module;
                if (ans < 0)//when ans%module is negative
                {
                    ans += module;
                }
            }
            else
            {
                ans = (part1 + part2) % module;
            }

            cout << ans << '\n';
        }
    }

    return 0;
}
