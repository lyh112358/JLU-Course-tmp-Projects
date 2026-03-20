#include <bits/stdc++.h>
using namespace std;
struct jd
{
    char zm;
    jd *z;
    jd *y;
};
void sdlj(string str, vector<string> &cc, jd *now) // 深度遍历记录所有路径
{
    if (now == nullptr)
    {
        return;
    }
    str += now->zm; // 直接将now的字母加到字符串末尾
    if (now->z == nullptr && now->y == nullptr)
    {
        cc.push_back(str);
    }
    sdlj(str, cc, now->z);
    sdlj(str, cc, now->y);
}
int main(void)
{
    int n1, n2;
    cin >> n1;
    vector<jd> a(n1);
    vector<int> c1;
    for (int i = 0; i < n1; i++)
    {
        char o, p, q;
        cin >> o >> p >> q;
        a[i].zm = o;
        if (p == '-')
        {
            a[i].z = nullptr;
        }
        else
        {
            int p1 = p - '0';
            c1.push_back(p1);
            a[i].z = &a[p1];
        }
        if (q == '-')
        {
            a[i].y = nullptr;
        }
        else
        {
            int q1 = q - '0';
            c1.push_back(q1);
            a[i].y = &a[q1];
        }
    }
    int h = ((n1 - 1) * n1) / 2;
    int sum = 0;
    for (int i = 0; i < c1.size(); i++)
    {
        sum += c1[i];
    } // 寻找从0到n1中c缺少的数字，即为未被作为过子节点的节点（根节点）的位置
    int g1 = h - sum; // 根节点的位置
    cin >> n2;
    vector<jd> b(n2);
    vector<int> c2;
    for (int i = 0; i < n2; i++)
    {
        char o, p, q;
        cin >> o >> p >> q;
        b[i].zm = o;
        if (p == '-')
        {
            b[i].z = nullptr;
        }
        else
        {
            int p1 = p - '0';
            c2.push_back(p1);
            b[i].z = &b[p1];
        }
        if (q == '-')
        {
            b[i].y = nullptr;
        }
        else
        {
            int q1 = q - '0';
            c2.push_back(q1);
            b[i].y = &b[q1];
        }
    }
    h = ((n2 - 1) * n2) / 2;
    sum = 0;
    for (int i = 0; i < c2.size(); i++)
    {
        sum += c2[i];
    }
    int g2 = h - sum;
    if (n1 != n2)//节点数不同则一定不同构
    {
        cout << "No";
        return 0;
    }
    if (n1 == 0 && n2 == 0)//两树均为空则认为同构
    {
        cout << "Yes";
        return 0;
    }
    else
    {
        vector<string> st1;
        vector<string> st2;
        string str1 = "";
        string str2 = "";
        sdlj(str1, st1, &a[g1]);
        sdlj(str2, st2, &b[g2]);
        sort(st1.begin(), st1.end()); // 将字符串数组内元素按字典序排序，排序后同构树的该数组完全一致
        sort(st2.begin(), st2.end());
        for (int i = 0; i < st1.size(); i++)
        {
            if (st1[i] != st2[i])
            {
                cout << "No";
                return 0;
            }
        }
    }
    cout << "Yes";
    return 0;
}
/*给定两棵树T1和T2.如果T1可以通过若干次左右孩子互换就变成T2，则我们称两棵树是“同构”的。现给定两棵树，请你判断它们是否是同构的。
输入格式:
输入给出2棵二叉树的信息。对于每棵树，首先在一行中给出一个非负整数 n (≤10)，即该树的结点数（此时假设结点从 0 到 n?1 编号）；
随后 n 行，第 i 行对应编号第 i 个结点，给出该结点中存储的 1 个英文大写字母、其左孩子结点的编号、右孩子结点的编号。
如果孩子结点为空，则在相应位置上给出 “-”。给出的数据间用一个空格分隔。注意：题目保证每个结点中存储的字母是不同的。
输出格式:
如果两棵树是同构的，输出“Yes”，否则输出“No”。
输入样例：
8
A 1 2
B 3 4
C 5 -
D - -
E 6 -
G 7 -
F - -
H - -
8
G - 4
B 7 6
F - -
A 5 1
H - -
C 0 -
D - -
E 2 -
输出样例:
Yes*/