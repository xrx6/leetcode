// 题号:0242
// 题名:有效的字母异位词
// 难度:简单
// 链接:https://leetcode.cn/problems/valid-anagram/
// 状态:AC
// 首次完成:2026-12-12
// 完成方式:独立完成
// 熟练程度:熟练
// 待闭卷复写:待确认
// 薄弱点:
// 算法标签:哈希表、字符串
//
// 思路:
//   与 0383 赎金信同属“供给账本 + 需求扣减”模型，区别在于本题要求频次严格相等而非仅仅够用：
//     1. 先判长度：s.size() != t.size() 直接返回 false。
//     2. 遍历 s 给每个字符入账（quota[x]++），再遍历 t 逐字扣减；若扣之前余量已为 0，
//        说明 t 中该字符比 s 多（或 s 里根本没有），直接返回 false。
//     3. 等长守恒：总入账 n 次、总扣减 n 次，只要中途从未透支（各项余额 >= 0）且总余额为 0，
//        就必然每一项都恰好扣到 0，无需第三趟再扫账本。
//   优化与进阶对比：
//     - 小字符集优化：仅含 26 个小写字母，可用 int cnt[26]{} 配合 x - 'a' 代替 unordered_map，常数更小。
//     - 进阶（含 Unicode 字符）：需先按 UTF-8 解码成 Unicode 码点（char32_t / int），再用哈希表计数。
//     - 排序法：s 和 t 各自排序后判 s == t，时间 O(n log n)。
// 复杂度:
//   时间 O(n)，额外空间 O(|Σ|)（26 个小写字母即 O(1)，Unicode 场景为 O(min(n, |Σ|))）。
// 坑:
//   1. 这里敢直接写 quota[x] == 0 而不先 count(x)，是因为键不存在时 operator[] 插入默认值 0，
//      下一句立刻 return false 结束函数，插入副作用无影响；改为 if (--quota[x] < 0) return false; 可少查一次表。
//   2. 漏判 s.size() != t.size() 会让 t 是 s 真子多重集时（如 s = "ab", t = "a"）误判为 true。

#include <string>
#include <unordered_map>
using namespace std;

class Solution {
public:
    bool isAnagram(string s, string t) {
        if (s.size() != t.size()) {
            return false;
        }
        unordered_map<char, int> quota;
        for (char x : s) {
            quota[x]++;
        }
        for (char x : t) {
            if (quota[x] == 0) {
                return false;
            }
            quota[x]--;
        }
        return true;
    }
};
