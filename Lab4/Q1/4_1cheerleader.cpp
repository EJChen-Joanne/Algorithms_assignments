#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
vector<int> arr;

int binarySearch(int *A,int x,int len,bool type)
{
	int i = 0, j = len-1;
	if(type == 1)//both LIS
	{
		while(i<=j)
		{
			int mid = (i+j)/2;
			if(x > A[mid]) i = mid+1;
			else j = mid-1;
		}
	}
	else//both LDS
	{
		while(i<=j)
		{
			int mid = (i+j)/2;
			if(x < A[mid]) i = mid+1;
			else j = mid-1;
		}
	}

	return i;
}

int* LIS_count(int st,int en,int n,bool ty)
{
	int* dp = new int[n];
	int* in = new int[n];
	int size = 0, idx = st;
	if(st <= en)//increasing
	{
		for(int i = st;i <= en;i++)
		{
			int temp = binarySearch(dp,arr[i],size,ty);
			dp[temp] = arr[i];
			if(temp == size) size++;
			in[idx++] = size;
		}
	}
	else
	{
		for(int i = st;i >= en;i--)
		{
			int temp = binarySearch(dp,arr[i],size,ty);
			dp[temp] = arr[i];
			if(temp == size) size++;
			in[idx--] = size;
		}
	}

	return in;
}

void wrapper(int n)
{
	int *inc1;
	int *dec1;
	int *inc2;
	int *dec2;

	inc1 = LIS_count(0,n-1,n,1);
	dec1 = LIS_count(n-1,0,n,1);
	inc2 = LIS_count(0,n-1,n,0);
	dec2 = LIS_count(n-1,0,n,0);

	int max1 = 0,max2 = 0;
	for(int i = 0;i < n;i++)
	{
		if(inc1[i]!=1 && dec1[i] != 1)
		{
			max1 = max(max1, inc1[i] + dec1[i] -1);
		}

		if(inc2[i]!=1 && dec2[i] != 1)
		{
			max2 = max(max2, inc2[i] + dec2[i] - 1);
		}
	}

	cout << max(max1,max2);
}


int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(0);
    int n,input;
    cin >> n;
    for(int i = 0;i < n;i++)
    {
        cin >> input;
		arr.push_back(input);
    }

	wrapper(n);

	return 0;
}