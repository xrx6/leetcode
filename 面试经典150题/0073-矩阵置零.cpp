// 题号:0073  题名:矩阵置零  难度:中等
// 链接:https://leetcode.cn/problems/set-matrix-zeroes/
// 状态:用户确认 AC（2026-11-29），自评还不熟练，待闭卷重写。下方记录本次讲解的解法。
//
// 思路
//   先用 O(m + n) 空间想：第一趟把原始 0 所在的行和列分别记下来，第二趟再清零。
//   扫到 0 就立即清零会污染还没读到的格子，导致新写的 0 继续触发清零。
//   把标记压到矩阵里：matrix[i][0] == 0 表示第 i 行要清零，
//   matrix[0][j] == 0 表示第 j 列要清零（i、j 都从 1 开始）。
//   首行和首列自己是否整条清零，必须在写标记前分别记录。matrix[0][0] 无法存下两个独立状态。
//   写标记和读标记时都只遍历内部。在清完内部之前，首行和首列继续保存标记。
//
// 复杂度
//   时间 O(mn)，额外空间 O(1)。
//
// 复习自测
//   为什么 [[1,2,0],[3,4,5],[6,0,7]] 中 matrix[2][0] 写成 0 后，matrix[1][0] 仍保留 3？
//   推演 [[1,0,2]]、[[1],[0],[2]] 和 [[0]]，再闭卷复写四步。
//   逐步演示见 notes/矩阵/矩阵置零演示.html。

#include <vector>

class Solution {
public:
    void setZeroes(std::vector<std::vector<int>>& matrix) {
        const int m = static_cast<int>(matrix.size());
        const int n = static_cast<int>(matrix[0].size());

        bool firstRowZero = false;
        bool firstColZero = false;
        for (int j = 0; j < n; ++j) {
            if (matrix[0][j] == 0) firstRowZero = true;
        }
        for (int i = 0; i < m; ++i) {
            if (matrix[i][0] == 0) firstColZero = true;
        }

        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                if (matrix[i][j] == 0) {
                    matrix[i][0] = 0;
                    matrix[0][j] = 0;
                }
            }
        }

        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                if (matrix[i][0] == 0 || matrix[0][j] == 0) {
                    matrix[i][j] = 0;
                }
            }
        }

        if (firstRowZero) {
            for (int j = 0; j < n; ++j) matrix[0][j] = 0;
        }
        if (firstColZero) {
            for (int i = 0; i < m; ++i) matrix[i][0] = 0;
        }
    }
};
