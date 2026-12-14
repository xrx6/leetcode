// 题号:0202
// 题名:快乐数
// 难度:简单
// 链接:https://leetcode.cn/problems/happy-number/
// 状态:AC
// 首次完成:2026-12-14
// 完成方式:看题解后理解
// 熟练程度:待确认
// 待闭卷复写:待确认
// 薄弱点:初次接触 unordered_set，拆位循环把 n > 0 写成了 n >= 0
// 算法标签:哈希表、数学、模拟
//
// 思路:
//   每个数的下一步由各位数字的平方和唯一确定。比如从 2 出发，
//   2 → 4 → 16 → 37 → 58 → 89 → 145 → 42 → 20 → 4，第二次到 4 以后只会重复。
//   用 seen 记录拆位前的数，先查再插。遇到重复返回 false，到达 1 返回 true。
// 复杂度:
//   时间 O(log n)，额外空间 O(1)（按题目给定的 32 位正整数范围）。
//   首次拆位扫描所有数位，之后的数都不超过 10 × 81 = 810，集合大小有固定上界。
// 坑:
//   n % 10 取个位，n /= 10 去掉个位。n 变成 0 时已拆完，0 / 10 仍是 0，
//   所以 while(n >= 0) 会死循环。每轮拆位前还要把 sum 重新置零。

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isHappy(int n) {
        unordered_set<int>seen;
        while(n!=1)
        {
            if(seen.count(n))
                return false;
            seen.insert(n);
            int sum=0;
            while(n>0)
            {
                int digit=n%10;
                sum+=digit*digit;
                n/=10;
            }
            n=sum;
        }
        return true;
    }
};
