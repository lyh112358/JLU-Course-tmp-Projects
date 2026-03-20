#pragma once
#include <bits/stdc++.h>
using namespace std;

class Polynomial
{
public:
    explicit Polynomial(vector<double> coeff);

    ~Polynomial();                                      // 析构函数
    Polynomial(const Polynomial &other);                // 拷贝构造函数
    Polynomial(Polynomial &&other) noexcept;            // 移动构造函数
    Polynomial &operator=(const Polynomial &other);     // 拷贝赋值运算符
    Polynomial &operator=(Polynomial &&other) noexcept; // 移动赋值运算符

    Polynomial &operator+=(const Polynomial &rhs); // 加法赋值
    Polynomial &operator-=(const Polynomial &rhs); // 减法赋值

    friend Polynomial operator*(int lhs, const Polynomial &rhs);               // 使用友元函数，整数乘以多项式
    Polynomial operator*(int rhs) const;                                       // 多项式乘以整数
    friend Polynomial operator*(const Polynomial &lhs, const Polynomial &rhs); // 使用友元函数，多项式乘以多项式

    void print() const;              // 打印多项式
    double evaluate(double x) const; // 计算多项式在x为某值时的值

    static int alive; // 类内静态变量，记录当前活跃的多项式对象数量

private:
    vector<double> coeff_;
};

Polynomial operator+(Polynomial lhs, const Polynomial &rhs); // 类外声明
Polynomial operator-(Polynomial lhs, const Polynomial &rhs);