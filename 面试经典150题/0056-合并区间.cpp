// 题号:0056
// 题名:合并区间
// 难度:中等
// 链接:https://leetcode.cn/problems/merge-intervals/
// 状态:AC
// 首次完成:2026-12-19
// 完成方式:看过提示
// 熟练程度:一般
// 待闭卷复写:是
// 薄弱点:用 push_back({start,end}) 添加一行、理解为什么循环后还要保存末段
// 算法标签:区间、排序、数组
//
// 思路:
//   按左端点升序排列后，若 left > end，后面的区间也都接不上当前段，可以保存它并另起一段。
//   否则两段重叠，用 max(end,right) 保留最远的右端点。
// 复杂度:
//   时间 O(n log n)，额外空间 O(log n)（排序调用栈，不计返回结果）。
// 坑:
//   端点相等也算重叠。循环内只在新段开始时保存上一段，循环后还要保存 [start,end]。
//   题目保证输入非空。只有一个区间时循环不执行，靠最后一次 push_back 保存它。

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        int n = intervals.size();
        sort(intervals.begin(),intervals.end());
        vector<vector<int>>ans;
        int start,end,right,left;
        start=intervals[0][0];
        end=intervals[0][1];
        for(int i=1;i<n;i++)
        {
            left=intervals[i][0];
            right=intervals[i][1];
            if(end>=left)
            {
                end=max(end,right);
            }
            else
            {
                ans.push_back({start,end});
                start=left;
                end=right;
            }
        }
        ans.push_back({start,end});
        return ans;
    }
};
