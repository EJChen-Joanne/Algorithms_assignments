#include<iostream>
#include<vector>
#include<list>
#include<queue>
#include<unordered_set>
using namespace std;
int S;

bool BFS(int n,int* cops,vector<vector<int> > &G,int x,unordered_set<int> &hide)
{
    queue<int> Q1;//person
    queue<int> Q2;//cops
    //vector<bool> visited(n,false);
    //vector<bool> visited_c(n,false);
    bool* visited = new bool[n];
    bool* visited_c = new bool[n];
    for(int i = 0;i < n;i++)
    {
        visited[i] = false;
        visited_c[i] = false;
    }
    int len1 = 1, len2 = 0;
    for(int i = 0;i < x;i++)//push all original place where police stands
    {
        visited_c[cops[i]] = true;
        len2++;
        Q2.push(cops[i]);
    }
    visited[S-1] = true;
    Q1.push(S-1);
    while(!Q1.empty())
    {
        int temp = 0;
        for(int i = 0;i < len2;i++)
        {
            int c = Q2.front();
            Q2.pop();
            for(auto &a : G[c])
            {
                if(!visited_c[a] && !visited[a])
                {
                    visited_c[a] = true;
                    Q2.push(a);
                    temp++;
                }
            }
        }
        len2 = temp;
        temp = 0;

        bool check = false;
        for(int i = 0;i < len1;i++)
        {
            int s = Q1.front();
            Q1.pop();
            for(auto &a : G[s])
            {
                if(!visited_c[a] && !visited[a])//cops haven't been here
                {
                    if(hide.count(a)) return true;//arrived safe
                    Q1.push(a);
                    check = true;//still have path to go
                    temp++;
                }
            }
        }
        len1 = temp;
        if(!check) return false;//there is no path to go
    }

    return false;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int T,N,M,u,v,X,Y,pos;
    cin >> T;
    while(T > 0)
    {
        cin >> N >> M >> S;
        vector<vector<int> > G(N);
        unordered_set<int> hide;
        //int* G = new int[N][N];
        //vector<int> cops;
        //vector<bool> hide(N,false);
        for(int i = 0;i < M;i++)
        {
            cin >> u >> v;
            if(u!=v)
            {
                G[u-1].push_back(v-1);
                G[v-1].push_back(u-1);
            }
        }

        cin >> X;
        int* cops = new int[X];
        for(int i = 0;i < X;i++)
        {
            cin >> pos;
            cops[i] = pos-1;//cops' first place
        }

        cin >> Y;
        //bool* hide = new bool[N];
        //for(int i = 0;i < N;i++) hide[i] = false;
        for(int i = 0;i < Y;i++)
        {
            cin >> pos;
            hide.insert(pos-1);
        }

        if(BFS(N,cops,G,X,hide)) cout << "Yes" <<'\n';
        else cout << "No" << '\n';
        T--;
    }
    return 0;
}