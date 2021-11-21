#include<iostream>
#include<iomanip>
#include<queue>
#include<vector>
using namespace std;
priority_queue<int,vector<int>,greater<int> > min_heap1;
priority_queue<int,vector<int>,greater<int> > min_heap2;
priority_queue<int> max_heap1;
priority_queue<int> max_heap2;

void add_num(priority_queue<int> &A,priority_queue<int,vector<int>,greater<int> > &B,int NA,int NB,int num)
{
    if(A.size() == 0 || num <= A.top())
    {
        A.push(num);
    }
    else { B.push(num);}

    while(A.size() > NA)
    {
        B.push(A.top());
        A.pop();
    }

    while(B.size() > NB)
    {
        A.push(B.top());
        B.pop();
    }
}

double find_med(priority_queue<int> &A,priority_queue<int,vector<int>,greater<int> > &B,bool flag,bool flag2)
{
    if(flag)//even
    {
        return ((long long)A.top()+B.top()) / 2.0;
    }
    else//odd
    {
        if(!flag2) return (double)A.top();
        else return (double)B.top();
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int input,Na,Nb,len = 0;
    double q1,q3,output;
    bool is_odd = false;
    bool is_even = true;
    bool total_is_odd = false;
    cin >> input;
    len++;
    add_num(max_heap1,min_heap1,1,0,input);
    add_num(max_heap2,min_heap2,1,0,input);
    cout << 0 << '\n';
    cin >> input;
    while (input != 0)
    {
        len++;
        int temp_len = len;
        if(len % 2 != 0)
        {
            temp_len --;
        }
        Na = (int)((int)len/2+1)/2;
        Nb = len - Na;
        add_num(max_heap1,min_heap1,Na,Nb,input);
        if(temp_len % 4 == 0)//half is even
        {
            q1 = find_med(max_heap1,min_heap1,is_even,false);
        }
        else
        {
            q1 = find_med(max_heap1,min_heap1,is_odd,false);
        }

        Na = (int)(len-1)*3/4+1;
        Nb = len - Na;
        add_num(max_heap2,min_heap2,Na,Nb,input);
        if(temp_len % 4 == 0)
        {
            q3 = find_med(max_heap2,min_heap2,is_even,false);
        }
        else { q3 = find_med(max_heap2,min_heap2,is_odd,true);}

        output = (double)(q3-q1);
        if(output == (int)output)
        {
            cout << (int)output << '\n';
        }
        else
        {
            cout << fixed << setprecision(1) << output << '\n';
            cout.unsetf(ios::fixed);
        }

        cin >> input;
    }
    return 0;
}