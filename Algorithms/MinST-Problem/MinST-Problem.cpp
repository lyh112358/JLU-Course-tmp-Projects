#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
struct xl
{ // 定义边结构体，a和b表示两个枢纽，dj表示施工时间
    int a;
    int b;
    int dj;
};
int find(int x, int f[])
{ // 并查集的查找函数，带路径压缩优化
    if (x != f[x])
        f[x] = find(f[x], f);
    return f[x];
}
void hb(int f[], int x, int y, vector<int> &z)
{                                         // 并查集的合并函数，按秩合并优化
    int fx = find(x, f), fy = find(y, f); // 找到两个节点的根节点
    if (z[fx] > z[fy])
    {
        f[fy] = fx;
    } // 按秩合并，秩小的合并到秩大的
    else if (z[fx] < z[fy])
    {
        f[fx] = fy;
    }
    else if (z[fx] == z[fy])
    {
        f[fy] = fx;
        z[fx]++;
    } // 秩相同时合并并增加秩
}
int main(void)
{
    int r = 0; // 存储最终结果（最小施工天数）
    int n, m;
    scanf("%d %d", &n, &m);
    vector<xl> x(m);    // 存储所有候选隧道
    int g[n + 1];       // 并查集的父节点数组
    vector<int> z;      // 并查集的秩数组
    z.resize(n + 1, 1); // 初始化秩数组，初始值为1
    for (int i = 0; i < m; i++)
    {
        scanf("%d %d %d", &x[i].a, &x[i].b, &x[i].dj);
    }
    for (int i = 1; i <= n; i++)
    {
        g[i] = i;
    } // 初始化并查集，每个节点自成一集合
    sort(x.begin(), x.end(), [](const xl &a, const xl &b)
         { return a.dj < b.dj; }); // 按施工时间升序排序
    int i = 0;                     // 当前处理的边索引
    while (find(1, g) != find(n, g))
    {                               // 当1号枢纽和n号枢纽未连通时继续
        int a = x[i].a, b = x[i].b; // 当前边的两个枢纽
        if (find(a, g) != find(b, g))
        {                   // 如果两个枢纽未连通
            r = x[i].dj;    // 更新当前最大施工时间
            hb(g, a, b, z); // 合并两个枢纽
        } // 任何路径的边数最多为n-1（例如一条链式路径），而公司数量是n。?公司数量始终足够覆盖路径所需的隧道数量。故无需考虑
        i++; // 处理下一条边
    }
    printf("%d", r);
    return 0;
} /*长春市有n个交通枢纽，计划在1号枢纽到n号枢纽之间修建一条轻轨。轻轨由多段隧道组成，候选隧道有m段。
 每段候选隧道只能由一个公司施工，施工天数对各家公司一致。有n家施工公司，每家公司同时最多只能修建一条候选隧道。
 所有公司可以同时开始施工。请评估：修建这条轻轨最少要多少天。。
 输入格式:
 第1行，两个整数n和m，用空格分隔，分别表示交通枢纽的数量和候选隧道的数量，1 ≤ n ≤ 100000，1 ≤ m ≤ 200000。
 第2行到第m+1行，每行三个整数a、b、c，用空格分隔，表示枢纽a和枢纽b之间可以修建一条双向隧道，
 施工时间为c天，1 ≤ a, b ≤ n，1 ≤ c ≤ 1000000。
 输出格式:
 输出一行，包含一个整数，表示最少施工天数。
 输入样例:
 在这里给出一组输入。例如：
 6 6
 1 2 4
 2 3 4
 3 6 7
 1 4 2
 4 5 5
 5 6 6
 输出样例:
 在这里给出相应的输出。例如：
 6*/