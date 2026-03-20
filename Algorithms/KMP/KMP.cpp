#include <bits/stdc++.h>
using namespace std;
#include <string.h>
void sn(string pattern, int *next) // 计算next值
{
    int m = pattern.size();
    next[0] = -1;
    int i = 0, j = -1;
    while (i < m - 1)
    {
        if (j == -1 || pattern[i] == pattern[j])
        {
            i++;
            j++;
            next[i] = j;
        }
        else
        {
            j = next[j];
        }
    }
}
int kmp(string text, string pattern) // kmp算法计算前缀位置
{
    int n = text.size();
    int m = pattern.size();
    if (m == 0)
    {
        return 0;
    }
    if (n < m)
    {
        return -1;
    }
    int next[m];
    sn(pattern, next);
    int i = 0, j = 0;
    while (i < n && j < m)
    {
        if (j == -1 || text[i] == pattern[j])
        {
            i++;
            j++;
        }
        else
        {
            j = next[j];
        }
    }
    return (j == m) ? (i - j) : -1;
}
int main(void)
{
    string ys;
    getline(cin, ys); // 以行为单位进行输入
    string ss;
    getline(cin, ss);
    string ts;
    getline(cin, ts);
    vector<int> wz;
    int km = kmp(ys, ss);
    if (km == -1) // 未找到对应的需替换者
    {
        cout << ys;
        return 0;
    }
    while (km != -1) // 无所要替换者为止
    {
        km = kmp(ys, ss); // 前缀位置
        if (km != -1)     // 找到一个就替换一个
        {
            ys.erase(km, ss.size());
            ys.insert(km, ts);
        }
    }
    for (int i = 0; i < ys.size(); i++)
    {
        cout << ys[i];
    }
    return 0;
} /*请编写程序，将给定主串 s 中的子串 sub_s 替换成另一个给定字符串 t，再输出替换后的主串 s。
 输入格式：
 输入给出 3 个非空字符串，依次为：主串 s、主串中待替换的子串 sub_s、将要替换掉 sub_s 的字符串 t。
 每个字符串占一行，长度不超过 1000 个字符，以回车结束（回车不算在字符串内）。题目保证替换后的主串长度仍然不超过 1000 个字符。
 输出格式：
 在一行中输出替换后的主串 s。
 输入样例 1：
 This is a simple test.
 is
 at
 输出样例 1：
 That at a simple test.
 输入样例 2：
 This is a test.
 simple
 what
 输出样例 2：
 This is a test.*/