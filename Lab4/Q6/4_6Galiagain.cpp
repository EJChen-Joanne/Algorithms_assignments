#include<iostream>
#include<vector>
#include<climits>
#include<algorithm>
#include<utility>
using namespace std;
typedef pair<int,int> PI;
vector<int> table;
int* coins;

bool cmp(const PI &a,const PI &b)
{
	return a.second < b.second;
}

int minCoins(int m, int V,int start)
{
	for (int i = start+1; i<=V; i++)//total change number
	{
		for (int j=0; j<m; j++)
		{
			if(coins[j] <= i)
			{
				table[i] = min(table[i-coins[j]]+1,table[i]);
			}
		}
	}

	return table[V];
}

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int N,Q;
	cin >> N;
	coins = new int[N];
	for(int i = 0;i < N;i++)
	{
		cin >> coins[i];
	}
	cin >> Q;
	vector<PI> ans;
	unsigned long long bill,V;
	int num,cur,before;
	for(int i = 1;i <= Q;i++)
	{
		cin >> bill;
		unsigned long long total = 0;
		for(int j = 0;j < N;j++)
		{
			cin >> num;
			total += (unsigned long long)num*coins[j];
		}
		V = total - bill;
		ans.push_back(make_pair(i,V));
	}

	sort(ans.begin(),ans.end(),cmp);
	V = ans[Q-1].second;//access max value
	
	table.resize(V+1);
	table[0] = 0;
	for (int i=1; i<=V; i++)
	{
		table[i] = INT_MAX;
	}
	before = 0;
	for(int i = 0;i < Q;i++)
	{
		cur = ans[i].second;
		if(cur == 0) continue;
		else ans[i].second = minCoins(N,cur,before);
		before = cur;
	}

	sort(ans.begin(),ans.end());
	for(auto it = ans.begin();it!=ans.end();++it)
	{
		cout << it->second << '\n';
	}

	delete []coins;

	return 0;
}