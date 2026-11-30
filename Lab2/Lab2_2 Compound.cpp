#include<iostream>
#include<stack>
#include<string>
#include<cctype>
#include<utility>
#include<map>
using namespace std;
using std::string;

stack<string> sym;
stack<string> value;
string input;
bool flag = 0;//check a pair is done or not

void Solve_alpha(int idx)
{
    string a = input.substr(idx,1);
    if (isupper(input[idx]))
    {
        if (flag == 1)
        {
            value.push("1");
            flag = 0;
        }
        sym.push(a);
        flag = 1;
    }
    else if (islower(input[idx]))
    {
        string temp = sym.top();
        sym.pop();
        temp += a;
        sym.push(temp);
    }
}

int Solve_digit(int idx)
{
    int digitnum = 0;//calculate how many digits

    for (;idx+digitnum < input.length();digitnum++)
    {
        if (!isdigit(input[idx+digitnum]))
        {
            digitnum--;
            break;
        }
    }

    //cout << idx+digitnum<<endl;
    string d = input.substr(idx,digitnum+1);
    //cout << d <<endl;
    //int v = stoi(d);
    value.push(d);
    flag = 0;
    return idx+digitnum;
}

void Solve_bracket(int idx)//meet right bracket
{
    int mul = input[idx+1] - '0';
    stack<string> Q;
    while (value.top() != "(")
    {
        int temp = stoi(value.top());
        value.pop();
        temp *= mul;
        Q.push(to_string(temp));
    }
    value.pop();//pop left bracket

    while(!Q.empty())
    {
        string str_temp = Q.top();
        //cout << str_temp<<endl;
        Q.pop();
        value.push(str_temp);
    }
}

void print_pair()
{
    map<string,string> single_com;
    map<string,string> double_com;
    string key,number;
    while (!sym.empty() && !value.empty())
    {
        key = sym.top();
        sym.pop();
        number = value.top();
        value.pop();
        if (key.length() == 1)
        {
            single_com.insert(make_pair(key,number));
        }
        else
        {
            double_com.insert(make_pair(key,number));
        }
    }

    cout << single_com.size()<<'\n';
    for (auto it = single_com.begin();it != single_com.end();++it)
    {
        cout << it->first << ":"<<it->second<<'\n';
    }
    cout << double_com.size()<<'\n';
    for (auto it = double_com.begin();it != double_com.end();++it)
    {
        cout << it->first << ":"<<it->second<<'\n';
    }
}

int main()
{
    cin >> input;
    for (unsigned int i = 0;i < input.length();i++)
    {
        if (isalpha(input[i]))
        {
            Solve_alpha(i);
        }
        else if (isdigit(input[i]))
        {
            i = Solve_digit(i);
        }
        else
        {
            string bracket = input.substr(i,1);
            if (bracket == "(")
            {
                if (flag == 1)
                {
                    value.push("1");
                    flag = 0;
                }
                value.push(bracket);
            }
            else if (bracket == ")")
            {
                if (flag == 1)
                {
                    value.push("1");
                    flag = 0;
                }
                Solve_bracket(i);
                i++;//the position of mul
            }
        }
    }

    if (sym.size() != value.size())//check if the last one is symbol
    {
        value.push("1");
    }

    print_pair();
    return 0;
}
