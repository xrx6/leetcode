// 题号:0054  题名:螺旋矩阵  难度:中等
// 链接:https://leetcode.cn/problems/spiral-matrix/
// 状态:看过讲解后自敲，修正边界判断后 AC（2026-11-28，力扣 27/27）
//
// 思路
//   [top, bottom] × [left, right] 是还没有读过的矩形，四个边界都包含在内。
//   顺时针读上边、右边、下边、左边。每读完一条边，立即收缩对应边界，
//   下一条边从更新后的矩形里取格子，拐角因此只读一次。
//   逐边遍历和错误对照见 notes/矩阵/螺旋矩阵演示.html。
//
// 自敲踩坑
//   1. 只剩一行时，读完上边后 ++top > bottom。此时右边的行循环会跳过，
//      但下边的列循环仍可能读取旧 bottom 行。示例 2 的内圈只剩 [6, 7]，
//      少了这句 break 会继续读下边，把 6 再收一次。
//   2. 只剩一列时，读完右边后 --right < left。此时下边的列循环会跳过，
//      但左边的行循环仍可能读取旧 left 列。[[1],[2],[3]] 会多读一个 2。
//   3. --bottom 后也可以检查 bottom < top。这里省下检查，因为下一步
//      扫左边时 row 从 bottom 开始，row >= top 已经为假。回到 while 后退出。
//      例如 2×2 在扫完下边时就已读完，收缩后 bottom = 0、top = 1。
//   ++top > bottom 等价于先 top++ 再检查 top > bottom。
//   --right < left 等价于先 right-- 再检查 left > right。
//
// size() 与下标
//   size() 返回无符号的元素数，最后一个下标要减 1。本题行列至少为 1 且很小，
//   int bottom = matrix.size() - 1 在题目约束下也成立。
//   等号左边的 int 只转换最终结果。常见平台上，空容器的 size() - 1 先在
//   无符号类型内回绕到最大值。用 auto 会保留这个值，C++20 起转成 int
//   时结果可以是 -1（如 32 位 unsigned int 转 32 位 int）。先把 size()
//   转成 int 再减则直接算出 -1，前提是原始长度能放进 int。
//
// 复杂度
//   每个格子只读一次，时间 O(mn)，额外空间 O(1)（不计返回数组）。

#include <vector>

class Solution {
public:
    std::vector<int> spiralOrder(std::vector<std::vector<int>>& matrix) {
        int top = 0, bottom = static_cast<int>(matrix.size()) - 1;
        int left = 0, right = static_cast<int>(matrix[0].size()) - 1;
        std::vector<int> ans;

        while (top <= bottom && left <= right) {
            for (int col = left; col <= right; ++col) {
                ans.push_back(matrix[top][col]);
            }
            if (++top > bottom) {
                break;
            }

            for (int row = top; row <= bottom; ++row) {
                ans.push_back(matrix[row][right]);
            }
            if (--right < left) {
                break;
            }

            for (int col = right; col >= left; --col) {
                ans.push_back(matrix[bottom][col]);
            }
            --bottom;

            for (int row = bottom; row >= top; --row) {
                ans.push_back(matrix[row][left]);
            }
            ++left;
        }

        return ans;
    }
};
