// 题号:0228
// 题名:汇总区间
// 难度:简单
// 链接:https://leetcode.cn/problems/summary-ranges/
// 状态:AC
// 首次完成:2026-12-16
// 完成方式:看过提示
// 熟练程度:一般
// 待闭卷复写:是
// 薄弱点:区分下标和值、最后一段的输出时机与单元素判断、用 to_string 拼接区间
// 算法标签:区间、数组
//
// 思路:
//   数组严格递增，相邻数差 1 就能接在同一段。用 start 记起点下标，遇到断点就输出
//   [start, i-1]，再从 i 开始新段。遍历结束后单独输出最后一段。
// 复杂度:
//   时间 O(n)，额外空间 O(1)（不计返回结果，int 的十进制位数有上限）。
// 坑:
//   判断相等用 ==。start == n-1 只能识别末段为单个数，start < n-1 时也要输出。
//   非空时循环结束后 i == n。空数组时两个条件都不成立，不会访问 nums[i-1]。

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<string> summaryRanges(vector<int>& nums) {
        int start=0;
        int n=nums.size();
        vector<string>ans;
        int i;
        for(i=1;i<n;i++)
        {
            if(nums[i]!=nums[i-1]+1)
            {
                if(i-1>start)
                    ans.push_back(to_string(nums[start])+"->"+to_string(nums[i-1]));
                else
                    ans.push_back(to_string(nums[i-1]));
                start=i;
            }

        }
        if(start==n-1)
            ans.push_back(to_string(nums[i-1]));
        else if(start<n-1)
            ans.push_back(to_string(nums[start])+"->"+to_string(nums[i-1]));
        return ans;
    }
};
