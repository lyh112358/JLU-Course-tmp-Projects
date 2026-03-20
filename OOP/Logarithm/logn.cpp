#include <bits/stdc++.h>
using namespace std;

long double jd = 0.00000001; // 要求的精确度
long double ln(long double x)
{
    if (x <= 0)
    {
        return NAN;
    }
    else if (x == 1)
    {
        return 0;
    }
    else if (x < 1)
    {
        return -ln(1 / x); // 转换成正数计算
    }
    else if (x < 2)
    {
        long double x1 = x - 1;
        int f = 0; // 表示符号位
        long double sum = x1;
        long double x1_power = x1 * x1;
        int k = 2;
        while (x1_power / k > (jd / 10))
        {
            if (f == 0)
            {
                sum -= (x1_power / k);
                f = 1;
                x1_power *= x1;
                k++;
            }
            else
            {
                sum += (x1_power / k);
                f = 0;
                x1_power *= x1;
                k++;
            }
        }
        return sum;
    }
    else
    {
        long double t = (x - 1) / (x + 1);
        return ln(1 + t) - ln(1 - t);
    }
}
long double logn(long double x, long double n)
{
    if (x <= 0 || n <= 0 || n == 1)
    {
        return NAN;
    }
    else
    {
        if (abs(ln(n)) >= jd) // 防止除以0
        {
            return ln(x) / ln(n);
        }
    }
}
