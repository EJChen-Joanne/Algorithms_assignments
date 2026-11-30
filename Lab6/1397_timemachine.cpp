#include<cmath>
#include<iostream>
#include<vector>
#include<iostream>
#include<algorithm>
#include<utility>
#include<climits>
#define INF LLONG_MAX/2
using namespace std;
typedef pair<int,int> ipair;
bool flag = false;
int fir = 0;
int ans;
bool cmp(const pair<ipair,int> &a,const pair<ipair,int> &b)
{
    return a.second < b.second;
}

class Graph
{
public:
    int V,E;
    vector<pair<ipair,int> > Edge;//u,v,weight
    Graph(int m,int n)
    {
        V = m+1;
        E = n+m;
    }

    void add_edge(int u,int v,int cost)
    {
        Edge.push_back(make_pair(make_pair(u,v),cost));//directed u-->v
    }

    bool binary_search()
    {
        sort(Edge.begin(),Edge.end(),cmp);
        for(;fir < Edge.size();fir++)
        {
            if(Edge[fir].second >= 0)
            {
                fir--;//last negative index
                break;
            }
        }
        if(fir < 0 ) return false;//without nagative cycle

        int left = 0;
        int right = fir;
        while(left <= right)
        {
            int mid = (left+right)/2;
            if(BellmanFord(mid))//without negative cycle
            {
                right = mid-1;
            }
            else//with negative cycle
            {
                flag = true;
                left = mid+1;
            }
        }
        
        ans = Edge[right].second;
        //cout << "check: " << ans << endl;
        if(flag) return true;
        else return false;
    }

    bool BellmanFord(int start)
    {
        int len = V - start;//len = number of nodes
        vector<long long> dist(V,INF);
        dist[0] = 0;

        int u,v;
        long long weight;
        for (int i = 1;i <= V-1 ;i++)//run v-1 iteration
        {
            for (int j = start; j < Edge.size(); ++j)
            {
                u = Edge[j].first.first;
                v = Edge[j].first.second;
                weight = (long long)Edge[j].second;

                if (dist[v] > dist[u] + weight && dist[u] != INF)
                {
                    dist[v] = dist[u] + weight;
                }
            }
        }

        for (int idx = start;idx < Edge.size();idx++)
        {
            u = Edge[idx].first.first;
            v = Edge[idx].first.second;
            long long k = (long long)Edge[idx].second;
            if (dist[v] > dist[u] + k && dist[u] != INF)
            {
                return false;
            }
        }
        return true;
    }
};

int main() 
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int m,n;// m nodes n edges//
    int a,b,c;//set edge//
    cin >> m >> n;
    Graph graph(m,n);
    for(int i = 1;i <= m;i++)
    {
        graph.add_edge(0,i,0);//make all nodes connected
    }
    for (int i = 0; i < n;i++)
    {
        cin >> a >> b >> c;
        graph.add_edge(a+1,b+1,c);
    }

    if(!graph.binary_search()) cout << "GO AHEAD";
    else
    {
        if(ans == graph.Edge[fir].second) cout << "NO WAY BACK";
        else cout << ans;
    }

    return 0;
}