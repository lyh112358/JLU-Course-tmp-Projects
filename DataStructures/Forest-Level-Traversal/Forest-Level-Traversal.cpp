#include <bits/stdc++.h>
using namespace std;
struct yjd // 原节点
{
    char zm;
    int n; // 子节点数
};
struct ecjd // 构建后的二叉树节点
{
    char zm;
    ecjd *z;
    ecjd *y;
    ecjd(char k) : zm(k), z(nullptr), y(nullptr) {}
};
ecjd *jl(vector<yjd> &a, int &i) // 将树转换为二叉树
{
    if (i >= a.size())
    {
        return nullptr;
    }
    ecjd *ro = new ecjd(a[i].zm);
    int d = a[i].n;
    i++;
    if (d == 0)
    {
        return ro;
    }
    ecjd *tmp = ro;
    tmp->z = jl(a, i);
    tmp = tmp->z;
    for (int j = 1; j < d; j++)
    {
        tmp->y = jl(a, i);
        tmp = tmp->y;
    }
    return ro;
}
void bl(vector<char> &j, vector<ecjd *> &g)//按构建逻辑进行遍历
{
    queue<ecjd *> q;
    for (ecjd *ro : g)
    {
        if (ro != nullptr)
        {
            q.push(ro);
        }
    }
    while (!q.empty())
    {
        ecjd *tmp = q.front();
        q.pop();
        j.push_back(tmp->zm);
        ecjd *zjd = tmp->z;
        while (zjd != nullptr)
        {
            q.push(zjd);
            zjd = zjd->y;
        }
    }
}
int main(void)
{
    int n;
    cin >> n;
    vector<yjd> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i].zm;
    }
    for (int i = 0; i < n; i++)
    {
        cin >> a[i].n;
    }
    int i = 0;
    vector<ecjd *> g; // 构建后所有二叉树的根节点
    while (i < n)
    {
        ecjd *ro = jl(a, i);
        if (ro != nullptr)
        {
            g.push_back(ro);
        }
    }
    vector<char> j;
    bl(j, g);
    for (int i = 0; i < j.size(); i++)
    {
        cout << j[i];
        if (i < j.size() - 1)
        {
            cout << " ";
        }
    }
    return 0;
}/*输入格式:
第1行，1个整数n，表示森林的结点个数， 1≤n≤100000.
第2行，n个字符，用空格分隔，表示森林F的先根序列。字符为大小写字母及数字。
第3行，n个整数，用空格分隔，表示森林F的先根序列中每个结点对应的度。
输出格式:
1行，n个字符，用空格分隔，表示森林F的层次遍历序列。
输入样例:
在这里给出一组输入。例如：
14
A B C D E F G H I J K L M N
4 0 3 0 0 0 0 2 2 0 0 0 1 0
输出样例:
在这里给出相应的输出。例如：
A M B C G H N D E F I L J K*/