// 题号:0049
// 题名:字母异位词分组
// 难度:中等
// 链接:https://leetcode.cn/problems/group-anagrams/
// 状态:AC
// 首次完成:2026-12-13
// 完成方式:看题解后理解
// 熟练程度:一般
// 待闭卷复写:是
// 薄弱点:从两两判定转到按键分组、二维 vector 追加、遍历键值对时的 first 和 second、组间与组内顺序
// 算法标签:哈希表、字符串、排序
//
// 思路:
//   0242 判断两个词是否同组。这里要让每个词直接找到自己的组。字母及次数相同，
//   排序后的字符串就相同，反过来也成立。用排序副本作键，把原词追加到对应数组。
//   例如 eat、tea 都用 aet 作键，mp["aet"] 依次存入 eat、tea。最后每次取出一整组。
// 复杂度:
//   m 为单词数，n 为最大词长。平均时间 O(m·n log n)（n >= 2），额外空间 O(m·(n+1))。
//   长度为 0 或 1 的词也要处理，每个至少花 O(1) 时间。表中存了键和所有原词的副本。
// 坑:
//   1. 初稿用 strs[0].size() 扫所有词。["a","ab"] 会漏掉 b，首词较长时还可能越界。
//      若逐对扣频次，必须先判等长。以空串开头时，固定循环次数为 0 更会跳过所有字符。
//   2. quota 定义在外层循环外，每次换基准词都要清空。复制 cnt 只能隔离本轮扣减，
//      无法清掉上轮累加的字符。扣成负数后 break 也只退出字符循环，不能再无条件收词。
//   3. 只比较 k > i 容易漏掉基准词和单独成组的词，已分组的词也可能再次被收集。
//      按键分组让每个输入位置只入组一次。["","a",""] 中两个空串都要保留。
//   4. 初稿的 ans.push_back.push_back() 不能连写。push_back 要传一个元素，返回 void。
//      给一组加词用 mp[key].push_back(s)，给答案加组用 ans.push_back(p.second)。最后返回 ans。
//   5. unordered_map 不保证各组顺序。组内 vector 保留原词加入顺序，本题允许任意组序。
//   6. 下方 AC 原码的 auto p 会复制整个键值对，ans.push_back(p.second) 又复制一组。
//      仅读取时可写 const auto& p 省去前一次复制。p.first 是排序键，p.second 是原词数组。

#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string,vector<string>>mp;
        vector<vector<string>>ans;
        for(string s:strs)
        {
            string key=s;
            sort(key.begin(),key.end());
            mp[key].push_back(s);
        }
        for(auto p:mp)
        {
            ans.push_back(p.second);
        }
        return ans;
    }
};
