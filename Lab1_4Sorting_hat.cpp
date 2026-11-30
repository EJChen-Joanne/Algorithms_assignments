#include<iostream>
#include<string>
#include<vector>
#include<algorithm>

using namespace std;

class student
{
public:
    student():name(NULL),Arr(NULL){}
    student(string n,int *A):name(n),Arr(A){}
    string name;
    int *Arr;
    ~student()
    {
        delete [] Arr;
    }
};

bool cmp(student* A,student* B)
{
    for (int i = 0;i < 4;i++)
    {
        if (A->Arr[i] == B->Arr[i]) continue;
        else
        {
            return A->Arr[i] > B->Arr[i];
        }
    }

    return (A->name < B->name);
}

int* rearrange(int *A,string target)
{
    int *new_arr = new int [4];
    int idx;
    for (int i = 0;i < 4;i++)
    {
        switch (target[i])
        {
        case 'G':
            new_arr[i] = A[0];
            break;
        case 'H':
            new_arr[i] = A[1];
            break;
        case 'R':
            new_arr[i] = A[2];
            break;
        case 'S':
            new_arr[i] = A[3];
        }
    }

    return new_arr;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;

    string OG,OH,OR,OS;
    cin >> OG >> OH >> OR >> OS;

    vector<student*> Gry;
    vector<student*> Huf;
    vector<student*> Rav;
    vector<student*> Sly;
    string name;
    int* score = new int[4];
    int * new_score = new int [4];

    for (int i = 0;i < N;i++)
    {
        cin >> name >> score[0] >> score[1] >> score[2] >> score[3];
        student *s;
        //student* s = new student(name,score[0],score[1],score[2],score[3]);
        int idx = distance(score,max_element(score,score+4));
        //cout << idx << endl;

        switch (idx)
        {
        case 0://OG
            new_score = rearrange(score,OG);
            s = new student(name,new_score);
            Gry.push_back(s);
            break;
        case 1://OH
            new_score = rearrange(score,OH);
            s = new student(name,new_score);
            Huf.push_back(s);
            break;
        case 2://OR
            new_score = rearrange(score,OR);
            s = new student(name,new_score);
            Rav.push_back(s);
            break;
        case 3://OS
            new_score = rearrange(score,OS);
            s = new student(name,new_score);
            Sly.push_back(s);
            break;
        }
    }

    cout << "GRYFFINDOR:";
    if (Gry.size() == 0)
    {
        cout << " NO NEW STUDENTS"<<'\n';
    }
    else
    {
        cout << '\n';
        std::sort(Gry.begin(),Gry.end(),cmp);
        for (auto result : Gry)
        {
            cout << result->name << '\n';
        }
    }

    cout << "HUFFLEPUFF:";
    if (Huf.size() == 0)
    {
        cout << " NO NEW STUDENTS"<<'\n';
    }
    else
    {
        cout << '\n';
        std::sort(Huf.begin(),Huf.end(),cmp);
        for (auto result : Huf)
        {
            cout << result->name << '\n';
        }
    }

    cout << "RAVENCLAW:";
    if (Rav.size() == 0)
    {
        cout << " NO NEW STUDENTS"<<'\n';
    }
    else
    {
        cout << '\n';
        std::sort(Rav.begin(),Rav.end(),cmp);
        for (auto result : Rav)
        {
            cout << result->name << '\n';
        }
    }

    cout << "SLYTHERIN:";
    if (Sly.size() == 0)
    {
        cout << " NO NEW STUDENTS"<<'\n';
    }
    else
    {
        cout << '\n';
        std::sort(Sly.begin(),Sly.end(),cmp);
        for (auto result : Sly)
        {
            cout << result->name << '\n';
        }
    }

    delete [] new_score;
    delete [] score;
    Gry.clear();
    Huf.clear();
    Rav.clear();
    Sly.clear();

    return 0;
}
