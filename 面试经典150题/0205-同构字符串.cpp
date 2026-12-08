// 题号:0205  题名:同构字符串  难度:简单
// 链接:https://leetcode.cn/problems/isomorphic-strings/
// 状态:看题解后理解，手写 AC（2026-12-08，用户确认）
//
// 思路
//   把“同构”看成一套固定的密码本替换规则（一一对应 / 双射），满足两条铁律：
//     1. 同一个字符不能变卦（正向唯一）：s[i] 若已映射过，目标必须是 t[i]。
//     2. 不同字符不能撞车（反向唯一）：t[i] 若已被占用，来源必须是 s[i]。
//   维护 s2t、t2s 两张映射表，同步遍历 i = 0..n-1，任一方向冲突即返回 false，否则双边登记。
//
// 坑
//   1. 只建单向表 s2t 会漏掉“撞车”反例：s = "badc", t = "baba"（b->b、d->b 撞到同一个 b）。
//   2. unordered_map 的 operator[] 在键不存在时会自动插入默认值 '\0'，不能直接写 s2t[a] != b，
//      必须先用 count/find 确认键已存在再比对。
//   3. 字符集是任意有效 ASCII 字符（0~127），不是只有 26 个小写字母；若改定长数组需开 128 格。
//
// 优化与对比
//   - 定长数组版：用 int s2t[128], t2s[128] 初始化为 -1（或记录上次出现位置 i + 1），
//     直接以 unsigned char 作下标，省去哈希计算与堆分配，常数更小。
//
// 复杂度
//   时间 O(n)，n 为字符串长度；
//   额外空间 O(|Σ|)，字符集大小 |Σ| = 128（ASCII），即 O(1)。

#include <string>
#include <unordered_map>
using namespace std;

class Solution {
public:
    bool isIsomorphic(string s, string t) {
        unordered_map<char, char> s2t;
        unordered_map<char, char> t2s;

        for (int i = 0; i < (int)s.size(); ++i) {
            char a = s[i];
            char b = t[i];

            if (s2t.count(a) && s2t[a] != b) {
                return false;
            }
            if (t2s.count(b) && t2s[b] != a) {
                return false;
            }

            s2t[a] = b;
            t2s[b] = a;
        }
        return true;
    }
};
