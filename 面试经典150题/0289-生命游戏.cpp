// 题号:0289  题名:生命游戏  难度:中等
// 链接:https://leetcode.cn/problems/game-of-life/
// 状态:用户确认 AC（2026-12-07），先完成 O(mn) 副本版 AC，再完成 O(1) 原地两位编码版 AC。下方记录原地解法。
//
// 思路
//   朴素写法另开一份 ans 矩阵，保证统计 8 个邻居时原面板只读不被污染，空间 O(mn)。
//   原地 O(1) 的关键：board 里存的是 int，可以用二进制最低两位 [新][旧] 同时保存两代状态：
//     第 0 位（最低位）= 旧状态（0 死，1 活）
//     第 1 位（次低位）= 新状态（初始全为 0，默认下一代死）
//   第一趟逐格扫描：
//     - 读邻居旧状态用 board[i][j] & 1（只看最低位，屏蔽已经写入的新状态）。
//     - 只需对“下一代活”的两种情况点亮第 1 位：board[r][c] |= 2（不动第 0 位）。
//   第二趟统一右移：board[r][c] >>= 1，挤掉旧状态，新状态落到最低位。
//   （等价方案：用过渡态 -1 表示活转死、2 表示死转活，旧活看 abs(v) == 1，第二趟 v > 0 ? 1 : 0。）
//
// 踩坑记录（本次实踩）
//   1. 副本版声明空 vector<vector<int>> ans; 后直接下标写入（空 vector 越界老坑），
//      须定长初始化 ans(m, vector<int>(n, 0))。
//   2. 行列上界写反：m = board.size() 对应 r，n = board[0].size() 对应 c，非方阵必错。
//   3. 8 邻居边界：用 [max(0, r - 1), min(m - 1, r + 1)] 与 [max(0, c - 1), min(n - 1, c + 1)]
//      夹在网格内；注意列起点是 c - 1 别手滑写成 n - 1；且必须跳过自身 (i == r && j == c)。
//   4. 赋值当比较：if (x = 3 && board[r][c] == 0) 因 && 优先级高于 =，等价于 x = (3 && ...)，
//      导致所有死细胞全部复活，应写 x == 3。
//   5. 原地版读邻居不能写 board[i][j] == 1：前面扫过的“活→活”格子已从 1 (01) 变成 3 (11)，
//      写 == 1 会漏数 3。最小反例：2×2 全 1 棋盘会错成 [[1, 1], [0, 0]]。必须用 board[i][j] & 1。
//      （当前格 board[r][c] 尚未改写，写 == 1 与 (board[r][c] & 1) == 1 等价。）
//
// 复杂度
//   时间 O(mn)，每格至多检查 8 个邻居；额外空间 O(1)。
//
// 复习自测
//   用 2×2 全 1 棋盘手推第一趟：为什么 (1, 0) 若用 == 1 判邻居会误死，而 & 1 不会？
//   不看笔记口述 & 1、|= 2、>>= 1 各自在二进制 [新][旧] 上做了什么，再闭卷重写。
//   逐步演示见 notes/矩阵/生命游戏演示.html。

#include <algorithm>
#include <vector>

class Solution {
public:
    void gameOfLife(std::vector<std::vector<int>>& board) {
        const int m = static_cast<int>(board.size());
        const int n = static_cast<int>(board[0].size());

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                int live = 0;
                for (int i = std::max(0, r - 1); i <= std::min(m - 1, r + 1); ++i) {
                    for (int j = std::max(0, c - 1); j <= std::min(n - 1, c + 1); ++j) {
                        if (i == r && j == c) continue;
                        if (board[i][j] & 1) {
                            ++live;
                        }
                    }
                }

                if (board[r][c] == 1 && (live == 2 || live == 3)) {
                    board[r][c] |= 2;
                } else if (board[r][c] == 0 && live == 3) {
                    board[r][c] |= 2;
                }
            }
        }

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                board[r][c] >>= 1;
            }
        }
    }
};
