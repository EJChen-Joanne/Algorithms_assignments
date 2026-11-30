#include<iostream>
#include<iomanip>
#include<vector>
#include<utility>
#include<string>
#include<map>
#include<sstream>
#include<queue>
#include<cmath>
using namespace std;
int N;
map<string,int> M;

class HuffmanTree
{
public:
    string data;
    int F;
    HuffmanTree* right;
    HuffmanTree* left;
    HuffmanTree(string d,int f):data(d),F(f),right(nullptr),left(nullptr){}
};

class Compare
{
public:
    bool operator()(HuffmanTree* a, HuffmanTree* b)
    {
        if(a->F == b->F)
        {
            return (a->data > b->data);
        }
        return (a->F > b->F);
    }
};

HuffmanTree* generateTree(priority_queue<HuffmanTree*,vector<HuffmanTree*>,Compare> &pq)
{
    while(pq.size() != 1)
    {
        HuffmanTree* A = pq.top();
        pq.pop();
        HuffmanTree* B = pq.top();
        pq.pop();
        string temp = A->data <= B->data ? A->data+B->data : B->data+A->data;
        HuffmanTree* newNode = new HuffmanTree(temp,(A->F+B->F));
        newNode->left = A;
        newNode->right = B;
        pq.push(newNode);
    }

    return pq.top();
}

void TraverseTree(HuffmanTree* root,int num)
{
    if(root->left != nullptr)
    {
        TraverseTree(root->left,num+1);
    }
    if(root->right != nullptr)
    {
        TraverseTree(root->right,num+1);
    }
    if (root->left == nullptr && root->right == nullptr)//it's leaf
    {
        M[root->data] = num;
        return;
    }
}

int main()
{
    cin >> N;
    cin.ignore();
    string line;
    vector< vector<string> > input;
    for(int i = 0;i < N;i++)
    {
        vector<string> Temp;
        getline(cin,line);
        stringstream S(line);
        string temp;
        while(S >> temp)
        {
            Temp.push_back(temp);
            ++M[temp];//calculate word frequencies
        }
        input.push_back(Temp);
        Temp.clear();
    }
    int ori_Bit = (int)ceil((double)log2(M.size()));
    priority_queue<HuffmanTree*,vector<HuffmanTree*>,Compare> pq;
    
    for(auto it = M.begin();it != M.end();++it)
    {
        HuffmanTree* node = new HuffmanTree(it->first,it->second);
        pq.push(node);
    }
    
    HuffmanTree* root = generateTree(pq);
    TraverseTree(root,0);

    for(int i = 0;i < N;i++)
    {
        int sum = 0;
        for(int j = 0;j < input[i].size();j++)
        {
            string s = input[i][j];
            sum += M[s];
        }
        cout << fixed << setprecision(10) << (double)(sum/(double)(input[i].size()*ori_Bit)) << '\n';
    }

    return 0;
}