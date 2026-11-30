#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int threeSum(vector<int> &nums, int target)
    {
        int ans = 0;
        sort(nums.begin(), nums.end());
        int threeSum = 0;
        for (int i=0; i<nums.size(); i++)
        {
            if (i > 0 && nums[i] == nums[i-1])
                continue;

            int l = i + 1;
            int r = nums.size() - 1;

            while(l < r){
                threeSum = nums[i] + nums[l] + nums[r];

                if (threeSum > target){
                    r -= 1;
                }
                else if (threeSum < target){
                    l += 1;
                }
                else{
                    ans += 1;
                    l += 1;
                    while (nums[l-1] == nums[l] && l < r){
                        l += 1;
                    }
                }
            }
        }

        return ans;
    }
};

int main() {
    int N, T, w;
    vector<int> stone;
    cin >> N >> T;
    for (int i = 0; i < N; i++)
    {
        cin >> w;
        stone.push_back(w);
    }

    Solution S;
    int ans = S.threeSum(stone, T);
    if (ans == 0)
    {
        cout << "FeiDooDoo_Zuo_Wei_Men";
    }
    else
    {
        cout<<ans<<endl;
    }

    return 0;
}
