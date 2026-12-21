// 题号:0057
// 题名:插入区间
// 难度:中等
// 链接:https://leetcode.cn/problems/insert-interval/
// 状态:AC
// 首次完成:2026-12-21
// 完成方式:看过提示
// 熟练程度:待确认
// 待闭卷复写:待确认
// 薄弱点:从左右两种不相交的情况取反，写出闭区间重叠条件
// 算法标签:区间、数组、排序
//
// 思路:
//   当前区间完全在新段左边或右边时才不相交。对这两种情况整体取反，重叠时扩展新段的两端。
//   原区间互不重叠，未合并的区间直接保存。最后追加合并后的新段，再排序恢复顺序。
// 复杂度:
//   最坏时间 O(n log n)，额外空间 O(log n)（排序调用栈，不计返回结果）。
// 坑:
//   只看左端点是否小于等于 end 会误合并完全在左边的区间。端点相等也算重叠。
//   新段可能位于答案中间，追加到末尾后不能直接返回。

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        int n=intervals.size();
        int start=newInterval[0],end=newInterval[1];
        vector<vector<int>>ans;
        for(int i=0;i<n;i++)
        {
            if(!(intervals[i][1] < start || intervals[i][0] > end))
            {
                start=min(intervals[i][0],start);
                end=max(intervals[i][1],end);
            }
            else
                ans.push_back({intervals[i][0],intervals[i][1]});
        }
        ans.push_back({start,end});
        sort(ans.begin(),ans.end());
        return ans;
    }
};
