// 题号:0155
// 题名:最小栈
// 难度:中等
// 链接:https://leetcode.cn/problems/min-stack/
// 状态:AC
// 首次完成:2026-12-27
// 完成方式:看过提示
// 熟练程度:熟练
// 待闭卷复写:是
// 薄弱点:连续出栈时恢复最小值，区分成员变量与构造函数的局部变量，取栈顶前判空
// 算法标签:栈、设计题
//
// 思路:
//   只记上一次的最小值，连续弹出几个最小值后就无法恢复更早的记录。
//   辅助栈每层保存主栈到这一层为止的最小值。两个栈同步弹出，上一层的最小值就回到了栈顶。
// 复杂度:
//   各操作时间 O(1)。主栈有 n 个元素时，辅助栈额外占用 O(n) 空间。
// 坑:
//   两个栈要声明为成员变量，写在构造函数体内的局部变量无法供其他方法使用。
//   第一次入栈或清空后重新入栈时，mins 为空，直接压入 value，不能访问 mins.top()。

#include <algorithm>
#include <stack>
using namespace std;

class MinStack {
private:
    stack<int> s;
    stack<int> mins;
public:
    MinStack() {

    }

    void push(int value) {
        s.push(value);
        if(!mins.empty())
            mins.push(min(value,mins.top()));
        else
            mins.push(value);
    }

    void pop() {
        s.pop();
        mins.pop();
    }

    int top() {
        return s.top();
    }

    int getMin() {
        return mins.top();
    }
};
