#include <bits/stdc++.h>
using namespace std;
struct tr
{
    int da;
    tr *z;
    tr *y;
    tr(int val) : da(val), z(nullptr), y(nullptr) {}
};
tr *jljx(vector<int> xg, vector<int> zhg, int xs, int xe, int zhs, int zhe)//建立二叉树并反转
{
    if (xs > xe || zhs > zhe)
    {
        return nullptr;
    }
    int rd = xg[xs];
    tr *ro = new tr(rd);
    int rw = find(zhg.begin(), zhg.end(), rd) - zhg.begin();
    int zjs = rw - zhs;
    ro->y = jljx(xg, zhg, xs + 1, xs + zjs, zhs, rw - 1);//令右指针指向原本的左节点以实现镜像翻转
    ro->z = jljx(xg, zhg, xs + zjs + 1, xe, rw + 1, zhe);
    return ro;
}
int m = 1;
void cx(tr *ro, int n)//进行层序遍历
{
    if (ro == nullptr)
    {
        return;
    }
    queue<tr *> q;
    q.push(ro);
    while (!q.empty())
    {
        tr *tmp = q.front();
        q.pop();
        cout << tmp->da;
        if (m < n)
        {
            cout << " ";
        }
        m++;
        if (tmp->z != nullptr)
        {
            q.push(tmp->z);
        }
        if (tmp->y != nullptr)
        {
            q.push(tmp->y);
        }
    }
}
int main(void)
{
    int n;
    cin >> n;
    vector<int> a(n);
    vector<int> b(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++)
    {
        cin >> b[i];
    }
    tr *ro = jljx(b, a, 0, n - 1, 0, n - 1);
    cx(ro, n);
    return 0;
}/*给定一棵二叉树的中序遍历和前序遍历，请先将树做镜面反转，再输出反转后的层序遍历的序列。
所谓镜面反转，是指将所有非叶结点的左右孩子对换。这里假设键值都是互不相等的正整数。
输入格式：输入第一行给出一个正整数N（≤30），是二叉树中结点的个数。第二行给出其中序遍历序列。第三行给出其前序遍历序列。数字间以空格分隔。
输出格式：在一行中输出该树反转后的层序遍历的序列。数字间以1个空格分隔，行首尾不得有多余空格。*/