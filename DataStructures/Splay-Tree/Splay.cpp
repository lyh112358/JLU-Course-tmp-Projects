#include <iostream>
#include <cstring>
#include <cstdio>
#include <string>
using namespace std;

const int inf = 2147483647; // 定义无穷大常量
int n, m, id, rt;           // n:初始序列长度, m:操作次数, id:节点计数器, rt:根节点编号

// 快速读入整数的函数
inline int read()
{
    int s = 0, w = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9')
    {
        if (ch == '-')
            w = -1;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9')
    {
        s = (s << 1) + (s << 3) + (ch ^ 48); // 等价于s = s*10 + (ch-'0')
        ch = getchar();
    }
    return s * w;
}

char opt[20]; // 存储操作类型的字符串

// Splay树的节点结构
struct node
{
    int ch[2], val, sum, rev;     // ch[0/1]:左右子节点, val:节点值, sum:区间和, rev:翻转标记
    int tag, fa, ls, ms, rs, siz; // tag:区间修改标记, fa:父节点, ls:最大前缀和, ms:最大子段和, rs:最大后缀和, siz:子树大小
} tr[500010];                     // 节点数组

// 交换两个整数的值
inline void swap(int &x, int &y) { x ^= y ^= x ^= y; }

// 从子节点更新父节点的信息
inline void pushup(int x)
{
    int lc = tr[x].ch[0], rc = tr[x].ch[1];
    tr[x].sum = tr[x].val + tr[lc].sum + tr[rc].sum; // 更新区间和
    tr[x].siz = tr[lc].siz + tr[rc].siz + 1;         // 更新子树大小

    // 更新最大前缀和: 左子树的最大前缀和 或 左子树总和+当前节点值+右子树最大前缀和
    tr[x].ls = max(tr[lc].ls, tr[lc].sum + tr[x].val + tr[rc].ls);

    // 更新最大后缀和: 右子树的最大后缀和 或 右子树总和+当前节点值+左子树最大后缀和
    tr[x].rs = max(tr[rc].rs, tr[lc].rs + tr[rc].sum + tr[x].val);

    // 更新最大子段和: 左子树的最大子段和 或 右子树的最大子段和 或 左子树后缀+当前节点值+右子树前缀
    tr[x].ms = max(tr[lc].ms, max(tr[rc].ms, tr[lc].rs + tr[x].val + tr[rc].ls));
}

// 将标记下传到子节点
inline void pushdown(int x)
{
    int lc = tr[x].ch[0], rc = tr[x].ch[1];

    // 处理区间修改标记
    if (tr[x].tag != -inf)
    {
        int p = tr[x].tag;
        if (lc) // 更新左子树
        {
            tr[lc].val = tr[lc].tag = p;
            tr[lc].sum = p * tr[lc].siz;
            if (p >= 0) // 如果修改值非负，最大前缀/后缀/子段和都等于总和
                tr[lc].ls = tr[lc].rs = tr[lc].ms = tr[lc].sum;
            else // 否则最大前缀/后缀和为0，最大子段和为单个最小值
                tr[lc].ls = tr[lc].rs = 0, tr[lc].ms = p;
        }
        if (rc) // 更新右子树
        {
            tr[rc].val = tr[rc].tag = p;
            tr[rc].sum = p * tr[rc].siz;
            if (p >= 0)
                tr[rc].ls = tr[rc].rs = tr[rc].ms = tr[rc].sum;
            else
                tr[rc].ls = tr[rc].rs = 0, tr[rc].ms = p;
        }
        tr[x].tag = -inf, tr[x].rev = 0; // 清除当前节点标记
    }

    // 处理翻转标记
    if (tr[x].rev)
    {
        tr[x].rev = 0;
        tr[lc].rev ^= 1; // 传递翻转标记给子节点
        tr[rc].rev ^= 1;

        // 交换左右子树的前缀和后缀和
        swap(tr[lc].ls, tr[lc].rs);
        swap(tr[rc].ls, tr[rc].rs);

        // 交换左右子树
        swap(tr[lc].ch[0], tr[lc].ch[1]);
        swap(tr[rc].ch[0], tr[rc].ch[1]);
    }
}

// 旋转操作：将节点x向上旋转一层
inline void rotate(int x)
{
    int y = tr[x].fa, z = tr[y].fa, k = tr[y].ch[1] == x;

    // 更新祖父节点的子节点信息
    tr[z].ch[tr[z].ch[1] == y] = x;
    tr[x].fa = z;

    // 更新子树关系
    tr[y].ch[k] = tr[x].ch[k ^ 1];
    tr[tr[x].ch[k ^ 1]].fa = y;
    tr[x].ch[k ^ 1] = y;
    tr[y].fa = x;

    // 更新节点信息
    pushup(y);
    pushup(x);
}

// Splay操作：将节点x旋转到目标节点g的子节点位置
inline void splay(int x, int g)
{
    while (tr[x].fa != g)
    {
        int y = tr[x].fa, z = tr[y].fa;
        if (z != g)
            (tr[y].ch[0] == x) ^ (tr[z].ch[0] == y) ? rotate(x) : rotate(y);
        rotate(x);
    }
    if (!g) // 如果目标是根节点的父节点(即空节点)，则更新根节点为x
        rt = x;
}

// 查询第k小的节点编号
inline int Kth(int x)
{
    int u = rt;
    if (!x)
        return 0;
    while (u)
    {
        pushdown(u); // 下传标记
        int y = tr[u].ch[0];
        if (tr[y].siz >= x)
            u = y;
        else
        {
            x -= tr[y].siz + 1;
            if (!x)
                return u;
            u = tr[u].ch[1];
        }
    }
    return 0;
}

// 在位置x后插入值为val的节点
inline void Ins(int x, int val)
{
    int F = Kth(x); // 找到位置x的前驱节点
    splay(F, 0);    // 将前驱节点旋转到根

    int p = ++id; // 创建新节点
    tr[p].siz = 1;
    tr[p].val = tr[p].sum = val;
    tr[p].ms = val;
    tr[p].rev = 0;
    tr[p].tag = -inf;
    tr[p].fa = F;

    if (val >= 0)
        tr[p].ls = tr[p].rs = val;

    if (F) // 插入为前驱节点的右子节点
    {
        tr[p].ch[1] = tr[F].ch[1];
        tr[tr[F].ch[1]].fa = p;
        tr[F].ch[1] = p;
        pushup(p);
        pushup(F);
    }

    splay(p, 0); // 将新节点旋转到根
}

// 翻转区间[x,y]
inline void change(int x, int y)
{
    int L = Kth(x), R = Kth(y + 2); // 找到区间左右端点的前驱和后继
    splay(L, 0);
    splay(R, L);

    int g = tr[R].ch[0];   // 区间对应的子树
    if (tr[g].tag == -inf) // 如果没有区间修改标记
    {
        tr[g].rev ^= 1;                 // 翻转标记取反
        swap(tr[g].ls, tr[g].rs);       // 交换前缀和后缀
        swap(tr[g].ch[0], tr[g].ch[1]); // 交换左右子树
    }
    pushup(R);
    pushup(L);
}

// 查询区间[x,y]的和
inline int Get(int x, int y)
{
    int L = Kth(x), R = Kth(y + 2); // 找到区间左右端点的前驱和后继
    splay(L, 0);
    splay(R, L);
    return tr[tr[R].ch[0]].sum; // 返回区间和
}

// 删除区间[x,y]
inline void Del(int x, int y)
{
    int L = Kth(x), R = Kth(y + 2); // 找到区间左右端点的前驱和后继
    splay(L, 0);
    splay(R, L);
    tr[R].ch[0] = 0; // 删除区间对应的子树
    pushup(R);
    pushup(L);
}

// 将区间[x,y]的值统一修改为z
inline void Make(int x, int y, int z)
{
    int L = Kth(x), R = Kth(y + 2); // 找到区间左右端点的前驱和后继
    splay(L, 0);
    splay(R, L);

    int g = tr[R].ch[0]; // 区间对应的子树
    tr[g].val = z;
    tr[g].tag = z;
    tr[g].sum = tr[g].siz * z;

    if (z >= 0) // 更新最大子段和信息
        tr[g].ls = tr[g].rs = tr[g].ms = tr[g].sum;
    else
        tr[g].ls = tr[g].rs = 0, tr[g].ms = z;

    pushup(R);
    pushup(L);
}

// 查询位置x的值
inline int Get_pos(int x)
{
    return tr[Kth(x + 1)].val; // 找到第x+1小的节点的值
}

int main()
{
    tr[0].ms = -99999999; // 初始化空节点的最大子段和为极小值

    n = read(), m = read(); // 读入初始序列长度和操作次数

    Ins(0, -99999999); // 插入虚拟头节点

    // 插入初始序列
    for (int i = 1, x; i <= n; ++i)
    {
        scanf("%d", &x);
        Ins(i, x);
    }

    Ins(n + 1, -99999999); // 插入虚拟尾节点

    int x, y, l, r, tot;
    while (m--) // 处理操作
    {
        cin >> opt;
        if (opt[0] == 'I') // 插入操作
        {
            x = read(), tot = read();
            for (int i = 1; i <= tot; ++i)
            {
                x++;
                y = read();
                Ins(x, y);
            }
        }
        else if (opt[0] == 'R') // 翻转操作
        {
            l = read(), r = read();
            r = l + r - 1;
            change(l, r);
        }
        else if (opt[0] == 'G') // 查询操作
        {
            if (strlen(opt) > 4) // 区间和查询
            {
                l = read(), r = read();
                r = l + r - 1;
                if (r < l)
                {
                    printf("0\n");
                    continue;
                }
                else
                    printf("%d\n", Get(l, r));
            }
            else // 单点查询
            {
                x = read();
                printf("%d\n", Get_pos(x));
            }
        }
        else if (opt[0] == 'D') // 删除操作
        {
            l = read(), r = read();
            r = l + r - 1;
            Del(l, r);
        }
        else if (opt[0] == 'M') // 修改或最大子段和查询
        {
            if (opt[2] == 'K') // 区间修改操作
            {
                l = read(), r = read(), x = read();
                r = l + r - 1;
                Make(l, r, x);
                continue;
            }
            else // 最大子段和查询
            {
                l = read(), r = read();
                r = l + r - 1;
                int L = Kth(l), R = Kth(r + 2);
                splay(L, 0);
                splay(R, L);
                cout << tr[tr[R].ch[0]].ms << endl;
            }
        }
    }
    return 0;
} /*维护一个数列,共 7 种操作:
 I. INSERT x n a1 a2 .. an 在第 x 个数后插入 n 个数分别为 a 1 …a n。
 II. DELETE x n 删除第 x 个数开始的 n 个数。
 III. REVERSE x n 翻转第 x 个数开始的 n 个数的区间。
 IV. MAKE-SAME x n t 将第 x 个数开始的 n 个数统一改为 t。
 V. GET-SUM x n 输出第 x 个数开始的 n 个数的和。
 VI. GET x 输出第 x 个数的值。
 VII. MAX-SUM x n 输出第 x 个数开始的 n 个数的最大连续子序列和。
 输入格式
 第一行为 N，M，N 表示初始序列中数的个数，M 表示操作的个数。
 第二行为 N 个数 A 1…A n,表示初始序列。
 第三行到第 M+2行，每行一个操作。
 输出格式
 输出每个GET-SUM，GET，MAX-SUM操作的结果。*/