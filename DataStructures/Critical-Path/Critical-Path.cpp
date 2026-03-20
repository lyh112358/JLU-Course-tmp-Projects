#include <bits/stdc++.h>
using namespace std;
struct jd
{
    int yb; // 原编号
    int ph; // 排序后的编号
    int qz; // 权重
    jd *qj; // 后节点
    jd(int y, int p, int q) : yb(y), ph(p), qz(q), qj(nullptr) {}
};
void cr(int u, int v, int q, vector<jd *> &dd)
{
    jd *tmp = new jd(v, 0, q);
    tmp->qj = dd[u]->qj;
    dd[u]->qj = tmp;
}
int main(void)
{
    int n, m;
    cin >> n >> m;
    vector<jd *> dd;
    for (int i = 0; i < n; i++)
    {
        jd *tmp = new jd(i, -1, 0);
        dd.push_back(tmp);
    }
    for (int i = 0; i < m; i++)
    {
        int u, v, q;
        cin >> u >> v >> q;
        cr(u, v, q, dd);
    }
    vector<int> rd(n, 0); // 记录入度
    for (int i = 0; i < n; i++)
    {
        for (auto p = dd[i]->qj; p; p = p->qj)
        {
            rd[p->yb]++;
        }
    }
    queue<jd *> qu;
    int k = 1; // 为排序后的节点赋予编号
    for (int i = 0; i < n; i++)
    {
        if (rd[i] == 0)
        {
            qu.push(dd[i]);
        }
    }
    vector<int> pd; // 记录拓扑排序结果以判断是否存在环使得无法进行关键路径分析(另一种判断方法)
    while (!qu.empty())
    {
        jd *tmp = qu.front();
        tmp->ph = k;
        k++;
        qu.pop();
        pd.push_back(tmp->yb);
        for (auto p = tmp->qj; p; p = p->qj)
        {
            int j = p->yb;
            rd[j]--;
            if (rd[j] == 0)
            {
                qu.push(dd[j]);
            }
        }
    }
    if (pd.size() != n)
    {
        cout << "关键路径分析结果为 0";
        return 0;
    }
    vector<jd *> sx(n + 1); // 排序后按顺序储存的节点
    for (int i = 0; i < n; i++)
    {
        int t = dd[i]->ph;
        sx[t] = dd[i];
    }
    vector<int> ve(n + 1, 0);
    int ve_max = 0;
    for (int i = 1; i <= n - 1; i++) // 计算每个节点最早开始时间（前置任务都完成的最早时间）
    {
        for (auto p = sx[i]->qj; p; p = p->qj)
        {
            int w = p->qz;
            int b = dd[p->yb]->ph;
            if (ve[i] + w > ve[b]) // 有任务需要更长时间
            {
                ve[b] = ve[i] + w;
                if (ve[b] > ve_max) // 所有任务全部完成的最早时间
                {
                    ve_max = ve[b];
                }
            }
        }
    }
    vector<int> vl(n + 1, ve_max);
    for (int i = n; i >= 1; i--) // 逆推最迟发生时间（后置任务都完成的最晚时间）
    {
        for (auto p = sx[i]->qj; p; p = p->qj)
        {
            int w = p->qz;
            int b = dd[p->yb]->ph;
            if (vl[b] - w < vl[i])
            {
                vl[i] = vl[b] - w;
            }
        }
    }
    vector<pair<int, int>> re;   // 存储关键路径节点结果
    for (int i = 1; i <= n; i++) // 遍历拓扑排序后的所有节点（按拓扑顺序从前往后）
    {
        for (auto p = sx[i]->qj; p; p = p->qj)
        {
            int b = dd[p->yb]->ph; // b（dd[p->yb]->ph）表示终点节点的拓扑序号
            int e = ve[i];         // 当前节点（拓扑序i）的最早发生时间
            int l = vl[b] - p->qz; // 终点节点（拓扑序b）的最晚发生时间 - 当前边的权重
            if (e == l)            // 如果最早和最晚开始时间相等，说明这是关键活动
            {
                re.push_back({sx[i]->yb, p->yb}); // 将关键活动记录为原编号对（起点：sx[i]->yb，终点：p->yb）
            }
        }
    }
    sort(re.begin(), re.end(), [](pair<int, int> &a, pair<int, int> &b)
         { return a.first < b.first; }); // 按题目要求排序
    for (auto r : re)
    {
        cout << "<" << r.first << ", " << r.second << ">" << "\n";
    }
    cout << "关键路径分析结果为 1";
    return 0;
} /*输入格式：
 输入首先在第一行给出两个正整数，依次为当前要创建的图的顶点数 n（≤100）和边数 m。
 随后 m 行，每行给出一条有向边的起点编号、终点编号、权重。顶点编号从 0 开始，权重（≤100）为整数。同行数字均以一个空格分隔。
 输出格式：
 按格式 <u, v> 输出关键活动，其中 u 为起点编号，v 为终点编号。按起点编号的升序，每行输出一个活动。
 起点编号相同时，与输入的顺序相反，即先输入的边后输出。
 最后一行输出 关键路径分析结果为 x，其中 x 为 1 表示关键路径已成功求出，为 0 表示不成功。*/