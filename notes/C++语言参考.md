# C++ 语言参考

> 横向的语言知识库:不管做哪道题都用得上的 C++ 写法与坑。按主题持续追加 · 始于 2026-09-07

## 坑总集(复习价值最高 ⭐)

| 坑 | 症状 | 正确写法 |
|---|---|---|
| `==` 当 `=` 用 / `=` 当 `==` 用 | `==` 当 `=` 编译报错或静默无效；`=` 当 `==` 静默赋值且常被 `&&` 抢优先级（289 自敲 `if (x = 3 && board[r][c] == 0)` 实际算 `x = (3 && ...)`，所有死细胞复活） | 赋值用 `=`，比较用 `==` |
| `cout << nums1` | vector 没有 << 重载,编译不过 | 删掉,力扣不需要输出 |
| for 循环用逗号 | `for(int i=m, i<n, i++)` 编译不过 | `for(int i=m; i<n; i++)` 三个分号隔开 |
| 条件位逗号运算符 | `for(int i=0; i<n,c<=0; i++)` 编译运行都不响:逗号先算左再丢,条件只剩 `c<=0`,左条件 `i<n` 形同虚设(167 自敲 TLE 标本:答案保证存在兜住;无答案则 i 越过 n 内层空转、外层永真 → 死循环) | 多条件用 `&&`;找到即 return 免标志位;逗号在 for 头只配「多初始化/多步进」位 `for(i=0,j=n-1;…;i++,j--)`——与上一行互为镜像:分号位逗号响亮编译错,条件位逗号静默通过 |
| 循环条件 `\|\|` | 其中一边到 -1 还在被访问 → 越界 | 双指针「比较型」循环用 `&&`(比较需要两边都有效) |
| `*(nums)` | vector 是对象不是指针,不能解引用 | 读元素用 `*j`(指针)或 `nums[j]`(下标) |
| 哨兵用 `<=` | 多走一步,访问 end 位置越界 | `j < end`,哨兵是排他的 |
| 判断方向反了 | 写成 `if(== val) 做点什么` | 应为 `if(!= val) 抄写`,等于 val 的动作是「跳过」 |
| 非 void 函数不写 return | 编译不过(26/80 踩过) | 签名承诺了返回类型就要兑现:26 `return slow+1`,80 `return slow` |
| 空 vector 当计数器 `count[x]++` | 越界写,首用例即崩(169) | 值域小且非负才能数组计数;任意值(±10⁹/负数)用 `unordered_map` |
| map 按下标扫 `j<m.size()` | `m[j]` 访问即插入,size 与 j 同涨 → 死循环 MLE(169) | 遍历用 `for (auto& [k,v] : m)`;只判存在用 `m.count(x)` |
| `int dp[n][2]` 当二维数组 | VLA 是 C99 特性非标准 C++:MSVC 编译错;大 n 爆栈且无法 catch(122) | `vector<vector<int>> dp(n, vector<int>(2))` 或滚动变量;大数组放堆 |
| `vector<int> dp; dp[0]=0` | 空 vector 下标写 = 解引用空指针,UBSan: reference binding to null pointer(45/238/68 三次;42 同型潜伏) | 构造时定长 `vector<int> dp(n, val)`;`operator[]` 不检查不扩容,大小只走构造/resize/push_back |
| `INT_MAX` 当无穷大 | `dp[j]+1` 溢出成负数,min 结果悄悄错(45) | 「够大的具体数」:答案上界+1(如 10001)或习惯值 0x3f3f3f3f |
| 成员写进构造函数 | `RandomizedSet(){ vector<int> nums; }` 是局部变量,函数结束即销毁,成员函数看不见(380) | 声明放类体 `private:` 下;vector/map 默认构造自动为空,构造函数留空即可 |
| 成员函数漏括号 | `nums.size-1` 把「函数本身」当值用,编译不过(380) | `nums.size()`;C++ 取东西的动作普遍带 `()` |
| 边遍历边 `erase(it)` 后 `++it` | 迭代器失效,跳元素/崩溃 | `it = v.erase(it)` 接管「下一个有效位置」,删除分支不再 `++` |
| `back()`/`end()` 混用 | `*end()` 解引用哨兵 = UB | 要**元素**用 `front()/back()`,要**位置**用 `begin()/end()`;末元素 = `*(end()-1)` |
| `'IV'` 当字符串用 | 单引号只装**一个**字符;'IV' 是多字符字面量,类型 int(GCC ('I'<<8)\|'V'=18774),塞进 char 截断成 'V'——只警告不报错,六种减法符号全退化成第二个字符,含 4/9 的输入全 WA(12 自敲:3749→MMMDCCLX,不含 4/9 的 2047 个侥幸全过) | 两字以上用双引号配 `string`:`map<int,string>{{4,"IV"}}`;单引号留给单字符 |
| 双引号装单字符去比 char | `s[i] != " "`:char 和字符串字面量(const char\*)比较,warning+编译错——报错把类型写在脸上:'value_type (aka char)' vs 'const char \*' | 比 char 用单引号 `' '`;双引号配 string。与 'IV' 行互为镜像:那边单引号装多字静默截断,这边响亮报错(151 自敲:滤芯判据+逐词翻共 3 处 " " 全炸) |
| `else` 后跟缩进对齐的多条语句 | 只有第一条属于 else:`else l++; c++;` 的 c++ 悬空在循环体层、每轮都执行——58 自敲里恰被 continue 跳过/break 截住,巧合无害(未爆);换个控制流就 WA | `else { l++; c++; }`:复合语句一律大括号,让缩进说实话 |
| 哨兵位置被当值读 | 逐词翻收尾循环写到 `i <= n`,判据直接 `s[i] == ' '` → i==n 时 s[n] 越界读 | 哨兵只当信号,不当值:`i == n \|\| s[i] == ' '` 左项真时短路,右项不会被读(151);坑「哨兵用 <=」的病根是**解引用**哨兵,`<=` 走到哨兵本身不病 |
| 空 vector/string 调 `pop_back()`/`back()` | 无参数可查,标准库不检查:空容器上是 UB,**不抛异常**,静默(与空容器 operator[] 同族) | 靠不变量/约束保证非空(151 解一 pop_back 由「至少一词 ⇒ ans 非空」兜底);不放心就先判 `empty()` |
| 元素当位置传给算法 | `reverse(s[start], s[i])` 把 char 塞给要迭代器的参数,模板报错一大片(151 逐词翻) | 算法要**位置**:`s.begin()+start`;`s[start]` 是**值**(差一个解引用:`s[k] ≡ *(s.begin()+k)`) |
| cctype 家族直接喂 char | isalnum/tolower 参数是 int,要求 unsigned char 值域或 EOF;负 char 是 UB(125 未爆:题面限可打印 ASCII;UTF-8 ≥0x80 字节经 signed char 成负数,迁移必雷) | 字节流先过 `(unsigned char)c`;tolower 返回 int,ASCII 下接回 char 无损 |
| 空串 s[0](string 特权位) | string 的 pos==size() 返回 '\0' 有定义(C++11 起,再多一位才 UB),vector 同位是 UB——同一下标写法合同差一格;392 无空 s 守卫版 (空,"x") 靠 '\0' 配不上 + 同轮 j==m(0==0) 侥幸返真,真死穴是 (空,空) 循环不进返假(纯逻辑层) | 守卫要不要看骨架:扫 t 驱动的循环不进落 false,要 m==0 守卫;s 驱动(跳表/二分)循环不进天然落 true,不用守卫 |
| 守卫放 && 右侧 | `while(a[i+1]==a[i] && i<j)`:&& 从左到右求值短路,访问排在守卫前=先访后判,守卫形同虚设;i 的同值块铺到数组末尾时 i 一路 ++ 到 n-1,下轮条件先读 a[n](15 二交自敲:ASAN heap-buffer-overflow,判官 [0,0,0,0] 11/316;最小标本 [-2,1,1] 仅 3 格;a[r-1] 那侧同笔误恒界内,单独未爆) | 守卫换左 `while(i<j && a[i+1]==a[i])`——「守卫在前」细化到 && 的左操作数:判先于访就安全,访先于判才要命(151 哨兵行 `i==n \|\| s[i]==' '` 同宗:左项真时短路,右项不会被读) |
| `upper_bound` 当 `lower_bound` | 一个是「第一个 >」、一个是「第一个 >=」:判据带 >= 时 upper 把恰好相等的命中静默放走(209 解二标本:最优窗恰和 target,判官示例1 [2,3,1,2,4,3]/7 upper 版收 3 真 2;最小标本 t=1 a=[1] 输出 0) | 判据 >= 配 lower_bound、> 配 upper_bound;两者都返回位置(迭代器),`- v.begin()` 换下标;找不到给 end()(下标=size()),先判再用 |
| `size_t` 减法当上界 | `for(i=0;i<=s.size()-k;i++)`:k>n 时无符号减法回绕成 2⁶⁴ 级大数,条件恒真 → substr 越界抛 out_of_range(RE),operator[] 版 UB(30:k=m·len 上限 150000 远超 s 上限 1e4,k>n 是常态输入;最小标本 s="a"/["aa"];判官示例 k≤n 全没爆=同型潜伏;转写仿真回绕穷举池 16.0% 爆) | `int n=s.size()` 先收窄再算,或条件写加法 `i+k<=n`(加法不回绕);能提前判 k>n 直接返回更省 |
| 位运算 `&` 优先级低于 `==` | `v & 2 == 2` 被解析为 `v & (2 == 2)` 即 `v & 1`（`& 1 == 1` 碰巧等价，换其他位静默错） | 只判非零直接 `if (v & 1)`；要比较必须加括号 `if ((v & 2) == 2)` |
| `count(m[k])` 当成员函数调 | `count(a[pattern[i]])` 既把成员函数写成自由函数，又用 `a[k]` 触发了自动插默认值（0290 自敲） | 写成 `a.count(pattern[i])`：点号调成员函数，参数传键本身 |

## sort(`<algorithm>`,力扣免 include)

```cpp
sort(v.begin(), v.end());                    // 默认升序,区间 [begin, end) 左闭右开
sort(v.begin(), v.end(), greater<int>());    // 降序
sort(v.begin(), v.end(), [](int a, int b) {  // 自定义:返回 true 表示 a 排 b 前
    return abs(a) > abs(b);
});
// 普通数组:sort(arr, arr + n);
```

### 二维 vector 的默认排序

对 `vector<vector<int>>` 调用默认的 `sort`，会按**字典序**升序排列整行。比较两行时，从左往右看，第一对不同的数字决定顺序。如果一行是另一行的前缀，较短的行排在前面。

第 56 题里，每行都是 `[起点, 终点]`，所以**先按起点升序，起点相同再按终点升序**，无需自定义比较函数。

```cpp
#include <algorithm>
#include <vector>
using namespace std;

int main() {
    vector<vector<int>> intervals = {{8, 10}, {2, 6}, {1, 5}, {1, 3}, {15, 18}};
    sort(intervals.begin(), intervals.end());
    // 排序后为 {{1, 3}, {1, 5}, {2, 6}, {8, 10}, {15, 18}}
}
```

- `[1, 5]` 和 `[2, 3]` 比，起点 `1 < 2`，所以 `[1, 5]` 在前，终点无需比较。
- `[1, 5]` 和 `[1, 3]` 比，起点相同，终点 `3 < 5`，所以 `[1, 3]` 在前。

## reverse(`<algorithm>`,力扣免 include)

```cpp
reverse(v.begin(), v.end());           // 整段翻转
reverse(v.begin(), v.begin() + k);     // 只翻前 k 个:区间同样是 [first, last) 左闭右开
reverse(s.begin() + start, s.begin() + i);   // 逐词翻:151 用它把整体翻倒掉的词内字母翻回
```

用法见 `翻转/三次翻转.md`(189 / 151)。

- 第 48 题用 `std::swap(a, b)`（`<utility>`）交换两个矩阵元素，再用 `std::reverse(row.begin(), row.end())`（`<algorithm>`）原地反转一整行。`row.end()` 是尾后位置，区间依然是左闭右开。[第 48 题题解](../面试经典150题/0048-旋转图像.cpp)

## cctype 字符分类:isalnum / tolower(125 语言点)

```cpp
isalnum(s[l])       // 字母或数字(ASCII:A-Z a-z 0-9)
tolower(s[l])       // 大写→小写;非字母原样返回('0'→'0')
```

**家族两系,一眼分清**:

| 系列 | 干什么 | 常用成员 | 返回 |
|---|---|---|---|
| is* 判别系 | 问问题:是这类字符吗 | isalnum(=isalpha\|\|isdigit)、isalpha、isdigit、isspace、isupper、islower、ispunct | 是→**非零**(不保证是 1),否→0 |
| to* 变换系 | 动手脚:变成对应形态 | tolower、toupper | 变换/原样后的字符(int) |

- **名字就是英语**:isalnum = is + alnum(phanumeric)——al=alpha 字母、num=numeric 数字,题面「字母数字字符」原文即 alphanumeric,函数名就是题面直译;isalpha 只占 al 半边,num 归 num 管(125 坑1 病根)。家族命名全是规律:「is+类别词(缩写)」问句(isdigit=digit、isspace=space、ispunct=punctuation、isupper/islower=case、isxdigit 的 x=hexadecimal)与「to+方向」祈使句(tolower/toupper)——与「is 系问话、to 系动手」口诀同源。
- **判别系只能当真假用**:`if(isalnum(c))` 合法;`isalnum(c)==1` 是雷——标准只承诺「非零」,实现返回 2 时 ==1 悄悄变 false,编译器不管。
- **手写等价物**(理解用,平时写库函数):isalnum ⇔ `('0'<=c&&c<='9')||('A'<=c&&c<='Z')||('a'<=c&&c<='z')`;tolower ⇔ `('A'<=c&&c<='Z')?c+32:c`(ASCII 大小写恰差 32)。
- **参数合同是 int 不是 char**:家族要求实参值域为 `unsigned char` 或 `EOF`。可打印 ASCII(0x20~0x7E)恒非负,直接喂 char 安全(125 靠题面约束兜住);**负 char 是 UB**——扩展字节(≥0x80)落到 signed char 就成负数,处理 UTF-8/原始字节流前先 `(unsigned char)c`。
- **tolower 不需要「是字母才调」的分支**:对非字母原样返回,两侧统一过一遍即归一(125 坑2:不归大小写,"aA" 误 false)。
- **返回 int**:`char c = tolower(x)` 接回再用;ASCII 输入下值域不超 char,无损。
- **char 本身是 1 字节整数,下标收的是它的编码值**(0003 问答):`cnt[s[r]]` ≡ `cnt[(int)s[r]]`——整型提升把 char 自动升 int,进来一个 'a' 就是 `cnt[97]++`,桶计数的桶号=字符编码;`cnt['a']` 字面量下标同样合法。想看字符的编码值得 `cout << (int)s[r]`(裸 `<< s[r]` 走 char 特化,打的是字符不是数)。signed char 一旦为负=负下标=负偏移,下一行的雷区正是从这条推出来的。
- **同一雷区的兄弟写法(0003 补)**:拿 char 当数组下标 `cnt[s[i]]`——signed char 一旦为负即负下标 UB,与家族过同一道 `(unsigned char)` 闸(3 未爆:题面限可打印 ASCII 兜住)。

## 二分查找族:lower_bound / upper_bound(`<algorithm>`,0392 跳表、209 解二)

```cpp
int j = lower_bound(v.begin(), v.end(), x) - v.begin();  // 第一个 >= x 的位置(换算下标)
int k = upper_bound(v.begin(), v.end(), x) - v.begin();  // 第一个 >  x 的位置
```

- 两者都返回**位置**(迭代器),`- v.begin()` 用指针之差换算下标(27 裸指针版「指针之差=保留个数」同款);找不到返回 `end()`(下标 = size()),哨兵只当信号不当值——先判再用。
- 一字之差定生死:判据带 `>=` 用 lower_bound、带 `>` 用 upper_bound——「恰好等于」的命中只有 lower 收,upper 静默放走(209 解二:最优窗恰和 target,upper 版丢解)。手写二分同一坑:收缩侧 `lo=mid+1 / hi=mid` 与判据的等号必须配套。
- 前提是区间**有序**;209 的前缀和全正严格递增,才轮到二分上场(「前缀和把区间和坍缩成两数比较」,167 同宗)。
- 量级账先于选型:比较目标 `pre[i]+target` 两端各在 int 内、相加未必在(209 里最大 2e9,贴 INT_MAX 的线只剩 7%)——贴线就整体升 long long(45 的 INT_MAX 加法家族)。


## 长度

- vector:`v.size()`(返回无符号 size_t;`v.size()-1` 在空 vector 时下溢成大数,循环会飞)
- string:`s.size()` 或 `s.length()`,两者完全等价;vector 没有 length(),别记混
  - `string`、`vector`、`deque`、`list`、`set`、`map` 和常用的哈希集合、哈希表都支持 `empty()` 和 `size()`。`forward_list` 有 `empty()`，没有 `size()`。169 中 `m.size()` 数的是不同键的个数。
  - `string` 可以用 `s[i]`、`for (char c : s)`、`back()` 和 `push_back(c)`。`stack`、`queue` 和 `priority_queue` 也能判空、查大小，但没有公开的 `begin()` 和 `end()`，不能直接用范围 for 遍历。
  - 为什么有两个名字:string 比 STL 容器诞生得早,先有 length();STL 后来统一成 size(),string 两个都保留
  - `s.size()` 同样返回无符号 size_t,空串 `s.size()-1` 与 vector 同款下溢——125 自敲标本:`int r=s.size()-1` 立刻收进 int,回绕被转换截在原地(n≥1 根本不回绕;空串主流平台得 -1 恰好无害);**留在无符号域进比较/更长运算才是爆点**(如 `i < s.size()-1` 空串时右端巨大,循环飞);30 是真爆标本:减数不是 1 是 k=m·len(上限 150000>n),`i<=s.size()-k` 回绕恒真,循环一路走到 substr 抛 out_of_range——判官示例 k≤n 全没爆,同型潜伏(坑总集「size_t 减法当上界」行);参考版解二同型:`i <= s.size()-total` 在 total>n 时回绕,改用 `i + total <= n` 后无解时循环不进
  - 心智模型:`string ≈ vector<char> + 字符串专用操作`(+拼接、字典序比较、substr)——≈ 展开见下节「string 是 vector 吗」
- 原生数组没有成员函数 `arr.size()` 和 `arr.empty()`。C++17 引入了 `<iterator>` 中的 `size(arr)` 和 `empty(arr)`。对 `char arr[10000]`，它们分别返回 10000 和 `false`，即使用来模拟的栈里一个元素都没有。
  - 在数组定义处也可以用 `sizeof(arr) / sizeof(arr[0])` 计算元素个数。形参写成 `char arr[]` 时，函数收到的是指针，`sizeof(arr)` 得到指针大小。此时要单独传长度，或用数组引用保留长度信息。

## 栈和双端队列

`stack<char> st;` 定义了一个名叫 `st` 的空栈，尖括号里的 `char` 表示每次存一个字符。存整数就写 `stack<int> nums;`。

```cpp
#include <iostream>
#include <stack>
using namespace std;

int main() {
    stack<char> st;
    st.push('(');
    st.push('[');
    if (!st.empty()) {
        char c = st.top();  // 复制栈顶，栈里仍有两个字符
        st.pop();           // 只删除，不返回字符
        cout << c << ' ' << st.top();  // 输出 [ (
    }
}
```

`top()` 和 `pop()` 都要求栈非空。`pop()` 的返回类型是 `void`，所以 `char c = st.pop();` 编译不通过。先取值再删除时，用 `char c` 保存副本，弹出后别再使用指向原栈顶的引用。

### 数组能当栈用，为什么还要 stack

栈规定后进先出。`stack` 只公开栈顶的读写操作，看到类型就知道访问顺序，写 `st[0]` 或 `st.erase(...)` 会在编译时被拦住。用 `vector` 或数组时，由自己保证只在同一端操作。

| 动作 | `stack<char> st;` | `vector<char> v;` | `char a[10000]; int top = -1;` |
|---|---|---|---|
| 压入 `c` | `st.push(c)` | `v.push_back(c)` | `a[++top] = c` |
| 读栈顶 | `st.top()` | `v.back()` | `a[top]` |
| 弹出一个 | `st.pop()` | `v.pop_back()` | `--top` |
| 是否为空 | `st.empty()` | `v.empty()` | `top == -1` |
| 有效元素数 | `st.size()` | `v.size()` | `top + 1` |

手写数组时，`top` 是最后一个有效下标。第一次入栈用 `++top`，先把 −1 加到 0 再写。依次存入 `(`、`[`、`{` 后，`top` 为 2。弹出一次后 `top` 变成 1，`a[2]` 可能仍是 `{`，但已不属于栈。再压入一个字符会覆盖它。写入前要保证还有容量，取值和弹出前都要保证 `top >= 0`。

### push 和 push_back 用在哪

`deque` 是双端队列（double-ended queue）。`stack` 和 `queue` 是容器适配器，默认都用 `deque` 存元素，各自只开放所需的操作。

| 类型（头文件） | 插入 | 读取下一次要删除的元素 | 删除 |
|---|---|---|---|
| `stack`（`<stack>`） | `push(x)` | `top()` | `pop()` |
| `queue`（`<queue>`） | `push(x)` | `front()` | `pop()` |
| `vector`（`<vector>`）当栈 | `push_back(x)` | `back()` | `pop_back()` |
| `deque`（`<deque>`）操作尾部 | `push_back(x)` | `back()` | `pop_back()` |
| `deque` 操作头部 | `push_front(x)` | `front()` | `pop_front()` |

```cpp
deque<int> dq;
dq.push_back(2);
dq.push_back(3);
dq.push_front(1);       // [1, 2, 3]
cout << dq[1];          // 2
dq.pop_front();         // [2, 3]
dq.pop_back();          // [2]
```

在默认的底层容器上，`stack` 和 `queue` 的 `push` 都会调用 `push_back`。栈从尾部取出，队列从头部取出。队列的 `back()` 也能读，但它读的是队尾。也可以显式指定 `stack<char, vector<char>> st;`，对外仍然用 `push`、`top`、`pop`。

`vector` 的元素连续存放，尾部追加均摊 O(1)，头部插删要移动后续元素，耗时 O(n)。`deque` 通常分段存储，支持两端 O(1) 插删。二者下标访问都是 O(1)，在中间插删最坏都是 O(n)。

### cout 输出字符还是数字

`cout << c` 根据 `c` 的类型选择输出方式。`char` 按字符输出，转成 `int` 后按整数输出。`const char` 中的 `const` 只限制修改，不改变输出方式。

```cpp
char c = '1';
cout << c << ' ';                    // 1
cout << static_cast<int>(c) << ' ';  // ASCII 环境下是 49
cout << c - '0' << ' ';              // 整数 1，前提是 c 在 '0' 到 '9' 之间
cout << static_cast<char>(65);       // ASCII 环境下是 A
```

### empty、clear 和 erase

`empty()` 只查询，不改内容。`if (st.empty())` 表示栈空，`while (!st.empty()) st.pop();` 才会逐个弹出直到栈空。`stack` 和 `queue` 都没有 `clear()` 或 `erase()`。

```cpp
vector<int> v = {1, 2, 3, 4, 5};
v.erase(v.begin());                 // 删掉 1，剩下 [2, 3, 4, 5]
v.erase(v.begin() + 1);             // 当前下标 1 是 3，剩下 [2, 4, 5]
v.erase(v.begin(), v.end());        // 删除整个区间，效果等同于 v.clear()

string s = "hello";
s.erase(2);                         // 从下标 2 删到末尾，剩下 "he"
s.erase();                          // 清空，效果等同于 s.clear()
```

两次删除连续执行。第一次删除后，原来的 2 移到下标 0，3 移到下标 1。第二行重新调用 `begin()`，再往后走一格，所以删掉 3。`vector` 删除位置及之后的迭代器都会失效。

`v.erase(v.begin() + i)` 接收指向元素的迭代器，要求 `0 <= i < v.size()`。`v.erase(i)` 和无参的 `v.erase()` 都不能这样用。只想删最后一个时，先确认非空，再用 `v.pop_back()`。

## string 删段·取段·定长:erase / substr / resize(14、151 问答)

```cpp
s.erase(pos, len);                // 从下标 pos 删 len 个字符(原地修改,最常用)
s.erase(pos);                     // 只给下标 = 从 pos 删到**末尾**(不是只删一个!)
s.erase(it);                      // 删迭代器指着的那一个字符
s.erase(first, last);             // 删迭代器区间 [first, last)
s.resize(k);                      // 定长:截短到 k 格,或撑长补 '\0'——151 压实后砍废尾就是它(resize(slow))
s.resize(k, 'x');                 // 撑长时补指定字符(缺省才是 '\0')
string t = s.substr(pos, len);    // 取段:从 pos 拷贝 len 个,**不动原串**;len 缺省 = 取到尾
```

- **第二参数是「要删的长度」,不是结束下标**:想删下标区间 [i,j) 写 `erase(i, j-i)`。
  14 自敲版 `erase(pos, s.size())` 二参远超剩余长度,标准库**钳制**成「删到尾」恰好
  无害——这层宽容是钳制给的,不是「删 len 个」的语义本身;一参数 `erase(pos)` 才是
  把「删到尾」说准的写法。
- **substr 是反视角**:erase 删掉不要的(原地),substr 拿出想要的(拷贝);跳过
  [i, i+len) 一段 = `s.substr(0,i) + s.substr(i+len)`。substr(pos) 一个参数=从 pos
  取到尾,与 erase(pos) 对偶。
- **erase 单次 O(n)**(后面字符整体前搬):循环里逐个 erase 易到 O(n²),逐字符删改
  用双指针/栈;**边遍历边 erase 迭代器失效**,正解 `it = s.erase(it)`(坑总集已有行,
  vector 同款)。
- 删最后一个用 `s.pop_back()`;`s.erase(s.size()-1)` 是同效果的 erase 写法。
- **pop_back = 砍尾的最短写法**(151 问答):无参数、返回 void、size 减 1;与 resize 砍尾同款近似 O(1)——只挪 size 标记和结尾 `'\0'`,不搬字符、不还仓库。151 解一末尾 `ans.pop_back()` 就是「统一动作+末尾一刀」的那一刀。尾部三个粒度:**pop_back 砍 1 格 / erase(k) 删到尾 / resize(k) 钉总长**——同一根尾巴的三种说法。string 和 vector 都有它(容器公共接口,string ≈ vector<char>);push_back/pop_back 一推一弹,均摊 O(1)——尾部是 O(1) 的老家,中间删 O(n) 的代价全花在维持顺序上(380 用乱序换掉的正是这笔)。
- **pop_back 不返回删掉的值**(返回 void):`char c = s.pop_back();` 编译不过。想「取走最后一个」是两步:`char c = s.back(); s.pop_back();`——380 换尾删除的 `int last = nums.back(); ... nums.pop_back();` 就是活例。
- **空容器上 pop_back/back 是 UB,不抛异常**(坑总集已立行):标准库的检查策略——**带参数的按参数查**(substr/erase 的 pos 越界抛 out_of_range,`at(i)` 查下标),**无参的动作**(operator[]/back/pop_back)默认调用者保证前置条件。151 的 pop_back 靠约束兜底(至少一词 ⇒ ans 非空)。
- **substr / resize = 151 双解的化身**(151 问答):解一(拷贝派,O(n) 空间)`ans += s.substr(i+1, end-i)` 把词拷出来拼答案;解二(原地派,O(1) 空间)`s.resize(slow)` 把压实后的废尾一刀砍掉。erase/substr 是「删掉不要的/拿出想要的」对偶(14),resize 补上第三角「把长度钉在 k」——三个都在「原地改自己」和「拷贝出新串」两大阵营里站队:erase、resize 原地派,substr 独守拷贝派。
- **宽容度不对称**(151 问答,与 14 的 erase 二参钳制同族):substr 的 len 要多了只是**钳到尾**——`substr(2, 1000)` 在 5 格串上老实给 [2, 末尾];但 pos 越界(pos > size())直接抛 out_of_range。规矩一句话:**pos 是「起点必须存在」,len 是「要多少给多少」**——erase 的 (pos, len) 同款规矩。30 坑7 未爆现场:线内边界写 j<n,尾块钳成短串、长度<L 必非词,自动走清窗分支,全池与严边界逐例一致——钳位替守卫干了一趟活;但 pos 越界(30 坑4 的死法)同一家函数不兜。
- **substr 的三副参数与成本**(30 讲解):`substr(pos, len)` 定长取段 / `substr(pos)` 从 pos 拷到尾 / `substr()` 整串拷贝——三副都是**拷贝出新串**,O(len) 真拷字符;30 解一每块一次 substr(每次 O(L)),n 块合计 O(n·L) 就是全算法的主要开销——「取货的代价记在货长上」,块数账要省的正是这笔。`string c = s.substr(j, L);` 右边是临时串,c 从它**接管内存**(移动构造),字符不搬第二遍——每块一次拷贝,没有隐藏翻倍。
- **resize(slow) ≡ erase(slow)**:同一刀的两种说法——「定长到 slow」/「从 slow 删到尾」,151 压实收尾处恰好等价。边界不同:erase 能删中段、只会变短;resize 只管总长(砍尾/撑尾),还能撑长。
- **resize 只认长度,不认条件**(151 问答):它砍的是保留区外的废尾;151 多留的那格空格在 slow−1、**在保留区里面**,resize 的刀口够不着——「该不该少留一格」必须自己做成 `if(slow>0&&s[slow-1]==' ') slow--;`,决策在前、执行(下刀)在后。决策后置成 `pop_back()` 版等价,但删不掉。
- **砍短只挪标记,不还仓库**:resize 砍短近似 O(1)——废字符物理上还躺在串里,capacity 一格不还,只是 size 之外「不算数」了(真想还内存有 shrink_to_fit,但它只是「请求」不保证)。这正是快慢指针框架「保留区 | 未扫区 | 废数据区」的收尾一幕。**resize 动 size,reserve 动 capacity**(自测 16):reserve 完 `v[0]` 照样 UB,下标只认 size。
- **省一步临时**(工程向):`ans += s.substr(...)` 拷两次(substr 先拷出临时串,+= 再拼进 ans);`ans.append(s, pos, len)` 一步直接从 s 拷进 ans——151 解一那种循环拼词的写法。

## 数组名 vs vector 名(最重要的概念区分)

```cpp
int arr[3] = {10,20,30};
arr        // 数组名,表达式中退化成首元素地址
arr[0]     // 值:10
&arr[0]    // 首元素地址,和退化的 arr 一回事
arr[i] ≡ *(arr + i)     // 下标 = 指针算术 + 解引用

vector<int> nums = {10,20,30};
nums       // 对象!不是地址,不会退化
nums[0]    // 值:10
nums.data()     // 底层元素首地址(int*)
&nums[0]        // 同 data()
&nums           // vector 对象自己的地址(另一回事)
// nums + 1 编译不过;cout << nums 编译不过(无 << 重载)
```

## string 是 vector 吗:兄弟,不是父子(151 后追问)

**不是。** string 和 vector<char> 是两个独立类型,没有继承关系,互相赋值/传参编译不过
(`string s = v;` ✗)。但两者签了**同一份容器公共接口合同**(13 问答「size() 不是 vector
的专利」的深层原因),所以**用起来像**——心智模型里那个 ≈ 是「行为像」,不是「血统是」。

- **共有的(合同部分)**:size/empty/begin/end、下标、push_back/pop_back/back、
  resize/erase/clear/swap、连续内存布局(data()/指针算术)、扩容与迭代器失效规则、
  范围 for、进泛型算法——reverse/sort 要的是迭代器,不问容器身份(151 解二对 string
  用 reverse,合同说话)。
- **两者都支持字典序比较**。用 `<` 比较时，`string` 逐字符比，`vector<int>` 逐整数比，见[二维 vector 的默认排序](#二维-vector-的默认排序)。
- **string 独有(文本语义)**:`+`/`+=` 拼接(vector 没有 operator+)、substr、c_str()、`<<`/`>>` 流式读写(vector 没有——
  坑总集「cout << nums 编译不过」的另一面就是 string 有)、字面量直接构造
  (`string s = "abc"` 行,`vector<char> v = "abc"` 编译不过)、stoi/to_string 配套。
- **看不见的第 N+1 格**:string 保证结尾有一个 `'\0'`(c_str()/data() 的承诺,C++11 起
  两者的承诺一致),vector<char> 不保证——151 逐词翻的哨兵 i==n,物理对应物就是这格
  「不算数但存在」的终结符。
- **字面量不是 string**:`"abc"` 的类型是 `const char[4]`(含结尾 '\0'),
  `auto s = "abc";` 得到 `const char*`,`sizeof("abc") == 4`;它只是能**隐式转**成 string。
- **历史**:string 比 STL 容器诞生得早,先有 length(),STL 统一成 size() 时两个都保留
  (13 问答)——先来的老兵后来签合同,不是从 vector 特化出来的。选型:文本语义
  (拼/比/输出)用 string;「元素恰好是 char 的数组」(当栈、拓扑序)用 vector<char>。

内存布局:vector 是两层的——对象本体(约 24 字节,栈上)里存着「数据在哪/多长/容量」,元素本体在堆上。

一句话:**数组名「就是」一段内存的地址(用时退化);vector 名「是」一个管理着另一段堆内存的对象(要地址主动 `.data()`)**。

## vector 的两副括号:尖括号装类型,圆括号装初值(0006 问答)

```cpp
vector<string> rows(min(numRows,n));         // 0006:尖=每格装 string;圆=开局 min(numRows,n) 格
vector<int> leftmax(n, 0);                   // 0042:每格装 int;开局 n 格、每格初值 0
vector<vector<int>> dp(n, vector<int>(2));   // 二维:每格装"装 int 的 vector",初值是整条 vector<int>(2)
```

- **尖括号 `<>` = 模板参数(编译期,填类型)**:vector 本身是**模具**(类模板)——「可变长数组」与「装什么」无关,库只造模具,装什么由尖括号填。`vector<int>`、`vector<string>`、`vector<vector<int>>` 是同一副模具浇出的三个**不同类型**,不是同一个类的三种用法;尖括号里只能放类型,`vector<10>` 编译不过(有模板收数字,如 `array<int,10>` 的 10,叫非类型模板参数——vector 不收)。
- **圆括号 `()` = 构造参数(运行期,传值)**:开局几格、每格初值。一个参数=格数(元素默认初始化:string 默认空串,所以 0006 的桶开局就能 +=);两个参数=格数+初值;`{10,20,30}` 列表=按内容造。构造参数可以是任意运行期表达式——0006 的 `min(numRows,n)` 当场算,同一行两副括号各干各的活。
- **彩蛋**:string 的全名是 `basic_string<char>`——它自己就是模板浇出来的成品,标准库给这个成品起了别名;「兄弟不是父子」那节的 string,出生证上写的也是模具。
- **口诀:尖括号定「装什么」(编译期定死),圆括号定「装多少、初值啥」(运行期传入)**。

## 指针算术(单位是「元素」,不是字节)

```cpp
int* end = nums.data() + nums.size();  // 指针 + 整数:前进 n 个元素
                                       // 真实地址 + n × sizeof(int)
return i - nums.data();                // 指针 − 指针:隔着几个元素
                                       // 字节差 ÷ sizeof(int)
// 对称性:(p + n) - p == n
// 哨兵 end:可以算、可以比(j < end),不能解引用(*end 越界)
// 指针 + 指针:非法,编译不过
// 指针相减只在同一数组内才有意义
```

示例(int 4 字节,data()=0x1000,4 个元素):

```
0x1000 [10] ← data()
0x1004 [20]
0x1008 [30]
0x100C [40]
0x1010 (无) ← data()+4 = end
```

## 迭代器:三招合同,指针就是数组的迭代器

```cpp
int arr[5] = {3,0,6,1,5};
int* p = arr;           // 数组名退化成首地址——这就是数组的 begin
int* e = arr + 5;       // 尾后哨兵——这就是数组的 end
for (; p != e; ++p) *p; // 三招:!=(比)、++(走)、*(读)

vector<int> v = {3,0,6,1,5};
auto it = v.begin();    // vector 迭代器 ≈ data() 指针穿马甲
for (; it != v.end(); ++it) *it;
```

- **为什么发明它**:sort/find 想通吃所有容器,只定最小合同「能指着取(`*it`)、能前进(`++`)、能比到头没有(`!=`)」,谁满足就伺候谁。C 的指针天生会三招 → **指针就是数组的迭代器**,`sort(arr, arr+n)` 因此成立,同一份 sort 也吃 vector(`sort(v.begin(), v.end())`)。
- **begin()/end() 是「取起点/哨兵的函数」**:`v.begin()` 指首元素,`v.end()` 指最后一格的**再下一格**(哨兵:可以算、可以比,**不可解引用**)。左闭右开让「空区间」免费表示(begin==end)。
- **范围 for 是迭代器的皮肤**:`for (int x : v)` 展开成 begin/end + 三招循环,裸数组同样适用(`for (int x : arr)` 合法)。
- **能力分级**:vector/数组 = 指针级全能(`it+3`、`it1-it2`、`<`);map/list = 只能 `++/--` 一步步走。所以 find 谁都能伺候,`it - v.begin()`(迭代器换下标)只有指针级的能玩。
- **算法参数要位置,不要值**(151 问答「不能写 s[start] 吗」):`reverse(s.begin()+start, s.begin()+i)` 的参数回答「从哪格翻到哪格」,是**位置**问题;`s[start]` 是 **char 值**,回答不了(字符还会重复——哪个 'o'?),塞进去模板推导直接失败。位置与元素差一个解引用:`s[k] ≡ *(s.begin()+k)`——坑总集「back()/end() 混用」行是同一个区分。`begin()+start` 里的 + 是指针算术,单位 = 字符不是字节。**标准库没有下标版 reverse**,想用下标自己手写(三次翻转.md 的 `myReverse(s, l, r)` 闭区间版):换算 `reverse(begin+start, begin+i) ⇔ myReverse(s, start, i-1)`——std 版 [first,last) 左闭右开,手写习惯 [l,r] 闭区间,那个 −1 漏了会把分隔空格卷进词里翻坏词边界(151:翻 [0,5] 闭区间,"dlrow olleh" 变 " worldolleh",两词粘连)。
- **指到的元素带成员时,`*it` 升级成 `->`**(12 问答):`it->first` ≡ `(*it).first`——先解引用拿到指着的那格,再对它取成员。map 的一格是 `pair<const int,string>`,两个成员名定死:`first` 键、`second` 值(位置编号,没有内涵)。**分工口诀:手里是对象(或引用)用 `.`,手里是指针/迭代器(指向对象)用 `->`**。vector<int> 的迭代器指向的元素是 int 本身,没成员可取,所以只见 `*it` 不见 `->`;经迭代器只能改 `it->second`——键是树排座的依据,准改值不准改键。
- **auto 顺理成章**:迭代器真实类型如 `unordered_map<int,int>::iterator`,没人手写——`auto it = m.find(k);` 让编译器按右边填类型,编译期钉死,不是「万能变量」。三大高频岗位:`auto it = m.find(...)`、`auto it = v.begin()`、`for (auto& [k,v] : m)`。

## class 与 return(力扣提交格式的原理)

- `class Solution` 只是**外壳**:LeetCode 规定的提交打包格式,判题机按 `Solution s; int k = s.removeDuplicates(nums);` 调用。类本身不干活,干活的是里面的**成员函数**。
- 函数签名 `int f(...)` 开头的 int 是对编译器的承诺:非 void 函数**必须 return**,不写编译不过——和写在不在 class 里无关,任何函数都一样。
- 原地修改的题为什么还要返回值:改完的数组尾点是废数据,**有效长度只有写代码的人知道**,判题机自己看不出来。返回值 = 汇报「前 k 个是答案」,判题机只检查前 k 位。
- 对照实例:27 `return i - nums.data()`,26 `return slow + 1`,80 `return slow`——全是这句汇报。

### 成员变量和构造函数

在 0155 和 0380 里，判题机会对同一个对象连续调用多个函数。**下次调用还要用的数据，放在类里作为成员变量。** 如果写成 `History() { stack<int> values; }`，这个局部变量在构造函数返回时就销毁了，其他成员函数也看不到它。

```cpp
#include <stack>
using namespace std;

class History {
private:
    stack<int> values;
public:
    History() {}
    void push(int x) { values.push(x); }
    bool empty() const { return values.empty(); }
};
```

执行 `History a, b;` 时，两个对象各有一个栈。进入构造函数体之前，`values` 已经默认构造为空栈，所以函数体可以留空。执行 `a.push(5);` 后，`a.empty()` 返回 `false`，`b.empty()` 仍返回 `true`。

空栈可以直接 `push(x)`。如果要用旧栈顶算出待压入的值，就得先对**准备读取的那个栈**判空。0155 第一次执行 `s.push(value)` 后，主栈已有元素，辅助栈 `mins` 仍为空，此时不能读 `mins.top()`。

## unordered_map(哈希表)

```cpp
unordered_map<int,int> m;       // 声明:键类型, 值类型
m[x]++;                         // 取值/累加;键不存在自动插入且值初始化为 0
if (m.count(x)) {...}           // 只判存在用 count,别用 m[x](会顺手插入!)
for (auto& [k,v] : m) {...}     // 遍历键值对,k 键 v 值(C++17)
```

- **心智模型**:vector 是一排连续格子,按「位置」取——下标必须小、非负、且开过那么长;unordered_map 是一堆带标签的抽屉,按「值」取——标签可以是任意 int(甚至 string),首次访问自动开抽屉。
- `operator[]` **访问即插入**:169 的 MLE 标本——第二趟 `for(j=0;j<m.size();j++) if(m[j]>...)`,每圈插入键 j,size 与 j 同步涨,循环条件永真,插到内存爆。多数元素恰为负数时才暴露;小非负值的用例全靠侥幸通过。
- **插入副作用也有「安静模式」**:13 的值表 `val[s[i]]` 若吃到表外字符,不崩不越界——静默插入一个 0 值键,答案悄悄错。全靠题面「仅含七种字符」兜底,同 42 删判空:约束拦得住运行时,拦不住代码形状。**读没进过账的键再减**也一样安静:30 坑6 病版 `win[词]--` 落到没进过账的键,插 0 减成 -1;Python 转写同一行响亮 KeyError——同一病灶两副面孔,响的抓得早。
- **建表一步到位**:`unordered_map<char,int> val = {{'I',1},{'V',5},{'M',1000}}` 列表初始化,一对 `{}` 一个 pair,构造时全部进表(13 的七键值表)。169/380 都是运行期逐键插入;只读定表这样写最省,语义与逐个插入完全一致。
- `m.size()` 是「**不同键的个数**」,不是值域宽度;map 的键是散的,不能按下标扫,只能遍历键值对。
- **begin() 拿到的是整格,不是键**(12 问答):迭代器指向 `pair<const int,string>`,键值**同在一格**——`*it` 整对、`it->first` 键、`it->second` 值;「rbegin() 打头的是 1000」是简称,严格说是「键为 1000 的那格打头,格里的 "M" 在同一位置」。谈顺序只说键,因为**排序合同只看键**:找座、升序、greater 翻转、唯一性全压在 first 上,值是搭车的——键唯一才排得了座,值可重复没法排;键 const、值可改,恰因值不参与排座(改值不乱树序)。电话簿:按姓名(键)排、按姓名查,号码(值)随便改。
- `map` vs `unordered_map`:前者红黑树,按键有序,O(log n);后者哈希,无序,平均 O(1)。刷题默认 unordered,只有要按键的顺序遍历时才用 map。
- **map 的遍历序与写入序无关**(12 问答):初始化列表升着写、降着写、乱着写,正向遍历(begin→end)一律按键升序——每个键插入时靠 `<` 在树上找座,不是按插入先后排队,这就是「坑 3 在 map 版不存在」的合同面。**方向由用哪对迭代器决定**:begin/end 升、rbegin/rend 降——写入顺序和遍历方向是两件独立的事(12 代码里降着写初始化只是给人读的,真正让 1000 打头的是 rbegin)。想让 begin() 直接最大键打头还有第三招:换比较器 `map<int,string,greater<int>>`,合同从「按 <」翻成「按 >」。unordered_map 同样与插入序无关,但那份顺序**无保证**——共性是「无关」,差异是「有没有承诺」。
- **选型口径**(12 问答):哈希表的岗位 =「键稀疏 + 单点查 + 不要顺序」(13 的 `val[s[i]]` 正是);**要按序扫描 → 数组或 std::map;键稠密(如 1..3999 连续)→ vector 直下标**,连哈希都省。12 的贪心吃面额表的降序,unordered_map 遍历序无保证,等于随机排列的表;`map` + `rbegin()/rend()` 反向迭代可用(升序反着走即降序),且把「写对顺序、两表对齐」变成容器合同——键值同节点,坑 3/坑 4 在这版里不存在,代价是节点分散、写法啰嗦。
- **字符串键的岗位——定长块当原子**(30):键空间 26^L 开不出数组桶(数组桶三条件「值域小且非负」第一条就挂),键就得交给哈希——3 的 cnt[128] 升格为词账本 unordered_map<string,int>;substr O(L) 造键、哈希 O(L) 搅键,块当货进出窗各一次,账本跟着 O(1) 增减——压统计量的框架原样,压的东西从数组桶换成带标签的抽屉。
- 数组计数 `vector<int> count(N,0)` 只在「值域小且非负」时可用(构造时定长清零,不是 push_back——push_back 只在末尾追加,不改变「值→格子」的映射)。
- **哈希原理三句话**(380 深入):①哈希函数把键搅成几乎随机的巨大整数(int 基本是自己变身,string 逐字符搅动),同键必同值(确定性),越散越好(均匀);②对桶数取余落桶(和 rand()%n 同一招);③同桶冲突用链挂起。查找 = 算一次哈希 + 走几步短链,与 n 无关 → **平均 O(1)**;最坏全挤一桶退化 O(n),故只承诺「平均」。装填因子 = size/桶数,超 1.0 触发 **rehash**(桶翻倍、全部重挂、迭代器全作废)——所以遍历时别插入。
- **分工三件套**:只判存在 → `count(k)`(纯读探针,0/1,零副作用);判存在+接着读改 → `find(k)` 返回迭代器,`it != m.end()` 为找到,`it->first` 键 `it->second` 值(迭代器像指针,取成员用 `->`);已定位就改**省一次查找**且无插入风险。`m[k]` 仅在「确定存在或本来就想插入」时用。
- **查到哪个键，就用哪个键取值**。0290 用当前字符查对应单词，0001 用补数 `x` 查之前的下标。`mp.count(x)` 只保证 `mp[x]` 已存在。若要把查询和取值放在一起，可以用 `auto it = mp.find(x);`，在 `it != mp.end()` 时读 `it->second`。
- **`count(k)` 的返回值与「没填时默认值」(0290 问答)**:
  - `m.count(k)` 返回键 `k` 在表中的**出现次数**(类型 `size_t`)。因为 `unordered_map` 键唯一，返回值只可能是 **`1`(存在)** 或 **`0`(不存在)**，在 `if (m.count(k))` 里直接当真假用(C++20 也有更直观的 `m.contains(k)` 返回 `bool`)。注意是成员函数且传键本身(`m.count(k)`),不要写成 `count(m[k])`。
  - 键没填过时，表里**根本不存在这条记录**(`count(k)==0`,也不占 `size()`)。但一旦用 `m[k]` 读取不存在的键，`operator[]` 会自动插入该键并把值做**值初始化(默认构造)**：`int`/`double` → `0`，`bool` → `false`，`char` → `'\0'`(ASCII 0 空字符)，`string` → `""`(空串)，`vector` → 空容器，指针 → `nullptr`。所以 205/290 不先 `count` 直接写 `if (a[k] != v)`，首次遇到时拿 `""` 或 `'\0'` 去比，立刻误判返回 `false`。
- **clear() = 账本重开的那一刀**(30 讲解):整表清空、size 归 0,一步到位——比逐键 erase 省「找下一个」的腿;清掉的只是账面,桶的底子一般还在,重建不归它管。30 非词作废用它,清账代价被「每件货进账一次、被清至多一次」摊平(又一本均摊账);配套动作是 l 挪到 j+L——清账不挪指针,窗前段照样挂着非词(30 坑2 的洞)。
- **元素住哪桶由哈希值定**,与插入序无关,跨编译器还可能不同——依赖遍历顺序的代码都是错的;要按键有序遍历用 `map`。

### 遍历键值对时的 `first` 和 `second`（0049）

先看声明。对于 `unordered_map<string, vector<string>> mp`，一个元素是一个 `pair<const string, vector<string>>`。拿到一对键值后，**`first` 取键，`second` 取值**。两个名字指的是同一对里的两个成员，和遍历到第几组无关。它们是数据成员，不加 `()`。

```cpp
using namespace std;
unordered_map<string, vector<string>> mp;
mp["aet"].push_back("eat");
mp["aet"].push_back("tea");

vector<vector<string>> ans;
for (auto p : mp) {
    // p.first 是 "aet"，p.second 是 {"eat", "tea"}
    // p.second[0] 才是组里的第一个词 "eat"
    ans.push_back(p.second);
}
```

| 手里拿到什么 | 怎么取键 | 怎么取值 |
|---|---|---|
| 范围 `for` 中的一对键值 `p` | `p.first` | `p.second` |
| `auto it = mp.find("aet")`，已确认 `it != mp.end()` | `it->first` | `it->second`，等价于 `(*it).second` |
| 已知键 `key` | 直接用 `key` | `mp[key]` 已经是值，不能再写 `mp[key].second`。缺键时会插入 |

**为什么有时 `second` 是数字，有时是一组词？** 看声明的第二个类型。对 `unordered_map<char, int> quota`，`p.second` 是频次。对上面的 `mp`，它是 `vector<string>`。换成 `map` 仍然这样取键和值。

| 写法 | 有没有复制当前键值对 | 在循环中执行 `p.second.clear()` 的效果 |
|---|---|---|
| `for (auto p : mp)`（本次 AC） | 有，键和整组字符串都复制 | 清空副本，表中原组不变 |
| `for (auto& p : mp)` | 没有，引用表中元素 | 清空表中这一组 |
| `for (const auto& p : mp)` | 没有，只读引用 | 编译不通过，适合只读遍历 |

`auto` 让编译器推断类型，`&` 决定这里是否引用原元素。表中键有 `const` 限定，不能通过 `p.first` 改键。上面三种写法里，`ans.push_back(p.second)` 都会把这一组复制到答案。改用只读引用只省去进入循环时的那一次复制。

C++17 还可以给两个成员直接起名，`key` 对应 `first`，`group` 对应 `second`。

```cpp
for (const auto& [key, group] : mp) {
    ans.push_back(group);
}
```

### 二维 vector 的两层 push_back

先看点号左边的容器。去掉最外层的 `vector<...>`，剩下的就是一次应该传进去的元素类型。

| 要做什么 | 左边的类型 | 写法 |
|---|---|---|
| 向一组加一个词 | `vector<string>` | `mp[key].push_back(s)` |
| 向答案加一整组 | `vector<vector<string>>` | `ans.push_back(p.second)` |
| 在答案末尾新建一组，再往里加词 | 先操作外层，再操作内层 | `ans.push_back({});` 然后 `ans.back().push_back(s);` |

`push_back` 返回 `void`，所以不能链式调用。空的 `ans` 也不能直接用 `ans[0]` 或 `ans.back()`。要先创建那一组。对照 [按键分组](哈希表/按键分组.md) 看哈希表如何记录组下标。

## 集合与映射怎么选

先想清楚**查到一个数之后，还需要知道什么**，再看遍历时是否需要按键排序。

| 需要保存的信息 | 无需按键排序 | 按键有序（默认升序） |
|---|---|---|
| 只记哪些键出现过 | `unordered_set<int>` | `set<int>` |
| 每个键还对应一个下标、次数等 | `unordered_map<int, int>` | `map<int, int>` |
| 查找一个整数键的时间，集合或映射中有 n 个键 | 平均 O(1)，最坏 O(n) | O(log n) |

### 0202 快乐数与 0001 两数之和

快乐数只问「4 见过吗」。两数之和还问「之前的 4 在哪个下标」。用同一组输入 `{4, 7, 4}` 看两种记录的区别。

```cpp
#include <unordered_set>
#include <unordered_map>
#include <vector>
using namespace std;

void example() {
    vector<int> nums = {4, 7, 4};
    unordered_set<int> seen;
    unordered_map<int, int> last;
    for (int i = 0; i < 3; ++i) {
        int x = nums[i];
        seen.insert(x);
        last[x] = i;
    }
    // seen 只有 4 和 7，last[4] 已从下标 0 更新为 2。
    seen.erase(4);  // 只剩 7
    seen.clear();   // 清空后 seen.empty() 为 true
}
```

| 本轮下标 | 当前值 x | 插入前 seen.count(x) | 插入后 seen.size() | 写入后 last[x] |
|---|---|---|---|---|
| 0 | 4 | 0 | 1 | 0 |
| 1 | 7 | 0 | 2 | 1 |
| 2 | 4 | 1 | 2 | 2 |

判重时要**先查再插**。如果先执行 `seen.insert(x)`，再问 `seen.count(x)`，第一次遇到 4 也会得到 1。集合没有 `seen[x]` 这种写法。

### 0001 和 0219 都存下标，查的键有什么不同？

设当前值为 `x`。0001 要找能和它凑成目标和的数，0219 要找上一次出现的同一个数。两题都先读旧下标，再写入当前下标。

| 题目 | 查询哪个键 | 查到下标 j 后做什么 |
|---|---|---|
| 0001 两数之和 | `target - x` | 返回 `j` 和 `i` |
| 0219 存在重复元素 II | `x` | 判断 `i - j <= k` |

给上面的数组再添一个 4，得到 `{4, 7, 4, 4}`。设 `k = 1`，读到下标 2 的 4 时，距离 `2 - 0 = 2` 太远，仍要执行 `last[4] = 2`。这样读到下标 3 的 4 时，才能算出距离 `3 - 2 = 1`。只记第一次出现的位置就会漏掉这一对。

`abs(j - i)` 取下标差的绝对值。先查再写保证了 `j < i`，所以这里可以直接写 `i - j`。若先写再查，读到的就是当前下标，距离永远是 0。

### 为什么重复插入不会增加计数

`unordered_set<int>` 存的是整数本身。每个整数就是一个键，只保留一份。想给每个数再配一个下标或次数，就用 `unordered_map<int, int>`。

```cpp
using namespace std;

unordered_set<int> s;
s.insert(5);
s.insert(5);                 // 已经有 5，第二次插入不报错，s.size() 仍为 1
unordered_map<int, int> mp;
mp[5] = 100;                 // 键是 5，关联的值是 100
```

| 想知道什么 | 表达式 | 结果 |
|---|---|---|
| 集合中有几个不同的数 | `s.size()` | 1 |
| 5 在集合里吗 | `s.count(5)` | 1 |
| 映射里有没有键 5 | `mp.count(5)` | 1 |
| 映射里有没有键 100 | `mp.count(100)` | 0，查询不会插入键 |
| 键 5 对应什么值 | `mp[5]` | 100 |
| 删除 5 后还在吗 | 先执行 `s.erase(5)`，再查 `s.count(5)` | 0，删一次就够了 |

`set`、`unordered_set`、`map`、`unordered_map` 的键都唯一，所以成员函数 `count(x)` 只会返回 0 或 1。`!s.count(x)` 等价于 `s.count(x) == 0`。集合没有 `s[x]`。映射有 `mp[x]`，但访问缺失的键会插入默认值，因此只判断存在性时用 `count`。

对前面的 `{4, 7, 4}`，反复写 `last[x] = i` 会更新最近下标，反复执行 `++freq[x]` 才会累计次数。读完后 `freq[4]` 是 2，`freq.count(4)` 仍是 1。

### 用迭代器范围构造集合

`unordered_set<int> s(nums.begin(), nums.end());` 调用了集合的**范围构造函数**。括号里给出读取的起点和停止位置。下面三种写法得到的集合包含相同的数。

```cpp
using namespace std;

vector<int> nums = {5, 5, 6, 7};
unordered_set<int> s(nums.begin(), nums.end());

unordered_set<int> byValue;
for (int x : nums) {
    byValue.insert(x);
}

unordered_set<int> byIterator;
for (auto it = nums.begin(); it != nums.end(); ++it) {
    byIterator.insert(*it);  // it 表示位置，*it 取出这个位置上的数
}
```

读的是左闭右开区间 `[begin, end)`。这里 `begin()` 指向第一个 5，`end()` 是 7 之后的位置。先比较 `it != nums.end()` 才能安全地读 `*it`。空数组的两个位置相等，构造出的集合也为空。

**范围决定读哪些元素，目标容器决定保留什么。** 上面的四个数都要读，集合只保留 5、6、7，原数组不变。写成一行仍需遍历输入，构建哈希集合平均花费 O(n) 时间。

| 写法 | 得到的内容 |
|---|---|
| `set<int> ordered(nums.begin(), nums.end());` | 去重，默认按升序遍历 |
| `vector<int> copy(nums.begin(), nums.end());` | 保留顺序和重复的 5 |
| `vector<int> back(s.begin(), s.end());` | 按哈希集合的遍历顺序取出三个数，无法还原重复值或原顺序 |

`sort(nums.begin(), nums.end())` 和 `reverse(nums.begin(), nums.end())` 也用左闭右开区间，这两个算法直接修改原数组。

### 遍历原数组还是去重后的集合

同样给出 `[5, 5, 6, 7]`，先问自己，删掉第二个 5 会改变答案吗？

- **0219** 要比较两次出现的下标。当 `k = 1` 时，两个 5 正好相邻。去重会丢掉这对下标。
- **0128** 只关心哪些值存在。两个 5 都满足「4 不存在」，遍历原数组就会从 5 出发查两遍。遍历集合时，每个起点只出现一次。

**集合无序，怎样找到起点？** 先把所有数存完，再用 `for (int c : s)` 逐个读。即使先读到 6，也能查到 5，所以跳过 6。读到 5 时查不到 4，才从 5 往后数。判断相邻只看两个数是否相差 1，和原数组的下标、集合的遍历顺序都无关。

```cpp
using namespace std;

// s 是上面建好的集合。这里只在前一个数缺失时开始计数。
int ans = 0;
for (int c : s) {
    if (!s.count(c - 1)) {
        int len = 1;                // 起点 c 已经算进去了
        while (s.count(c + len)) {  // 已找到 c 到 c + len - 1，接着查 c + len
            ++len;
        }
        ans = max(ans, len);
    }
}
```

#### 为什么把自增移进循环体

从 5 开始，两种写法的 `len` 初值都是 1。看每次判断及相应循环体结束后的值。

| 本次查找 | 是否找到 | 条件里写 `s.count(c + len++)` | 查到后在循环体里写 `++len` |
|---|---|---|---|
| 6 | 是 | 2 | 2 |
| 7 | 是 | 3 | 3 |
| 8 | 否 | 4 | 3 |

`len++` 先提供旧值来计算查询键，条件为假时也会自增，所以原写法要用 `ans = max(ans, len - 1)`。单独放在循环体里时，只有查找成功才加一，`len` 就是实际长度。单独一句 `len++;` 和 `++len;` 效果相同。循环体末尾的 `continue;` 可以省去，执行到末尾自然会重新判断条件。

#### 两层循环一共查了几次

**并列循环把次数相加，嵌套循环把每一轮实际做的次数相加。** 例如外层有 n 轮，每轮内层都做 n 次，总数就是 n × n。这里设数组有 n 个数，集合里有 m 个不同的数。

| 操作 | 输入 `[5, 5, 6, 7]` | 一般情况 |
|---|---|---|
| 建集合 | 4 次插入尝试 | n 次 |
| 检查前一个数 | 5、6、7 各查一次 | m 次 |
| 各段的 `while` 条件 | 查 6、7 成功，查 8 失败，共 3 次 | 合计 m 次 |

长度为 L 的一段有 L − 1 次成功查找，最后还有 1 次失败查找。各段互不重叠，段长之和就是 m。即使某次内层循环很长，把所有判断加起来仍只有 m 次。这和 [滑动窗口](滑动窗口/右扩左缩.md) 中左指针累计最多右移 n 步的分析方法相同，叫作**摊还分析**。

这里还用到了另一个条件。哈希集合对整数键的插入和查找平均耗时 O(1)，所以 n + 2m ≤ 3n 次操作平均耗时 O(n)。若大量哈希冲突让单次操作退化到 O(n)，总时间最坏可达 O(n²)。

**什么情况下会重复扫描？** 若从 5、6、7 每个数都开始找，判断次数会变成 3 + 2 + 1。若保留起点判断却遍历原数组，两个 5 又会各查一遍，变成 3 + 3。要让每段只扫一次，既要找对起点，也要让每个起点只出现一次。

## 范围 for(C++11)

### 整数和字符串什么时候用引用

先问两个问题。**这一轮要修改原元素吗？复制一个元素要花多少时间？** 函数参数 `vector<int>& nums` 让函数引用整个数组。循环中 `x` 是否带 `&`，决定每一轮怎样取出一个元素。两处可以分别选择。

```cpp
using namespace std;

vector<int> v = {1, 2, 3};
for (int x : v)  { ++x; }    // 改副本，v 仍是 {1, 2, 3}
for (int& x : v) { ++x; }    // 改原元素，v 变成 {2, 3, 4}

vector<string> words = {"eat", "tea"};
for (const auto& word : words) {
    cout << word << ' ';     // 只读原字符串，不复制每个词
}
```

| 循环变量 | 每轮做什么 | 适合的场景 |
|---|---|---|
| `int x` | 复制一个整数，复制成本固定 | 遍历整数数组或集合，读数、查表 |
| `int& x` | 引用原整数，通过 x 写回 | 要修改 `vector<int>` 中的值 |
| `const int& x` | 只读地引用原整数 | 可以用于数组和集合，未必比 `int x` 快 |
| `const string& x` | 只读地引用原字符串 | 避免每轮复制一个长字符串 |
| `const auto& x` | 让编译器推断元素类型，再绑定只读引用 | 读字符串、矩阵行或键值对 |

**整数也能用引用，为什么常常省略？** 两种写法都要读取整数来计算。复制一个固定大小的 `int` 是 O(1)，编译器可以直接用寄存器中的值，引用不保证更快。复制长度为 k 的字符串要复制 k 个字符，耗时 O(k)。绑定引用只需 O(1)，后续若要输出整个字符串仍要读完 k 个字符。

**为什么两个整数循环都可以直接写 `int`？** `for (int num : nums)` 每次复制一个数，`s.insert(num)` 改动的是集合。`for (int c : s)` 每次取得一个键，用它做计算即可。集合没有下标，按迭代器遍历，不保证插入顺序或升序。键决定元素在哈希表中的位置，不能通过迭代器原地修改，所以这里 `int& c` 无法编译，`const int& c` 可以。

### 其他范围 for 用法

- **什么时候用**:循环体只要元素的值、不需要下标 i——没有 `i<n` 就没有越界机会(121 只读价格,正合适)。
- **什么时候不能用**:需要下标(和 `i-1` 比较、写另一个数组的位置,如 189 翻转区间)→ 传统下标循环。
- 169 修 MLE 的 `for (auto& [k,v] : m)` 就是它 + **结构化绑定**(pair/键值对一次拆两个变量)。
- **二维 `vector` 的每一行是一个 `vector<int>`**。第 48 题用 `auto& row` 绑定原矩阵的那一行，反转会写回原矩阵。写成 `auto row` 时每轮复制整行，`reverse` 仍能运行，但它修改的是该轮结束就销毁的副本。只读整行时可以用 `const auto& row` 避免复制。
- **循环变量类型不必精确匹配**(0006 自敲):`for (int c : s)` 装 string 也编译——char→int 提升塞进 c,`rows[row] += c` 再 int→char 收窄挑中 operator+=(char),两次标准转换全程静默;char→int→char 往返恒保真,结果必对(未爆)。同族变体才开始无声丢值:`for (double d : v)` 装 vector<int> 之类。与坑总集 'IV' 行同在 int↔char 边界——那边多字符拼大 int 截断丢高位、错得响亮;这边单字符值域内,无声地对。
- **只读重元素也付拷贝税**(0006 自敲):`for (string r : rows) x += r;` 每条桶整串拷进 r 再拼接,结果对但白拷 O(n)——上式 `const auto&` 那行说的正是它的解法,0006 的桶(string)就是「大对象」的活例。
- **`&` 买的是「绑定」不是「拷贝」,且只免一层**(0030 问答):`for (auto& w : words) need[w]++;` 的 w 是 words 里那个 string 本体的别名,每轮零拷贝;去掉 & 变 `auto w`,每轮整串拷进 w——词长超过 SSO 阈值(15)还带堆分配,判官上限 5000×30=白拷 15 万字符。只读不写时精确写法是 `const auto&`(引用+禁写回),`auto&` 是「可写引用只用来读」的习惯等价物(169 的 `for (auto& [k,v] : m)` 同款)。& 免不了的一层:`need[w]` 把 w 的内容拷进桶是 map 自己的存货(键要独立长存),谁来都省不掉。反向:想改元素必须 auto&,`auto w` 改的是拷贝、原容器纹丝不动(自测 7)。

```cpp
for (auto& row : dp)
    for (int x : row) {...}
```

## 动态大小的数组:VLA 坑与二维 vector 正解

```cpp
int dp[n][2];                                // VLA:n 运行期才知道 → 栈上动态分
vector<vector<int>> dp(n, vector<int>(2));   // 标准正解:n 行 × 每行 2 个 0
```

- **VLA 是 C99 的东西,不是标准 C++**:GCC 当扩展放行(`-Wpedantic` 能看到警告),MSVC 直接编译错误——力扣能过 ≠ 标准 C++。真正的雷是**栈**:默认 1~8MB,`n×2×4≈240KB`(122)尚安全,10⁵ 级再多一维状态就直奔兆级;爆栈无法 catch,而 vector 分配失败抛 bad_alloc 可救。经验法则:**大数组放堆**,比纠结 VLA 与否更本质(编译期常量的大数组 `int dp[100000][2]` 放栈上同样有爆栈风险,合法≠安全)。
- **构造函数读法**:`vector<T> v(n, val)` = n 份 val 的拷贝;把 T 和 val 都换成 `vector<int>(...)` 就是二维——`vector<int>(2)` 先造临时行 `{0,0}`,外层拷 n 行。
- 访问 `dp[i][j]` 与 C 二维数组**完全同形**(122 里替换声明一行,其余零改动);`dp.size()` 是行数,`dp[0].size()` 是列数。
- 常用四形态:

```cpp
vector<vector<int>> dp(n, vector<int>(m));        // 定长矩阵全 0(DP)
vector<vector<int>> memo(n, vector<int>(m, -1));  // 备忘录全 -1
vector<vector<int>> g(n);                          // n 个空行,行内 push_back(邻接表)
vector<vector<int>> mat = {{1,2,3},{4,5,6}};      // 列表初始化,直接给值
```

- 与 C 二维数组的本质区别:**每行是独立的堆对象,长度可以不一样**(锯齿数组);`g[i].resize(m)` 只改第 i 行。
- 性能一句:`vector<vector<int>>` 是两级跳(dp→行→元素)、n+1 次堆分配;卡常极端场合才用一维 `dp[i*m+j]` 下标换算,刷题与面试不用管。

## 空 vector 下标访问:operator[] 不检查、不扩容(45/238/68 标本,42 同型潜伏;392 反例:string 同位有定义)

```cpp
vector<int> dp;   // 默认构造:size = 0,内部数据指针是 nullptr
dp[0] = 0;        // ← 炸:UBSan 报 reference binding to null pointer
```

- **心智模型**:vector 的大小不是「用着用着就有」,只在**构造 / resize / push_back / insert / clear** 时改变。`operator[]` 只干「往第 i 格读写」一件事——既**不做边界检查**,也**不会扩容**。空 vector 连一格都没有,`dp[0]` 等价于对 nullptr 解引用,未定义行为。
- **为什么平时察觉不到**:`operator[]` 越界不抛异常不报错(会抛 `out_of_range` 的是 `at()`),本地小数据可能「恰好没炸」;力扣开着 UBSan(UndefinedBehaviorSanitizer)才现形。报错行号落在 `stl_vector.h` 是炸在标准库 operator[] 的内部实现处,不是自己代码的行号。
- **正解**:构造时就把格子给足——`vector<int> dp(n, 10001); dp[0] = 0;`(构造函数读法见上一节)。
- **`reserve(n)` 也救不了**:它只加**容量**(提前预留内存),**大小**仍是 0,照样越界。容量 = 预留的空位数,大小 = 实际元素数,只有大小范围内才可下标。
- **对照原生数组**:`int dp[100]; dp[0]=0;` 合法——声明即有 100 格;vector 名字像数组,但格子数必须显式给,这是从数组思维迁到 vector 最容易想当然的一处。
- **238 二次复发(距 45 约一个月)**:`vector<int> answer; answer[0]=1;` 同款炸法——「看过笔记」不等于「长在手上」。下标写 vector 前先问一句「格子谁给的」:要么构造时定长,要么 push_back。
- **42 同型潜伏(2026-09-22,未爆)**:自敲 42 时删了 n==0 判空,`rightmax[n-1]=height[n-1]` 起步——n==0 就是同款越界,靠题面 1≤n 的约束护栏拦住没炸。凡 `v[n-1]` / `v[0]` 起手,先确认 n≥1 有保障;约束拦得住运行时错误,拦不住代码本身长成 UB 形状。
- **68 三进宫(2026-11-01,WA 标本)**:这回是 vector<string>——`vector<string> neww; neww[j]=words[start++];`,误当「下标赋值能像 push_back 那样长出元素」。转写 Python 一秒定位:空 list 上 `neww[j]=x` 响亮 IndexError,C++ 这边无声写未拥有内存。更隐蔽的一层:单词输入 ["a"] 让两个循环都不跑,直接返回空 vector——连 UB 都不经过,纯逻辑层返空(最小反例);同版首句 maxWidth=0 把题面给的行宽参数毁掉,参数是给的、不是让你算的。九病灶全文见 0068 头部。
- **同题第二个雷:DP「无穷大」初值别用 INT_MAX**——`dp[j]+1` 在 dp[j] 尚未更新时 = 2147483647+1,溢出成负数,min 全乱,且是**静默**的溢出 UB。用「够大的具体数」:答案上界+1(45 的答案 ≤ n-1 ≤ 9999,取 10001),或最短路类题的习惯值 `0x3f3f3f3f`(≈1.06e9,自身够大、两个相加也不溢出)。
- **392 反例对照(2026-11-03):pos==size() 这同一格,vector 是 UB,string 有定义**——C++11 起 s[s.size()] 返回那个结尾空字符 '\0'(string「保证的那一格」,151 逐词翻哨兵的物理对应物,自测39),再多越一位才 UB;vector 一格都不给。所以 392 无空 s 守卫版读 s[0]:(s="",t="x") 拿 '\0' 不炸、还靠同轮 j==m(0==0) 侥幸返真;(s="",t="") 才是真死穴——循环不进落 return false,纯逻辑层,守卫救命。兄弟不是父子又一现场:同一下标写法,合同差一格。

## size 与 capacity:扩容、均摊 O(1)、迭代器失效(380 语言点)

```
栈上(vector 对象,~24字节)        堆上(元素)
┌──────────────┐
│ data ────────┼──→ [10][20][30][?]
│ size = 3     │      ↑合法下标 0..2    ↑第4格:capacity 有、size 无,不可访问
│ capacity = 4 │
└──────────────┘
```

- **跟着 push_back 走(GCC 翻倍策略)**:size 0→1→2→3→4→5,capacity 0→1→2→4→4→8。搬迁只发生在跨 2 的幂时,旧内存随之释放——**此刻之前拿到的迭代器/指针/引用全部作废**(380 里没存过迭代器所以无恙)。搬迁总量 1+2+4+…+n/2 ≈ n,摊到 n 次 push_back 每次 O(1),这就是「均摊」。
- **失效规则表**:

| 动作 | 什么作废 |
|---|---|
| push_back 触发扩容 | 全部作废(旧内存已释放) |
| insert / erase 中间位置 | 被动位置之后的作废 |
| unordered_map 插入触发 rehash | 全部迭代器作废 |

- **边遍历边删的正解**:`it = v.erase(it)`(erase 返回「被删位置现在的新元素」),删除分支不再 `++it`;`erase(it)` 后直接 `++` 是经典崩溃。
- **改大小三函数**:resize(n) 改 size(变大补 0/指定值,变小截断);reserve(n) 只保 capacity ≥ n、size 不变(**救不了下标越界**);clear() size 归 0、capacity 保留。pop_back 只 size−1 不缩内存。
- **at() 调试法**:怀疑越界时把 `v[i]` 临时改 `v.at(i)`,越界当场抛 out_of_range,把静默 UB 变显性报错。
- **两家族**:front()/back() 返回**元素**(int);begin()/end() 返回**位置**(迭代器,end() 是哨兵非元素)。`back()` 对空容器同样是 UB。取末元素三种等价:`v.back()`、`*(v.end()-1)`、`v[v.size()-1]`(最后这种空容器时 size()-1 无符号下溢,坑)。

## auto 与 rand()%n(380 语言点)

- **auto = 类型让编译器按右边表达式填**,编译期钉死,不是「万能变量」(之后装别的类型照样编译错)。零运行开销,纯粹省打字——尤其迭代器那种长类型。
- **auto 填出来到底什么类型**(12 问答):看右边。`auto it = tab.rbegin()`,tab 是 `const map<int,string>` → `std::reverse_iterator<map<int,string>::const_iterator>`:最里层是 const_iterator(容器声明成 const,一格整个准看不准改,连 `it->second` 都只读);外裹 reverse_iterator 外壳——里面裹的还是正向迭代器,只是 `++` 被翻译成「往小走」,且 rbegin() 裹的正是 end():方向反过来后,解引用取 base()−1,「尾后一格」恰好落在最后一个元素(最大键)上。这串手写 60 多字符没人受得了;auto 顺带让同一句在 vector 版/map 版通用。
- **rand()%n = 取余造随机下标**:rand() 吐 [0,RAND_MAX] 的伪随机整数,%n 的余数必落 0..n-1(时钟:%12 必落 0..11),恰好是合法下标全体 → 等概率命中每个元素。严格讲 RAND_MAX+1 不被 n 整除时有极微偏差,刷题忽略;工程用 mt19937 + uniform_int_distribution(无偏且可复现)。

## 定长数组初始化与 `memset`（0036）

- **声明时全零**。`int rows[9][9] = {0};` 把第一个 `int` 显式初始化为 `0`，其余元素根据聚合初始化规则也补为 `0`。`int rows[9][9]{};` 的结果相同，`bool seen[9][9]{};` 则全是 `false`。换成 `{1}` 时，只有第一个元素是 `1`，其余仍为 `0`。
- **已有数组按字节清零**。`std::memset(rows, 0, sizeof(rows));` 需要 `<cstring>`。它从数组起始位置开始，把 `sizeof(rows)` 个字节全部写为 `0`。这里 `rows` 是完整数组，`sizeof(rows)` 得到整个数组的字节数。
- **按字节填充的效果**。当 `int` 占 4 字节时，`std::memset(rows, 1, sizeof(rows));` 会把每个 `int` 填成 `0x01010101`。需要让每个 `int` 都等于 `1` 时，逐行按元素赋值即可。[第 36 题题解](../面试经典150题/0036-有效的数独.cpp)

## 位运算基础与优先级（0289）

一个 `int` 的不同二进制位可以互不干扰地存多个小状态（如第 289 题用最低两位 `[新][旧]` 同存两代生死）：

```cpp
board[i][j] & 1     // 按位与：过滤出最低位（旧状态），屏蔽高位新状态
board[r][c] |= 2    // 按位或赋值：把第 1 位（二进制 10）点亮为 1，不动第 0 位
board[r][c] >>= 1   // 右移赋值：整体右移 1 位，挤掉最低位旧状态，新状态落到第 0 位
```

- **按位与 `&`（过滤膜）**：两位都是 `1` 才出 `1`。与 `1 (01)` 做 `&`，高位跟 `0` 相与清零，最低位跟 `1` 相与原样保留；因此 `1 (01)` 和 `3 (11)` 做 `& 1` 结果都是 `1`，不会漏掉已改写的“活→活”格子。
- **按位或 `|` / `|=`（点亮开关）**：只要有一个 `1` 就出 `1`。`a |= b` 是 `a = a | b` 的简写；与 `2 (10)` 做 `|` 只把第 1 位置 `1`，第 0 位与 `0` 相或原样保留。
- **右移 `>>` / `>>=`**：所有二进制位右移，最右边一位丢掉、左边补 `0`（对非负整数等价于整除 2）。`a >>= 1` 是 `a = a >> 1` 的简写。
- **优先级雷区**：`==`、`!=` 的优先级**高于** `&`、`|`、`^`。直接写 `if (x & 1)` 判断非零最安全；若要和具体值比较，必须加括号 `if ((x & 2) == 2)`。[第 289 题题解](../面试经典150题/0289-生命游戏.cpp)

## 字符串按空格拆词：`istringstream` vs 手写攒词（0290）

C++ 的 `string` 没有像 Python `s.split()` 的内置拆分方法，刷题常见两种写法：

### 写法 1（新 / 省事）：`istringstream`（`<sstream>`，力扣免 include）

把字符串包装成一个“假装是 `cin` 的输入流”（名字 `i` + `string` + `stream` = input string stream）：

```cpp
istringstream iss(s);
vector<string> words;
string w;
while (iss >> w) {      // 像 cin >> w 一样，自动跳过空白并每次读出一个单词
    words.push_back(w);
}
```

- **优点**：四行搞定，自动跳过前导/尾随/连续空白字符，不用操心最后一个单词边界。
- **局限**：`>>` 只按空白字符（空格、制表符、换行）分隔；按逗号/斜杠等自定义分隔符需改用 `getline(iss, w, ',')` 或手写。
- **易错点**：拼写顺序是 `istringstream`（先 `string` 后 `stream`），循环用 `while (iss >> w)`。

### 写法 2（旧 / 通用）：手写逐字符攒单词

从左到右扫一遍 `s`，用临时字符串 `w` 攒当前单词：

```cpp
vector<string> words;
string w;
for (char c : s) {
    if (c == ' ') {
        if (!w.empty()) {
            words.push_back(w);
            w.clear();
        }
    } else {
        w.push_back(c);
    }
}
if (!w.empty()) words.push_back(w); // 别漏：最后一个单词后面没有空格
```

- **优点**：完全不依赖流库，把 `' '` 换成 `','` 或 `'/'` 就能直接切分任意单字符分隔串；加上 `!w.empty()` 也能安全跳过连续空格或首尾空格。
- **易错点**：只在遇到空格时提交单词会**漏掉最后一个单词**，必须在循环结束后再补塞一次。[第 290 题题解](../面试经典150题/0290-单词规律.cpp)

## 自测问题(不看上文试试)

1. `arr[2]` 和 `*(arr+2)` 什么关系?
2. `nums.data()` 和 `&nums` 是同一个地址吗?
3. `data()+size()` 指向哪?能解引用吗?
4. 力扣为什么要你把代码包进 `class Solution`?原地修改了数组,为什么还必须 return?
5. `m[x]` 访问一个不存在的键会发生什么?只判断键在不在,该用哪个写法?
6. 为什么 `for(j=0;j<m.size();j++) m[j]` 是死循环?`m.size()` 到底数的是什么?
7. `for (int x : v)` 里改 x,数组会变吗?想写回元素该用哪种声明?什么场景只能退回下标循环?
8. `int dp[n][2]` 在标准 C++ 里合法吗?力扣为什么能过?它真正的风险是什么?大数组的经验法则?
9. `vector<vector<int>> dp(n, vector<int>(2))` 这行怎么读出来?`dp.size()` 和 `dp[0].size()` 各是多少?二维遍历为什么行要用 `auto&`?
10. `vector<int> dp; dp[0] = 0;` 会发生什么?力扣报错里的 stl_vector.h 行号是什么?`reserve(n)` 能救吗,为什么?
11. DP 初始「无穷大」为什么不能写 INT_MAX?两个可用的替代写法是什么?
12. `sort(arr, arr+n)` 的两个参数各是什么?为什么裸数组不用成员函数也能配合 sort/find?
13. vector 和 unordered_map 的迭代器各指向什么?「一个元素」分别是什么?谁能 `it+n`、谁只能 `++`?
14. push_back 触发扩容后,之前保存的迭代器/引用还能用吗?为什么?边遍历边删的正解写法?
15. 只判键存在、判存在+接着改值、确定键存在,分别该用 count/find/operator[] 里的哪个?
16. resize、reserve、clear 分别改的是 size 还是 capacity?reserve 能让下标访问合法吗?
17. nums.back() 和 nums.end() 差在哪?用迭代器写出「最后一个元素」。
18. rand()%n 为什么恰好落在合法下标范围?它轻微不均匀的根源是什么?
19. unordered_map 的列表初始化怎么写?`val[s[i]]` 吃到表外字符会发生什么——和 169 的 MLE 炸法差在哪?
20. size() 是 vector 独有的吗?string 取长度有哪两个写法、为什么有两个名字?空串 `s.size()-1` 会怎样?
21. 13 的值表用 unordered_map、12 的面额表用数组,选型差在哪三个词上?12 若改用 map,循环怎么写、为什么 rbegin() 打头的是 1000?unordered_map 版面额表会输出什么样的错串?
22. `it->first` 展开是哪两步?`.` 和 `->` 按什么分工?为什么 vector<int> 的迭代器从不写 `->` 而 map 的迭代器高频写?经迭代器为什么改不了 `it->first`?
23. `auto it = tab.rbegin()`(tab 是 `const map<int,string>`)填出的完整类型是什么?最里层为什么是 const 版?reverse_iterator 里裹着谁、rbegin() 裹的是哪个位置——为什么解引用恰好拿到最大键?
24. map 的初始化列表乱着写,正向遍历是什么序、靠什么定序?想让 begin() 直接最大键打头,除了 rbegin/rend 还有什么办法?unordered_map 的遍历序和插入序什么关系?
25. `*m.begin()`、`m.begin()->first`、`m.begin()->second` 各是什么?map 排序为什么只看键不看值——说出两个理由?为什么经迭代器改 `it->second` 不会乱树序?
26. `'IV'` 是什么类型、值多少?塞进 char 变成什么、为什么编译器只警告不报错?12 自敲版恰好哪类输入侥幸全对——为什么恰好是它们?
27. `else l++; c++;` 的第二行什么时候执行?58 里它为什么恰好无害——哪两条控制流路径替它兜了底?教训一句话?
28. `s.erase(pos)` 只给一个参数删的是哪段?想删下标区间 [i,j) 两参数该怎么写?`s.substr(pos)` 一个参数取的是哪段?
29. `s.erase(pos, s.size())` 第二参数超了会发生什么——为什么恰好无害?把「删到尾」说准的一参数写法是什么?
30. 「跳过 [i, i+len) 取剩余部分」用 substr 怎么拼出来?erase 与 substr 的视角差别一句话?
31. 逐词翻的收尾为什么敢写 `i <= n`?哨兵位置什么时候能走到、什么时候不能读——用短路写法说准确。
32. 151 压实空格的判据为什么和 `s[slow-1]` 比?换成 `s[fast-1]` 本题恰好等价,靠的是什么巧合?
33. substr 的 pos 和 len,哪个越界会抛异常、哪个只是被钳制?这个「宽容度不对称」和 erase 的二参钳制是不是同一条规矩?
34. 151 压实收尾处 `resize(slow)` 和 `erase(slow)` 为什么恰好等价?砍短之后 capacity 变吗、废字符去哪了?resize 和 reserve 谁动 size、谁动 capacity?
35. `char c = s.pop_back();` 错在哪?「取走最后一个字符」用哪两步写?库里哪道题是活例?
36. 空串上调 pop_back() 会发生什么?对照 substr 的 pos 越界抛异常——标准库「谁检查、谁默认你保证」的规律是什么?
37. string 和 vector<char> 哪些动作共有、哪些是 string 独有?心智模型里的 ≈ 靠什么成立(合同还是继承)?互相赋值会怎样?
38. `"abc"` 的类型是什么?`auto s = "abc";` 得到什么?vector<char> 能从 "abc" 构造吗、string 为什么能?
39. string 结尾保证的那一格是什么、谁在依赖它?151 逐词翻的哨兵 i==n 的物理对应物是哪格?
40. 151 收尾的 `slow--` 和 `resize(slow)` 各负责什么?为什么有 resize 也替代不了 slow--——多留的那格空格在哪一格?同一个决策还能后置成什么写法、为什么删不掉?
41. reverse 的参数为什么不能写 `s[start]`?元素和位置差的那一步是什么运算?为什么说算法只认迭代器是「位置的统一货币」?
42. std::reverse 区间 [first,last) 左闭右开,手写 `myReverse(s,l,r)` 是闭区间——151 的 `reverse(begin+start, begin+i)` 换手写版该怎么调?漏了 −1 会破坏什么?
43. 比较单个字符,引号用哪个?`s[i] != " "` 编译器报什么——两边各是什么类型?和 'IV' 行是什么镜像关系?
44. `vector<string> rows(min(numRows,n));` 一行里两副括号各在声明什么?`min(numRows,n)` 归哪副括号管、在什么期求值?
45. `vector<int>` 和 `vector<string>` 是同一个类型吗?靠什么机制成为不同类型?尖括号里能写 `10` 吗——哪个模板反而收数字?
46. string 的全名是什么?它和 `vector<int>` 在「由模具浇出来」这件事上是什么关系?
47. `for (int c : s)` 装 string 为什么合法且结果必对?`rows[row] += c` 挑中哪个重载、经了几次转换?同族哪个变体开始无声丢值?
48. 按值拼桶 `for (string r : rows)` 白付的是什么税?绑 const auto& 省在哪——哪个词保证「只读」?
49. isalnum/tolower 的参数类型是什么、对值域有什么要求?哪种输入会 UB,125 为什么恰好安全?稳妥写法是什么?
50. tolower 对 '5' 返回什么?为什么两侧统一 tolower 不用先 isalpha 分支?它的返回类型是什么,接回 char 有没有损?
51. is* 判别系和 to* 变换系各干什么、各举两个成员?isalnum 的返回值为什么不能写 ==1、只能 if 当真假用?tolower('5') 返回什么?手写 tolower 的等价式子是什么?
52. `int r=s.size()-1` 在空串时经历哪两步、主流平台结果是什么?125 自敲版为什么没爆(两层兜底)?`s.size()-1` 真正会炸的用法是什么形态、举一例?
53. 空串上读 s[0] 拿到什么、哪条标准给的?vector 空表同位 v[0] 是什么下场?392 无空 s 守卫版 (空,"x") 与 (空,空) 各是怎么个活法/死法——哪个靠特权位侥幸、哪个纯逻辑层必爆、守卫救的是哪个?
54. `for` 条件位的 `i<n,c<=0` 实际判的是哪个?左条件去哪了?答案不存在时这个循环怎么个死法——内层为什么不越界、外层为什么不停?逗号在 for 头的正业是哪两个位置?
55. lower_bound 和 upper_bound 差在哪一字?判据带 >= 配哪个、带 > 配哪个?找不到时返回什么、换算成下标是多少?
56. cnt[s[r]] 为什么合法?等价于哪个写法?进来一个 'a' 是给哪号格子 +1?想用 cout 看字符编码为什么要强转?
57. 30 解二上界写 `i <= s.size()-total`,total>n 时死在哪一步(i=n 靠什么合同活、i=n+1 靠什么合同死)?加法式 `i+total<=n` 为什么把无解写成边界条件?(指回 size_t 行)
58. 30 线内边界写 `j<n` 不判 `j+L<=n` 为什么全池未爆?substr 的两副合同(len 钳尾/pos 抛)各兜什么、各不兜什么?「钳位兜底」和「算法正确」差在哪?
59. 30 解一的四个哈希动作 `quota[w]++` / `quota.count(c)` / `cnt[c]--` / `cnt.clear()` 各在什么岗位?哪个带插入副作用、为什么那里敢用?clear 与逐键 erase 的差别?
60. substr 的三副参数各取哪段?两副合同(len 钳尾/pos 抛)各管哪个参数?30 解一为什么总开销是 O(n·L)——「取货的代价记在什么上」?
61. `int rows[9][9] = {0};` 实际有几个元素为 `0`？换成 `{1}` 后有几个元素为 `1`？`memset` 的第三个参数以什么为单位？
62. 第 48 题逐行调用 `std::reverse` 时，`auto row` 和 `auto& row` 分别让 `reverse` 修改哪一份数据？如果漏写 `&`，整个函数结束后矩阵处于哪一步？
63. 第 289 题原地两位编码 `[新][旧]` 中，`& 1`、`|= 2`、`>>= 1` 各自对第 0 位和第 1 位做了什么？为什么判旧活邻居不能写 `board[i][j] == 1`？`v & 2 == 2` 为什么错？
64. `unordered_map::count(k)` 返回什么值？如果哈希表里还没存键 `k`，访问 `m[k]` 会给 `int`、`char`、`string` 各自填入什么默认值？为什么 `count(m[k])` 错了两件事？
65. 用 `istringstream` 按空格拆词的四行骨架怎么写？如果改用手写逐字符攒单词，循环外为什么要多补一行 `if (!w.empty()) words.push_back(w);`？
66. 已有 `mp["aet"] = {"eat", "tea"}`。遍历到这一项时，`p.first`、`p.second`、`p.second[0]` 各是什么？换成 `find` 返回的迭代器怎样取值？
67. 把 `auto p` 改成 `const auto& p` 省了哪次复制？为什么 `ans.push_back(p.first)` 和 `ans.push_back().push_back(s)` 都不行？
68. 在 0001 中，表里已有 `{3:0, 2:1}`，当前值是 4，目标和为 6。查到 2 后读 `mp[4]` 会返回什么，又会怎样改变表？换成 `find` 怎样取出正确下标？
69. 依次读到 4、7、4，每次插入前 `seen.count(x)` 分别是多少？如果把查询移到插入后呢？
70. 同样是查 4，为什么快乐数用集合就够了，两数之和还要记录下标？如果想按升序输出每个数和出现次数，选哪种容器？
71. 同样用值查下标，0001 和 0219 分别查哪个键？对 `[1, 0, 1, 1]` 和 `k = 1`，如果下标 2 处没有更新记录，会漏掉哪一对？为什么这里可以省掉 `abs`？
72. 对 `[5, 5, 6, 7]`，为什么 0219 要保留两个 5，而 0128 遍历一个 5 就够了？只从起点查找时，遍历原数组和集合分别要判断几次 `while` 条件？
73. 集合只有 5，`c = 5`、`len = 1`。执行一次 `s.count(c + len++)` 后，返回值和 `len` 各是多少？把自增移进循环体后呢？
74. 集合里连续插入两次 5，映射里只写过 `mp[5] = 100`。`s.size()`、`s.count(5)`、`mp.count(5)`、`mp.count(100)` 和 `mp[5]` 分别是多少？
75. 不写显式循环，怎样把 `nums` 中所有整数放进一个哈希集合？`end()` 能解引用吗？若数组为空会发生什么？再转回 `vector` 能恢复原数组吗？
76. 给 `vector<int>` 和 `unordered_set<int>` 分别写 `int x`、`int& x`、`const int& x` 三种循环，哪些能编译？哪些能改原元素？遍历长字符串时为什么常用 `const auto&`？
77. 对 `[9, 3, 2, 3, 1, 10]`，如果集合先读到 2，如何判断它是不是起点？一共查了几次前一个数、几次后继？其中有几次后继查询失败？
78. `for (auto& w : words)` 的 & 免掉的是哪层拷贝?哪层免不了——`need[w]` 为什么照拷?只读不写时更精确的声明是哪个、多保证了一件什么事?去掉 & 每轮白付什么,词长超过 15 还多一笔什么?想改原元素时 & 从省钱升级成什么?
79. 对 `[[2, 3], [1, 5], [1, 3]]` 使用默认的 `sort`，结果是什么？比较哪两行时才需要看终点？
80. 定义一个字符栈，压入 `(` 和 `[`，怎样取出并删除 `[`？为什么不能用 `char c = st.pop();`？
81. 用数组模拟栈，`top` 从 −1 开始。压入三次再弹出一次后，栈顶下标和元素个数分别是多少？为什么 `empty(a)` 不能替代 `top == -1`？
82. 依次加入 1、2、3，`stack` 和 `queue` 下次会分别删除谁？怎样只用 `deque` 实现这两种顺序？
83. 在 ASCII 环境下，`char c = '1';` 后分别输出 `c`、`static_cast<int>(c)` 和 `c - '0'`，结果和类型各是什么？
84. 从 `[1, 2, 3, 4, 5]` 连续删除下标 0、1，为什么留下 `[2, 4, 5]`？若要删除原来的 1 和 2，怎样一次删除一个区间？
85. `empty()`、`clear()`、`erase()` 分别会不会修改容器？`string`、`vector` 和 `stack` 中，哪些可以无参调用 `erase()`？
86. 把 `stack<int> values;` 从类里移进构造函数体，为什么 `push()` 就找不到它了？留在类里时，构造函数体为空，谁负责初始化这个栈？
87. 0155 把两个栈都弹空后再压入 7。刚执行完 `s.push(7)`，哪些栈能调用 `top()`？为什么只检查 `s.empty()` 不够？
