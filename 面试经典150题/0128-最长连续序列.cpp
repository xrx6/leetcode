// 题号:0128
// 题名:最长连续序列
// 难度:中等
// 链接:https://leetcode.cn/problems/longest-consecutive-sequence/
// 状态:AC
// 首次完成:2026-12-15
// 完成方式:看过提示
// 熟练程度:待确认
// 待闭卷复写:待确认
// 薄弱点:用前一个数是否存在判断起点，分析所有起点的 while 累计执行次数
// 算法标签:哈希表、数组
//
// 思路:
//   只关心数值是否出现，用集合去重。只有 c-1 不在集合里时，才从 c 开始往后找。
//   长度为 L 的一段会查到 L-1 个后继，再查空一次。各段互不重叠，取最长的一段。
// 复杂度:
//   n 为数组长度，m 为不同数字的个数。所有 while 共判断 m 次。
//   平均时间 O(n)，哈希冲突严重时最坏 O(n²)，额外空间 O(m)。
// 坑:
//   遍历集合可避免重复的起点触发多次扫描。空数组不进入循环，返回 0。
//   原写法中 len++ 先提供旧值，最后一次查找失败时也会自增，所以取 len-1。

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int>s;
        int ans=0;
        for(int num:nums)
        {
            s.insert(num);
        }
        for(int c:s)
        {
            if(!s.count(c-1))
            {
                int len=1;
                while(s.count(c+(len++)))
                {
                    continue;
                }
                ans=max(ans,len-1);
            }
        }
        return ans;
    }
};
