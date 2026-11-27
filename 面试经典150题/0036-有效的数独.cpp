// 题号:0036  题名:有效的数独  难度:中等
// 链接:https://leetcode.cn/problems/valid-sudoku/
// 官方题解:https://leetcode.cn/problems/valid-sudoku/solutions/1001859/you-xiao-de-shu-du-by-leetcode-solution-50m6/
// 状态:看题解后理解，自敲修正后 AC（2026-11-27，用户确认）
//
// 思路
//   一次扫描，跳过 '.'。扫描到数字时，分别查它在本行、本列、本宫是否
//   已出现。只要有一处出现过就返回 false，否则在三张表上标记。
//   digit = ch - '1' 把字符 '1' 到 '9' 映射到下标 0 到 8。
//
// 小宫编号
//   棋盘每 3 行合成一排小宫，每 3 列合成一列小宫。整数除法把
//   棋盘行列号 0～2、3～5、6～8 分别归到小宫行列号 0、1、2。
//   小宫编号等于前面的宫数。上方有 r / 3 整排，每排有 3 个宫，
//   同一排左边还有 c / 3 个宫，合起来就是 (r / 3) * 3 + c / 3。
//   例如 (4, 6) 上面有 3 个宫，左边有 2 个，属于 5 号宫。
//   移到 (4, 5) 时跨过宫的边界，5 / 3 = 1，编号变成 4。
//   交互演示见 notes/矩阵/小宫编号演示.html。
//
// 判重表与官方写法
//   boxes[9][9] 的第一维是 9 个小宫，第二维是每个宫内的 9 种数字。
//   例如 boxes[5][6] 表示 5 号宫里是否见过数字 7。
//   也可以用 boxes[3][3][9]，以 boxes[r / 3][c / 3][digit] 定位。
//   官方用 int 表，先加一再判次数是否超过 1。这里用 bool 表，先查
//   是否见过再标记。两种写法在同一个格子发现重复。{} 让标记初始为
//   false，官方 int 表的 memset 与 {0} 见 notes/C++语言参考.md。
//
// 自敲踩坑
//   1. if (ch = '.') 会把 ch 赋值为 '.'。赋值表达式的结果也是 '.'，
//      转成 bool 是 true，每格都执行 continue，漏掉所有判重。
//      应写 if (ch == '.')，只跳过空格。
//   2. 函数末尾的 return true 需要分号，否则编译失败。
//
// 复杂度
//   棋盘固定为 9×9，最多检查 81 格，额外使用 3×9×9 个布尔标记，
//   时间和额外空间皆为 O(1)。

#include <vector>

class Solution {
public:
    bool isValidSudoku(std::vector<std::vector<char>>& board) {
        bool rows[9][9]{};
        bool cols[9][9]{};
        bool boxes[9][9]{};

        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                char ch = board[r][c];
                if (ch == '.') {
                    continue;
                }

                int digit = ch - '1';
                int box = (r / 3) * 3 + c / 3;
                if (rows[r][digit] || cols[c][digit] || boxes[box][digit]) {
                    return false;
                }

                rows[r][digit] = true;
                cols[c][digit] = true;
                boxes[box][digit] = true;
            }
        }

        return true;
    }
};
