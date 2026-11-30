#include<iostream>
#include<vector>
#include<cmath>
#include<algorithm>
#include<climits>
using namespace std;
vector<long long> Arr;
int N;
long long ans = LLONG_MAX;

class Node
{
public:
    Node(long long v):val(v){}
    long long val;
    Node *left = nullptr;
    Node *right = nullptr;
};

Node* operation(int start,int last)
{
    long long op = 0;
    vector<long long> part = {Arr.begin()+start,Arr.begin()+last+1};
    auto m = part.begin()+part.size()/2;
    nth_element(part.begin(),m,part.end());

    /*
    for (int t = start;t <= last;t++)
    {
        part.push_back(Arr[t]);
    }
    sort(part.begin(),part.end());
    */

    int median = part[part.size()/2];

    for (int i = start;i <= last;i++)
    {
        op += abs(Arr[i] - median);
    }

    Node *n = new Node(op);
    return n;
}

void Solution(int s,int e,Node *root)
{
    int len = abs(e-s)+1;
    if (len <= 2)
    {
        return;
    }
    else
    {
        int mid_idx = floor((len-1)/2);//first part = s~mid ; last part = mid+1~e
        mid_idx+=s;
        root->left = operation(s,mid_idx);
        root->right = operation(mid_idx+1,e);
        Solution(mid_idx+1,e,root->left);
        Solution(s,mid_idx,root->right);
    }
}

void dfs(Node *root,long long sum)
{
    sum += root->val;
    if (root->left == nullptr && root->right == nullptr)
    {
        if (sum < ans)
        {
            ans = sum;
        }
        return;
    }
    dfs(root->left,sum);
    dfs(root->right,sum);
}


int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    cin >> N;
    long long input;
    for (int i = 0;i < N;i++)
    {
        cin >> input;
        Arr.push_back(input);
    }

    Node *root;
    root = new Node(0);
    Node *cur = root;
    Solution(0,N-1,root);
    dfs(cur,0);

    cout << ans;
    return 0;
}
