#include <bits/stdc++.h>
using namespace std;
int main(void)
{
    int n;
    cin >> n;
    vector<int> a(n); // 原序列
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    vector<int> b(n); // 排序过程中产生的序列
    for (int i = 0; i < n; i++)
    {
        cin >> b[i];
    }
    vector<int> c = a;          // 临时序列
    for (int i = 1; i < n; i++) // 检查插入排序
    {
        int tmp = c[i];
        int j = i - 1;
        while (j >= 0 && tmp < c[j])
        {
            c[j + 1] = c[j];
            j--;
        }
        c[j + 1] = tmp;
        if (c == b) // 确定为插入排序，再进行一轮遍历
        {
            cout << "Insertion Sort" << "\n";
            if (i + 1 < n)
            {
                tmp = c[i + 1];
                j = i;
                while (j >= 0 && tmp < c[j])
                {
                    c[j + 1] = c[j];
                    j--;
                }
                c[j + 1] = tmp;
            }
            for (int i = 0; i < n; i++)
            {
                cout << c[i];
                if (i < n - 1)
                {
                    cout << " ";
                }
            }
            return 0;
        }
    }
    c = a;
    for (int s = 1; s < n; s *= 2) // s为每次处理的两个相邻子数组中一个的长度
    {
        for (int i = 0; i < n; i += s * 2) // 每次循环都遍历处理每对子数组
        {
            int l = i, r = min(i + 2 * s, n), m = min(n, i + s); // 左，右，中索引位置
            int p = l, q = m;
            vector<int> hb;        // 用于合并子数组
            while (p < m && q < r) // 此处过程见“exam/week2/交换次数”
            {
                if (c[p] <= c[q])
                {
                    hb.push_back(c[p]);
                    p++;
                }
                else if (c[p] > c[q])
                {
                    hb.push_back(c[q]);
                    q++;
                }
            }
            while (p < m)
            {
                hb.push_back(c[p]);
                p++;
            }
            while (q < r)
            {
                hb.push_back(c[q]);
                q++;
            }
            for (int j = 0; j < hb.size(); j++)
            {
                c[j + l] = hb[j];
            }
        }
        if (c == b) // 确认为归并排序，再进行一轮遍历
        {
            cout << "Merge Sort" << "\n";
            s *= 2;
            for (int i = 0; i < n; i += s * 2)
            {
                int l = i, r = min(i + 2 * s, n), m = min(n, i + s);
                int p = l, q = m;
                vector<int> hb;
                while (p < m && q < r)
                {
                    if (c[p] < c[q])
                    {
                        hb.push_back(c[p]);
                        p++;
                    }
                    else if (c[p] > c[q])
                    {
                        hb.push_back(c[q]);
                        q++;
                    }
                }
                while (p < m)
                {
                    hb.push_back(c[p]);
                    p++;
                }
                while (q < r)
                {
                    hb.push_back(c[q]);
                    q++;
                }
                for (int j = 0; j < hb.size(); j++)
                {
                    c[j + l] = hb[j];
                }
            }
            for (int i = 0; i < n; i++)
            {
                cout << c[i];
                if (i < n - 1)
                {
                    cout << " ";
                }
            }
            return 0;
        }
    }
    return 0;
} /*插入排序是迭代算法，逐一获得输入数据，逐步产生有序的输出序列。每步迭代中，
 算法从输入序列中取出一元素，将之插入有序序列中正确的位置。如此迭代直到全部元素有序。
 归并排序进行如下迭代操作：首先将原始序列看成 N 个只包含 1 个元素的有序子序列，
 然后每次迭代归并两个相邻的有序子序列，直到最后只剩下 1 个有序的序列。
 现给定原始序列和由某排序算法产生的中间序列，请你判断该算法究竟是哪种排序算法？
 输入格式：
 输入在第一行给出正整数 n (≤100)；随后一行给出原始序列的 n 个整数；最后一行给出由某排序算法产生的中间序列。
 这里假设排序的目标序列是升序。数字间以空格分隔。
 输出格式：
 首先在第 1 行中输出Insertion Sort表示插入排序、或Merge Sort表示归并排序；
 然后在第 2 行中输出用该排序算法再迭代一轮的结果序列。题目保证每组测试的结果是唯一的。数字间以空格分隔，且行首尾不得有多余空格。*/
