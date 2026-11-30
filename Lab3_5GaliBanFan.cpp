#include<iostream>
#include<vector>
#include<utility>
#include<algorithm>
using namespace std;
typedef pair<unsigned long long,unsigned long long> pi;
bool cmp(const pi &a,const pi &b)
{
    return (a.second > b.second);
}

bool check(vector<pi> &V,vector<pi>& M)
{
    for(auto i = V.begin();i != V.end();++i)
    {
        if(i->second > 0)
        {
            for(auto it = M.begin();it != M.end();it++)
            {
                if((i->second >= it->first) && (it->second > 0))
                {
                    unsigned long long max_need = i->second/it->first;
                    unsigned long long get_money = (max_need < it->second ? max_need : it->second);
                    i->second = i->second - (get_money*it->first);
                    it->second = it->second - get_money;
                }
            }
            if(i->second > 0) return false;
        }
    }

    return true;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int T,N;
    cin >> T;
    for(int t = 0;t < T;t++)//T orders
    {
        cin >> N;
        vector<pi> roommate;
        unsigned long long sum,temp_num;
        vector<pi> money;
        money.push_back(make_pair(1000,0));
        money.push_back(make_pair(500,0));
        money.push_back(make_pair(100,0));
        money.push_back(make_pair(50,0));
        money.push_back(make_pair(10,0));
        money.push_back(make_pair(5,0));
        money.push_back(make_pair(1,0));

        for(int i = 0;i < N;i++)//N people
        {
            cin >> sum;
            unsigned long long pay_sum = 0;
            for(auto it = money.begin();it != money.end();++it)
            {
                cin >> temp_num;
                it->second = it->second + temp_num;//total number of each money
                pay_sum += (it->first*temp_num);
            }
            pay_sum = pay_sum - sum;
            roommate.push_back(make_pair(sum,pay_sum));
        }
        sort(roommate.begin(),roommate.end(),cmp);//sorted paysum in descending order

        if(check(roommate,money)) cout << "Yes";
        else cout << "No";
        cout << '\n';
    }
    return 0;
}