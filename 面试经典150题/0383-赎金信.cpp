// 题号:0383  题名:赎金信  难度:简单
// 链接:https://leetcode.cn/problems/ransom-note/
// 状态:独立完成，一遍过 AC（2026-12-08，用户确认）
//
// 思路
//   1. 长度剪枝：若 magazine.size() < ransomNote.size()，字符总数就不够，直接返回 false。
//   2. 供给账本 + 需求扣减：遍历 magazine 统计每个字符的可用次数（quota），
//      再遍历 ransomNote 逐字扣减；一旦某个字符余量 < 0，立即返回 false。
//      unordered_map 的 operator[] 对未出现过的键会自动插 0，再 -- 变成 -1，
//      天然覆盖“杂志里根本没有该字符”的情况。
//
// 优化与对比
//   - 小字符集优化：题目限定只有 26 个小写英文字母，可用定长数组 int cnt[26]{}
//     配合下标 c - 'a' 代替 unordered_map，省去哈希计算与堆节点分配，常数小很多。
//     （若字符集扩大到任意 Unicode，则回到 unordered_map。）
//   - 减少重复查表：扣减与判负可合并为 if (--quota[ransomNote[i]] < 0) return false;，
//     同一字符只查一次哈希表。
//
// 复杂度
//   时间 O(m + n)，m、n 分别为 magazine 与 ransomNote 的长度；
//   额外空间 O(|Σ|)，字符集大小 |Σ| = 26，即 O(1)。

#include <string>
#include <unordered_map>
using namespace std;

class Solution {
public:
    bool canConstruct(string ransomNote, string magazine) {
        int m = magazine.size();
        int n = ransomNote.size();
        if (m < n) {
            return false;
        }

        unordered_map<char, int> quota;
        for (int i = 0; i < m; ++i) {
            ++quota[magazine[i]];
        }
        for (int i = 0; i < n; ++i) {
            if (--quota[ransomNote[i]] < 0) {
                return false;
            }
        }
        return true;
    }
};
