#include<iostream>
#include<vector>

using namespace std;

vector<int> C,P;
int N,k;

bool guess(double x)
{
    double ans = 0;
    for (int i = 0;i < N;i++)
    {
        auto temp = (int)((C[i]/x)-P[i]);
        if (temp > 0)
        {
            ans += temp;
        }
    }

    return ans >= k;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> N >> k;
    int c,p;
    double upper = 0;
    for (int i = 0;i < N;i++)
    {
        cin >> c >> p;
        C.push_back(c);
        P.push_back(p);
        if (c > upper)
        {
            upper = c;//find max c
        }
    }

    double lower = 0;
    while (true)
    {
        double mid = (lower+upper)/2;
        if (upper - lower < 1e-6)//10^-7
        {
            printf("%.07f",mid);
            break;
        }
        if (guess(mid))//could allow greater score
        {
            lower = mid;
        }
        else
        {
            upper = mid;
        }
    }

    C.clear();
    P.clear();
    return 0;
}
