// 题号:0020
// 题名:有效的括号
// 难度:简单
// 链接:https://leetcode.cn/problems/valid-parentheses/
// 状态:AC
// 首次完成:2026-12-21
// 完成方式:看题解后理解
// 熟练程度:待确认
// 待闭卷复写:待确认
// 薄弱点:从括号嵌套理解后进先出，区分栈的取值、弹出和判空操作
// 算法标签:栈、字符串
//
// 思路:
//   内层必须先闭合，所以右括号只能匹配最近一个尚未配对的左括号。左括号入栈，
//   右括号与栈顶匹配后出栈。遍历结束时栈为空，说明所有左括号都已配对。
// 复杂度:
//   时间 O(n)，额外空间 O(n)。全部是左括号时，栈中会留下 n 个字符。
// 坑:
//   遇到右括号先判空再取栈顶。([)] 数量相等但次序错误，(() 还剩一个左括号。

#include <stack>
#include <string>
using namespace std;

class Solution {
public:
    bool isValid(string s) {
        stack<char> st;
        for(char c:s)
        {
            if(c == '(' || c == '[' || c == '{')
                st.push(c);
            else
            {
                if(st.empty())
                    return false;
                if (c == ')' && st.top() != '(') return false;
                if (c == ']' && st.top() != '[') return false;
                if (c == '}' && st.top() != '{') return false;
                st.pop();
            }
        }
        if(!st.empty())
            return false;
        return true;
    }
};
