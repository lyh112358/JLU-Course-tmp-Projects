#include <bits/stdc++.h>
using namespace std;
int main(void) // Bellman-Ford算法省内存版（减少动态分配的开销；避免了指针的存储；未使用链表结构，减少了每个边的内存占用）
{
    int n;
    cin >> n;
    int a, b;
    vector<int> a1;
    vector<int> b1;
    vector<vector<pair<int, int>>> ljb(100005); // 用数组实现邻接表
    while (cin >> a >> b)
    {
        a1.push_back(a);
        b1.push_back(b);
    }
    for (int i = 0; i < a1.size() - 1; i++)
    {
        ljb[a1[i]].push_back({b1[i], 2});
        ljb[b1[i]].push_back({a1[i], 3});
    }
    vector<int> jl(100005, 999999); // 储存距离
    jl[a1[a1.size() - 1]] = 0;
    for (int i = 1; i < n; i++)
    {
        int bo = 0; // 判断是否进行了收敛
        for (int j = 1; j <= n; j++)
        {
            for (auto &l : ljb[j])
            {
                int h = l.first;
                int q = l.second;
                if (jl[h] > jl[j] + q)
                {
                    jl[h] = jl[j] + q;
                    bo = 1;
                }
            }
        }
        if (bo == 0)
        {
            break;
        }
    }
    cout << jl[b1[b1.size() - 1]];
    return 0;
} /*二叉树结点间的一种加权距离定义为：上行方向的边数×3 +下行方向的边数×2 。上行方向是指由结点向根的方向，下行方向是指与由根向叶结点方向。
 给定一棵二叉树T及两个结点u和v，试求u到v的加权距离。
 输入格式:
 第1行，1个整数N，表示二叉树的结点数，(1≤N≤100000)。
 随后若干行，每行两个整数a和b，用空格分隔，表示结点a到结点b有一条边，a、b是结点的编号，1≤a、b≤N；根结点编号为1，边从根向叶结点方向。
 最后1行，两个整数u和v，用空格分隔，表示所查询的两个结点的编号，1≤u、v≤N。
 输出格式:
 1行,1个整数，表示查询的加权距离。*/