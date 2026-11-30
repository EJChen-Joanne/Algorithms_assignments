#include<iostream>
#include<vector>
#include<algorithm>
#include<cmath>

using namespace std;

int BinarySearch_asc(int *Arr,int l, int u, int k)
{
    if (l<=u)
    {
        int mid = (l+u)/2;
        if (k == Arr[mid])
        {
            return mid;
        }
        else if (k > Arr[mid])
        {
            return BinarySearch_asc(Arr,mid+1,u,k);
        }
        else
        {
            return BinarySearch_asc(Arr,l,mid-1,k);
        }
    }
    else
    {
        return -1;
    }
}

int BinarySearch_des(int *Arr,int l,int u,int k)
{
    if (l<=u)
    {
        int mid = (l+u)/2;
        if (k == Arr[mid])
        {
            return mid;
        }
        else if (k > Arr[mid])
        {
            return BinarySearch_des(Arr,l,mid-1,k);
        }
        else
        {
            return BinarySearch_des(Arr,mid+1,u,k);
        }
    }
    else
    {
        return -1;
    }

}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int N,M,num,instr;
    int* A;
    cin >> N >> M;

    A = new int[N];

    int before,mid;
    cin >> num;
    A[0] = num;
    before = num;

    for (int i = 1;i < N;i++)
    {
        cin >> num;
        A[i] = num;
        if (num > before)
        {
            before = num;
        }
        else
        {
            mid = i;
            break;
        }
    }

    for (int i = mid+1;i < N;i++)
    {
        cin >> num;
        A[i] = num;
    }

    for (int i = 0;i<M;i++)
    {
        int idx;
        cin >> instr;

        if (instr >= A[0])//in pile1
        {
            idx = BinarySearch_asc(A,0,mid-1,instr);
        }
        else // in pile2
        {
            idx = BinarySearch_des(A,mid,N-1,instr);
        }

        cout << idx << '\n';
    }

    delete [] A;

    return 0;
}
