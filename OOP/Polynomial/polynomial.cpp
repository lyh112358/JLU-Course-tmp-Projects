#include "polynomial.h"
#include <bits/stdc++.h>
using namespace std;

Polynomial::Polynomial(vector<double> coeff) // 构造
    : coeff_(move(coeff))
{
    alive++; // 对象增加
}
Polynomial::~Polynomial() // 析构
{
    alive--; // 对象减少
}
Polynomial::Polynomial(const Polynomial &other) // 拷贝构造
    : coeff_(other.coeff_)                      // 复制系数
{
    alive++;
}
Polynomial::Polynomial(Polynomial &&other) noexcept // 移动构造
    : coeff_(move(other.coeff_))                    // 移动系数
{
    alive++;
}

Polynomial &Polynomial::operator=(const Polynomial &other) // 拷贝赋值,用于处理左值对象
{
    if (this != &other) // 防止自我赋值
    {
        Polynomial tmp(other);    // 自动触发拷贝构造函数，用临时变量复制
        swap(coeff_, tmp.coeff_); // 交换进行赋值
    }
    return *this;
}
Polynomial &Polynomial::operator=(Polynomial &&other) noexcept // 移动赋值,用于处理右值对象
{
    if (this != &other) // 防止自我赋值
    {
        coeff_ = move(other.coeff_); // 直接移动系数
    }
    return *this;
}
Polynomial &Polynomial::operator+=(const Polynomial &rhs) // 加法赋值
{
    if (coeff_.size() < rhs.coeff_.size()) // 原多项式项数小于加数多项式项数
    {
        coeff_.resize(rhs.coeff_.size(), 0); // 进行补充
    }
    for (size_t i = 0; i < rhs.coeff_.size(); i++) // 累加
    {
        coeff_[i] += rhs.coeff_[i];
    }
    return *this;
}
Polynomial &Polynomial::operator-=(const Polynomial &rhs) // 减法赋值
{
    if (coeff_.size() < rhs.coeff_.size())
    {
        coeff_.resize(rhs.coeff_.size(), 0);
    }
    for (size_t i = 0; i < rhs.coeff_.size(); i++)
    {
        coeff_[i] -= rhs.coeff_[i];
    }
    return *this;
}

Polynomial operator+(Polynomial lhs, const Polynomial &rhs) // 加法
{
    lhs += rhs; // 直接复用
    return lhs;
}
Polynomial operator-(Polynomial lhs, const Polynomial &rhs) // 减法
{
    lhs -= rhs;
    return lhs;
}

Polynomial operator*(int lhs, const Polynomial &rhs) // 整数乘以多项式
{
    vector<double> re;
    for (size_t i = 0; i < rhs.coeff_.size(); i++)
    {
        re.push_back(lhs * rhs.coeff_[i]);
    }
    return Polynomial(re);
}
Polynomial Polynomial::operator*(int rhs) const // 多项式乘以整数
{
    return rhs * (*this); // 直接复用
}
Polynomial operator*(const Polynomial &lhs, const Polynomial &rhs)
{
    size_t max = lhs.coeff_.size() + rhs.coeff_.size() - 1; // 最大次数
    vector<double> re(max, 0);
    for (size_t i = 0; i < lhs.coeff_.size(); i++)
    {
        for (size_t j = 0; j < rhs.coeff_.size(); j++)
        {
            re[i + j] += lhs.coeff_[i] * rhs.coeff_[j];
        }
    }
    while (re.size() > 0 && re.back() == 0) // 去除多项式末尾的0
    {
        re.pop_back();
    }
    if (re.empty()) // 若所有系数都为0
    {
        re.push_back(0);
    }
    return Polynomial(re);
}

void Polynomial::print() const
{
    bool first = 1;                                                // 用于判断是否为首项（防止多一个‘+’）
    for (int i = static_cast<int>(coeff_.size()) - 1; i >= 0; i--) // 先转为有符号int防止类型不匹配
    {
        double c = coeff_[i];
        if (c == 0)
        {
            continue;
        }
        if (first == 1)
        {
            first = 0;
        }
        else if (first == 0 && c > 0)
        {
            cout << "+";
        }
        if (c < 0)
        {
            cout << '-';
        }
        if (i > 0 && c > 1) // 系数大于
        {
            cout << c;
        }
        else if (i > 0 && c < -1)
        {
            cout << (-1) * c;
        }
        else if (i == 0 && c > 0)
        {
            cout << c;
        }
        else if (i == 0 && c < 0)
        {
            cout << (-1) * c;
        }
        if (i > 1) // 处理指数
        {
            cout << "x^" << i;
        }
        else if (i == 1) // 指数为1
        {
            cout << "x";
        }
    }
    if (first == 1) // 所有系数都为0
    {
        cout << 0;
    }
}
double Polynomial::evaluate(double x) const
{
    double re = 0; // 初始化结果
    for (size_t i = 0; i < coeff_.size(); i++)
    {
        re += coeff_[i] * pow(x, i); // 进行累加
    }
    return re;
}
int Polynomial::alive = 0; // 初始化alive