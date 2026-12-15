// 题号:0219
// 题名:存在重复元素II
// 难度:简单
// 链接:https://leetcode.cn/problems/contains-duplicate-ii/
// 状态:AC
// 首次完成:2026-12-14
// 完成方式:看过提示
// 熟练程度:一般
// 待闭卷复写:是
// 薄弱点:abs 的含义及如何用它计算下标距离
// 算法标签:哈希表、数组
//
// 思路:
//   从左往右扫描，mp 记录每个数上一次出现的下标。若与上次的距离超过 k，
//   更早的下标只会更远。每轮先检查距离，若没有找到符合条件的一对，就更新下标。
// 复杂度:
//   平均时间 O(n)，最坏时间 O(n²)，额外空间 O(n)。
// 坑:
//   abs 求绝对值。检查时旧下标一定小于 i，所以 abs(mp[nums[i]]-i) 等于 i-mp[nums[i]]。
//   若先更新再查，就会把当前元素和自己配对，连 k = 0 时也会误判。

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_map<int,int>mp;
        for(int i=0;i<nums.size();i++)
        {
            if(mp.count(nums[i])&&abs(mp[nums[i]]-i)<=k)
            {
                return true;
            }
            mp[nums[i]]=i;
        }
        return false;
    }
};
