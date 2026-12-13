// 题号:0290
// 题名:单词规律
// 难度:简单
// 链接:https://leetcode.cn/problems/word-pattern/
// 状态:AC
// 首次完成:2026-12-12
// 完成方式:看过提示
// 熟练程度:熟练
// 待闭卷复写:待确认
// 薄弱点:字符串按空格拆词（istringstream 与手写攒词）、unordered_map::count 成员函数用法与默认值
// 算法标签:哈希表、字符串
//
// 思路:
//   与 0205 同构字符串完全同宗：本质是检验 pattern[i]（字符）与 s 中第 i 个单词之间的
//   一一对应（双射）——同一字母不能映射到不同单词（不变卦），不同字母也不能映射到同一单词（不撞车）。
//   多出来的一步是先把整串 s 按空格拆成单词列表 words：
//     1. 先比数量：pattern.size() != words.size() 直接返回 false。
//     2. 再同步遍历，维护 char->string 和 string->char 两张哈希表，任一方向冲突即返回 false。
//   两种拆词方式对比：
//     - 新写法（istringstream，按空白拆词最省事，头文件 <sstream>）：
//         istringstream iss(s);
//         vector<string> words;
//         string w;
//         while (iss >> w) words.push_back(w);
//     - 旧写法（手写逐字符攒单词，换个分隔符就能通用于逗号/斜杠等场景）：
//         vector<string> words;
//         string w;
//         for (char c : s) {
//             if (c == ' ') {
//                 if (!w.empty()) { words.push_back(w); w.clear(); }
//             } else {
//                 w.push_back(c);
//             }
//         }
//         if (!w.empty()) words.push_back(w); // 别漏最后一个单词（末尾无空格）
// 复杂度:
//   设 n = pattern.size()，m = s.size()；时间 O(n + m)，额外空间 O(m)。
// 坑:
//   1. 必须先比 pattern.size() 与 words.size()：数量不同一定不匹配，且防后续下标越界。
//   2. istringstream 拼写是 i + string + stream（不是 istreamstring），循环用 while (iss >> w)。
//   3. count 是成员函数且传键不传下标：写 a.count(pattern[i])，不要写 count(a[pattern[i]])。
//      a[key] 在键不存在时会自动插入默认值（string 为 ""，char 为 '\0'），不先 count 直接比会首遇即判 false。
//   4. 手写拆词时，循环结束后别忘补塞最后一个单词。

#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
    bool wordPattern(string pattern, string s) {
        istringstream iss(s);
        unordered_map<char, string> a;
        unordered_map<string, char> b;
        vector<string> words;
        string w;
        while (iss >> w) {
            words.push_back(w);
        }
        if (pattern.size() != words.size()) {
            return false;
        }
        for (int i = 0; i < (int)pattern.size(); ++i) {
            if (a.count(pattern[i]) && a[pattern[i]] != words[i]) {
                return false;
            }
            if (b.count(words[i]) && b[words[i]] != pattern[i]) {
                return false;
            }
            a[pattern[i]] = words[i];
            b[words[i]] = pattern[i];
        }
        return true;
    }
};
