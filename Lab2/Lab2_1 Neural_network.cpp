#include<iostream>
#include<vector>
using namespace std;

const long long mod = 1000000007;

class Node
{
public:
    Node(long long c):value(c),child1(NULL),child2(NULL){}
    long long value;
    Node* child1;
    Node* child2;
};

void Connection(vector<Node*> &A,int index,int p)
{
    if (A[p-1]->child1 == NULL)
    {
        A[p-1]->child1 = A[index];
    }
    else
    {
        A[p-1]->child2 = A[index];
    }
}

long long find_sumofchildren(Node* n)
{
    long long left,right;
    if (n->child1 != NULL && n->child2 != NULL)
    {
        left = n->child1->value;
        right = n->child2->value;
        return (long long) ((left+right)%mod);
    }
    else
        return (long long)(1);
}

void convertTree(Node *root)
{
    if (root->child1 == NULL && root->child2==NULL)
    {
        return;
    }
    else
    {
        convertTree(root->child1);
        convertTree(root->child2);
        root->value = (long long)((root->value * find_sumofchildren(root)) % mod);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    vector<Node*> tree;
    int N,o;
    long long c;
    cin >> N;

    for (int i = 0;i < N;i++)
    {
        cin >> c;
        Node* newnode = new Node(c);
        tree.push_back(newnode);
    }

    for (int i = 1;i < N;i++)
    {
        cin >> o;
        Connection(tree,i,o);
    }

    convertTree(tree[0]);

    cout << tree[0]->value;

    tree.clear();
    return 0;
}
