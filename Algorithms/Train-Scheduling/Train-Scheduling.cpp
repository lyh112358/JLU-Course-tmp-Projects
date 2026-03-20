#include <bits/stdc++.h>
using namespace std;
int main(void)
{
    int t, c;
    cin >> t >> c;
    for (int i = 1; i <= t; i++)
    {
        int n;
        cin >> n;
        vector<int> ve(n + 1);
        for (int o = 1; o <= n; o++)
        {
            cin >> ve[o];
        }
        vector<int> z; // 模拟栈
        int xl = 1;    // 序列中当前要插入的元素（原始序列A中还未插入到栈里的最小元素）
        int p = 0;     // 判断标志变量，0表示能得到序列，1表示不能得到
        for (int y = 1; y <= n; y++)
        {
            while (p == 0) // 当前认为可以得到序列时进行循环继续判断
            {
                if (!z.empty() && z.back() == ve[y])
                {
                    z.pop_back(); // 弹出，进入序列
                    break;        // 跳出循环，ve[y]更新
                }
                if (xl <= ve[y])
                {
                    if (z.size() >= c) // 栈空间不足，无法得到序列
                    {
                        p = 1;
                        break;
                    }
                    else
                    {
                        z.push_back(xl);
                        xl++;
                    }
                }
                else if (xl > ve[y]) /*若 xl 大于 ve[y]，就表明 ve[y] 这个元素已经被插入到栈中了，
                 由于栈是后进先出的数据结构，ve[y] 若在栈中，就只能在栈顶位置才可能被弹出，但此时栈顶元素并非 ve[y]，所以无法得到目标序列*/
                {
                    p = 1;
                    break;
                }
            }
        }
        if (p == 1)
        {
            cout << "No";
        }
        else if (p == 0)
        {
            cout << "Yes";
        }
        if (i < t)
        {
            cout << "\n";
        }
    }
    return 0;
} /*有一个N个数的序列A：1，2，……，N。有一个后进先出容器D，容器的容量为C。如果给出一个由1到N组成的序列，那么可否由A使用容器D的插入和删除操作得到。
 “由A使用容器D的插入和删除操作得到”需要数字被压入后弹出才能进入序列
 输入格式:
 第1行，2个整数T和C，空格分隔，分别表示询问的组数和容器的容量，1≤T≤10，1≤C≤N。
 第2到T+1行，每行的第1个整数N，表示序列的元素数，1≤N≤10000。接下来N个整数，表示询问的序列。
 输出格式:
 T行。若第i组的序列能得到，第i行输出Yes；否则，第i行输出No,1≤i≤T。*/