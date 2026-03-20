#include <iostream>
#include <stack>
using namespace std;
//详见后缀表达式和中缀表达式
int main(void)
{
    char x;
    stack<char> f;
    stack<int> s;
    while (cin >> x)
    {
        if (isdigit(x))
        {
            int nu = x - '0';
            while (isdigit(cin.peek()))
            {
                cin >> x;
                nu = nu * 10 + (x - '0');
            }
            s.push(nu);
        }
        else if (x == '(' || x == '+' || x == '-' || x == '/' || x == '*' || x == ')')
        {
            if (f.empty() || x == '(' || ((x == '*' || x == '/') && (f.top() == '+' || f.top() == '-')))
            {
                f.push(x);
            }
            else
            {
                while (!f.empty() && f.top() != '(' && ((x == '+' || x == '-') ? 
                (f.top() != '(' && f.top() != '+' && f.top() != '-') : (f.top() == '*' || f.top() == '/')))
                //极其复杂的逻辑判断。。。
                {
                    char h = f.top();
                    f.pop();
                    int p = s.top();
                    s.pop();
                    int q = s.top();
                    s.pop();
                    int r;
                    if (h == '*')
                    {
                        r = q * p;
                    }
                    if (h == '/')
                    {
                        if (p != 0)
                        {
                            r = q / p;
                        }
                        if (p == 0)
                        {
                            cout << "NaN";
                            return 0;
                        }
                    }
                    if (h == '+')
                    {
                        r = q + p;
                    }
                    if (h == '-')
                    {
                        r = q - p;
                    }
                    s.push(r);
                }
                if (x != ')')
                {
                    f.push(x);
                }
            }
            if (x == ')')
            {
                while (f.top() != '(')
                {
                    char h = f.top();
                    f.pop();
                    int p = s.top();
                    s.pop();
                    int q = s.top();
                    s.pop();
                    int r;
                    if (h == '*')
                    {
                        r = q * p;
                    }
                    if (h == '/')
                    {
                        if (p != 0)
                        {
                            r = q / p;
                        }
                        if (p == 0)
                        {
                            cout << "NaN";
                            return 0;
                        }
                    }
                    if (h == '+')
                    {
                        r = q + p;
                    }
                    if (h == '-')
                    {
                        r = q - p;
                    }
                    s.push(r);
                }
                f.pop();
            }
        }
        if (x == '=')
        {
            while (!f.empty())
            {
                char h = f.top();
                f.pop();
                int p = s.top();
                s.pop();
                int q = s.top();
                s.pop();
                int r;
                if (h == '*')
                {
                    r = q * p;
                }
                if (h == '/')
                {
                    if (p != 0)
                    {
                        r = q / p;
                    }
                    if (p == 0)
                    {
                        cout << "NaN";
                        return 0;
                    }
                }
                if (h == '+')
                {
                    r = q + p;
                }
                if (h == '-')
                {
                    r = q - p;
                }
                s.push(r);
            }
            cout << s.top();
            return 0;
        }
    }
}/*算术表达式按中缀给出，以=号结束，包括+,-,*,/四种运算和(，)分隔符。运算数的范围是非负整数，没有正负符号，小于等于109 。
计算过程中,如果出现除数为0的情况,表达式的结果为”NaN” ; 如果中间结果超出32位有符号整型范围,仍按整型计算，不必特殊处理。*/