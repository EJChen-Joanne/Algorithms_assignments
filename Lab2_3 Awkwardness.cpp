#include<iostream>
#include<vector>
#include<stack>
#include<set>
#include<queue>
using namespace std;

vector<int> value;

struct Node
{
    int val;
    Node *left;
    Node *right;
    Node(int i)
    {
        val = i;
        left = right = NULL;
    }
};

Node* buildTree(vector<int> &in, vector<int> &post, int n)
{
    stack<Node*> st;
    set<Node*> s;
    int postIndex = n - 1;

    Node* root = NULL;
    for (int p = n-1,i = n-1; p >= 0;)
    {
        Node* node = NULL;
        do
        {
            node = new Node(post[p]);

            if (root == NULL)
            {
                root = node;
            }

            if (st.size() > 0)
            {
                if (s.find(st.top()) != s.end())
                {
                    s.erase(st.top());
                    st.top()->left = node;
                    st.pop();
                }
                else
                {
                    st.top()->right = node;
                }
            }

            st.push(node);

        } while (post[p--] != in[i] && p >=0);

        node = NULL;

        while (st.size() > 0 && i>=0 && st.top()->val == in[i])
        {
            node = st.top();
            st.pop();
            i--;
        }
        if (node != NULL)
        {
            s.insert(node);
            st.push(node);
        }
      }

      return root;
}

void print_awk(Node* head)
{
    int awk_num = 0;
    queue<Node*> Q;

    Q.push(head);
    while (!Q.empty())
    {
        Node *current = Q.front();
        Q.pop();
        if (current->left != NULL)
        {
            if (value[current->left->val] > value[current->val])
            {
                awk_num++;
            }
            Q.push(current->left);
        }

        if (current->right != NULL)
        {
            if (value[current->right->val] > value[current->val])
            {
                awk_num++;
            }
            Q.push(current->right);
        }
    }

    cout << awk_num;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    vector<int> inorder;
    vector<int> postorder;
    int input;
    for (int i = 0;i < N;i++)
    {
        cin >> input;
        value.push_back(input);
    }
    for (int i = 0;i < N;i++)
    {
        cin >> input;
        inorder.push_back(input-1);//index-1
    }
    for (int i = 0;i < N;i++)
    {
        cin >> input;
        postorder.push_back(input-1);
    }

    Node *root = buildTree(inorder,postorder,N);
    print_awk(root);

    return 0;
}
