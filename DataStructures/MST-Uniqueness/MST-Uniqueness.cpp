#include <bits/stdc++.h>
using namespace std;
struct bian // 表示一条边的两个端点及其权重
{
    int a;
    int b;
    int qz; // 权重
    bian(int x, int y, int z) : a(x), b(y), qz(z) {}
};
int find(int x, vector<int> f) // 寻找根节点
{
    while (x != f[x])
    {
        x = f[x];
    }
    return x;
}
void hb(int x, int y, vector<int> &f) // 合并根节点
{
    if (find(x, f) == find(y, f))
    {
        return;
    }
    else
    {
        f[find(x, f)] = find(y, f);
    }
}
int zdq(int p, int q, int n, vector<vector<pair<int, int>>> &lj) // 寻找p到q路径上的一条边的最大权重
//(如果存在另一条边 (p,q) 的权重等于原路径的边的最大权重，则：移除原路径中权重最大的边（断开环路）,加入新边 (u,v)，仍保持连通性且总权重不变)
{
    queue<pair<int, int>> qu; // 储存暂时的目标点及权值
    vector<int> yg(n + 1, 0); // 进行访问后标记
    qu.emplace(p, 0);
    while (!qu.empty())
    {
        auto [tmp, mqz] = qu.front(); // mqz为当前最大权值
        qu.pop();
        if (tmp == q)
        {
            return mqz;
        }
        for (const auto &[l, qz] : lj[tmp]) // 更新最大权值
        {
            if (yg[l] != 1)
            {
                yg[l] = 1;
                qu.emplace(l, max(qz, mqz));
            }
        }
    }
    return 0;
}
int main(void)
{
    int n, m, r = 0;
    int bo = 1; // 表示最小生成树是否唯一，1表示唯一，0表示不唯一
    cin >> n >> m;
    vector<bian> bi;
    unordered_set<int> dd; // 记录边中出现过的端点
    for (int i = 0; i < m; i++)
    {
        int a, b, c;
        cin >> a >> b >> c;
        bian tmp = bian(a, b, c);
        bi.push_back(tmp);
    }
    vector<int> f(n + 1);
    for (int i = 1; i <= n; i++)
    {
        f[i] = i;
    }
    sort(bi.begin(), bi.end(), [](const bian &a, const bian &b)
         { return a.qz < b.qz; });
    unordered_set<int> jlqz;            // 记录用过的权值
    vector<bian> jlb;                   // 记录用过的边
    for (int i = 0; i < bi.size(); i++) // Kruskal算法构建连通集
    {
        int a = bi[i].a, b = bi[i].b;
        if (find(a, f) != find(b, f))
        {
            hb(a, b, f);
            r += bi[i].qz;
            jlqz.insert(bi[i].qz);
            jlb.push_back(bi[i]);
        }
    }
    unordered_set<int> gjd; // 存储各个连通集的根节点
    for (int i = 1; i <= n; i++)
    {
        int g = find(i, f);
        gjd.insert(g);
    }
    int ltj = gjd.size(); // 连通集个数
    if (ltj > 1)          // 最小生成树不存在
    {
        cout << "No MST" << "\n"
             << ltj;
    }
    else if (ltj == 1) // 存在
    {
        cout << r << "\n";
        vector<vector<pair<int, int>>> lj(n + 1); // 用于储存邻接表
        for (const auto &j : jlb)
        {
            int a = j.a, b = j.b;
            lj[a].emplace_back(b, j.qz);
            lj[b].emplace_back(a, j.qz);
        }
        for (const auto &b : bi)
        {
            int ygb = 0; // 用于标记边是否用过（是否在jlb中）
            for (const auto &jl : jlb)
            {
                if ((jl.a == b.a && jl.b == b.b) || (jl.b == b.a && jl.a == b.b))
                {
                    ygb = 1;
                    break;
                }
            }
            if (ygb == 1) // 跳过用过的边
            {
                continue;
            }
            if (zdq(b.a, b.b, n, lj) == b.qz) // 判断是否存在另一条边的权重等于原路径的边的最大权重
            {
                bo = 0;
                break;
            }
        }
        if (bo == 1)
        {
            cout << "Yes";
        }
        else if (bo == 0)
        {
            cout << "No";
        }
    }
    return 0;
} /*给定一个带权无向图，如果是连通图，则至少存在一棵最小生成树，有时最小生成树并不唯一。本题就要求你计算最小生成树的总权重，并且判断其是否唯一。
 输入格式：
 首先第一行给出两个整数：无向图中顶点数 N（≤500）和边数 M。随后 M 行，每行给出一条边的两个端点和权重，格式为“顶点1 顶点2 权重”，
 其中顶点从 1 到N 编号，权重为正整数。题目保证最小生成树的总权重不会超过2的30次方。
 输出格式：
 如果存在最小生成树，首先在第一行输出其总权重，第二行输出“Yes”，如果此树唯一，否则输出“No”。
 如果树不存在，则首先在第一行输出“No MST”，第二行输出图的连通集个数。*/