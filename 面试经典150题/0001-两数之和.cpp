// 题号:0001
// 题名:两数之和
// 难度:简单
// 链接:https://leetcode.cn/problems/two-sum/
// 状态:AC
// 首次完成:2026-12-13
// 完成方式:看过提示
// 熟练程度:一般
// 待闭卷复写:是
// 薄弱点:从枚举转为按值查下标，查到补数 x 后曾误用当前值取下标
// 算法标签:哈希表、数组、枚举
//
// 思路:
//   解一（首次 AC）：固定 i，让 j 从 i + 1 开始，保证两个下标不同且每对只检查一次。
//   题目保证恰有一组解，和等于 target 时将两个下标加入答案。
//   解二（提示后 AC）：已知当前值，另一个数只能是 x = target - nums[i]。
//   mp 记录之前出现的值及其最近下标。先查 x 再存当前值，保证 mp[x] < i，允许值相同。
// 复杂度:
//   解一时间 O(n²)，额外空间 O(1)。原码中的 cnt 没有存入数据，ans 只存两个下标。
//   解二平均时间 O(n)，最坏时间 O(n²)，额外空间 O(n)。
// 坑:
//   初稿直接排序打乱了原下标。保留原顺序后，即使当前和过大，后面也可能遇到更小的数。
//   if 少了大括号，导致第二个 push_back 无条件执行。
//   mp.count(x) 命中后应取 mp[x]。误读 mp[nums[i]] 时，若当前值还不在表里，会插入默认值 0。

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int,vector<int>>cnt;
        vector<int>ans;
        int n=nums.size();
        for(int i=0;i<n;i++)
        {
            for(int j=i+1;j<n;j++)
            {
                if((nums[i]+nums[j])==target)
                {
                    ans.push_back(i);
                    ans.push_back(j);
                }
            }
        }
        return ans;
    }
};

// 解二：哈希表。为与解一共存，仅改类名。
class Solution2 {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int,int>mp;
        vector<int>ans;
        int n=nums.size();
        for(int i=0;i<n;i++)
        {
            int x=target-nums[i];
            if(mp.count(x))
            {
                ans.push_back(i);
                ans.push_back(mp[x]);
            }
            mp[nums[i]]=i;
        }
        return ans;
    }
};
