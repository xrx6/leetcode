// 题号:0048  题名:旋转图像  难度:中等
// 链接:https://leetcode.cn/problems/rotate-image/
// 状态:用户确认 AC（2026-11-29）。下方记录本次讲解的解法。
//
// 思路
//   r = row（行下标），c = column（列下标），两者都从 0 开始。
//   顺时针旋转 90 度后，原来向右的 c 格变成向下的 c 格，
//   原来向下的 r 格变成从右往左的 r 格，因此 (r, c) -> (c, n - 1 - r)。
//   先沿主对角线转置，得到 (c, r)，再左右反转每一行，得到 (c, n - 1 - r)。
//   3×3 矩阵的六次交换见 notes/矩阵/旋转图像演示.html。
//
// 实现细节
//   转置时从 c = r + 1 开始，每对对称位置只交换一次。遍历全矩阵会把它们换回来。
//   std::swap 在 <utility> 中。std::reverse 在 <algorithm> 中，反转 [first, last)。
//   auto& row 是原矩阵一行的引用。写成 auto row 会复制整行，reverse 只修改副本，
//   因此 matrix 最终只完成转置。reverse(row.begin(), row.end()) 反转整行。
//
// 复杂度
//   两步分别做 O(n²) 次操作，时间 O(n²)，额外空间 O(1)。

#include <algorithm>
#include <utility>
#include <vector>

class Solution {
public:
    void rotate(std::vector<std::vector<int>>& matrix) {
        const int n = static_cast<int>(matrix.size());

        for (int r = 0; r < n; ++r) {
            for (int c = r + 1; c < n; ++c) {
                std::swap(matrix[r][c], matrix[c][r]);
            }
        }

        for (auto& row : matrix) {
            std::reverse(row.begin(), row.end());
        }
    }
};
