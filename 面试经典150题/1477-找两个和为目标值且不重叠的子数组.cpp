// 题号:1477  题名:找两个和为目标值且不重叠的子数组  难度:中等
// 链接:https://leetcode.cn/problems/find-two-non-overlapping-subarrays-each-with-target-sum/
// 状态:看题解后理解(待自己敲一遍 AC)
//
// 思路:
//   要同时回答两件事:①哪些子数组和为 target;②从中挑两个不重叠的,长度
//   和最小。①的钥匙是全正数(arr[i] >= 1):窗口和随扩张严格增 → 对每个
//   右端 r,和恰为 target 的左端 l 至多一个,且 l 随 r 单调不退 → 同向
//   双指针一趟扫出全部定和窗口(滑动窗口,本仓库首次出场)。
//   ②的关键观察:任何不重叠的一对窗口,必有一方完整位于另一方左侧——
//   枚举"右窗口"的右端点 r,搭档只须满足「结尾 < 当前窗口开头 l」,
//   不重叠自动成立。搭档不必知道是谁,只要最短长度 → 前缀最小递推:
//   best[i] = 结尾 <= i 的定和窗口最短长度 = min(best[i-1], 以 i 结尾
//   的窗口长度),与 121「截止 i 的最低价」同构:枚举右端,左边压缩成
//   一个聚合量。窗口 [l..r] 命中时,答案候选 = (r-l+1) + best[l-1]。
//   固定右窗口时搭档取历史最短不劣(长度和两项独立),而每个窗口都有
//   被枚举为"右窗口"的一轮,最优对不会被漏。
// 复杂度:
//   时间 O(n)(l、r 各至多前进 n 步)  空间 O(n)(best 数组)
// 坑:
//   1. 不重叠的判据是 best[l-1],不是 best[r-1]:搭档必须「结尾在当前窗口
//      开头 l 之前」;只按「结尾 < r」配会配出共享元素的窗口。标本
//      [1,1,2,1,1], target=3:两个定和窗口 [1,2]/[2,1] 共用下标 2,正确
//      答案 -1,错版会输出 4。示例 5 特意强调 [1,2]/[2,1] 重叠,防的就是它。
//   2. best 必须携带历史:best[r] = min(best[r-1], cur);只写 cur 会丢掉
//      更早更短的窗口——示例 2 的 1+1=2 正是靠历史里的 [7] 拿到的。
//   3. 滑动窗口的命根子是全正数:和严格单调,l 才只进不退,才是 O(n)。
//      一旦出现 0/负数此路塌掉,得换前缀和+哈希(560 那套)。
//   4. l == 0 时 best[l-1] 读 best[-1] 越界(vector 下标家族,238 空
//      vector / 274 差一位同族),配对前先判 l > 0。
//   5. INF 取 INT_MAX/2 而非 INT_MAX:cur + best 两个"无穷大"相加不溢出
//      (45 无穷大初值同款);窗口和每轮结束 <= target+1000 <= 1e8+999,
//      int 全程够用,无需 long long。
//   6. 单个元素就 > target 时窗口会被缩空(l = r+1, sum = 0):target >= 1
//      保证 sum == target 不会在空窗上成立,无需特判,下一轮接着走。
// 进阶:
//   等价写法「分界线拼装」:对每个分界 i,候选 = 左半定和窗口最短 +
//   右半最短(leftBest[i] + rightBest[i+1]),两遍滑动窗口 + 前缀/后缀
//   最小——与 55 的可达分界线同款"枚举分界"直觉;本质与本文 best[l-1]
//   一致(分界即 l-1)。
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minSumOfLengths(vector<int>& arr, int target) {
        int n = arr.size();
        const int INF = INT_MAX / 2;                      // 半个 INT_MAX,相加不溢出
        vector<int> best(n, INF);                         // best[i]: 结尾 <= i 的定和窗口最短长度
        int ans = INF;
        int sum = 0;
        for (int l = 0, r = 0; r < n; r++)
        {
            sum += arr[r];
            while (sum > target)
            {
                sum -= arr[l++];                          // 全正数: 缩到 <= target 即停,l 只前进
            }
            int cur = (sum == target) ? r - l + 1 : INF;  // 以 r 结尾的定和窗口,至多一个
            best[r] = min(r > 0 ? best[r-1] : INF, cur);  // 前缀最小,携带历史更短窗口
            if (cur != INF && l > 0)
            {
                ans = min(ans, cur + best[l-1]);          // 搭档结尾 < l,与 [l..r] 必不重叠
            }
        }
        return ans >= INF ? -1 : ans;
    }
};
