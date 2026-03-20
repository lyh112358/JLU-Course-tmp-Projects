#include "polynomial.h"
#include <bits/stdc++.h>
using namespace std;

int main(void) // ³ÌÐòÈë¿Ú
{
    int n;
    cin >> n;
    vector<double> coeff1;
    for (int i = 0; i < n; i++)
    {
        double c;
        cin >> c;
        coeff1.push_back(c);
    }
    Polynomial p1(coeff1);
    cout << "p1: ";
    p1.print();
    cout << "\n";
    vector<double> coeff2;
    int m;
    cin >> m;
    for (int i = 0; i < m; i++)
    {
        double c;
        cin >> c;
        coeff2.push_back(c);
    }
    Polynomial p2(coeff2);
    cout << "p2: ";
    p2.print();
    cout << "\n";
    cout << "alive:" << Polynomial::alive << "\n";
    double x;
    cin >> x;
    double re;
    re = p1.evaluate(x);
    cout << re << "\n";
    Polynomial q1 = p1 + p2;
    cout << "q1: ";
    q1.print();
    cout << "\n";
    Polynomial q2 = p1 - p2;
    cout << "q2: ";
    q2.print();
    cout << "\n";
    Polynomial q3 = p1 * p2;
    cout << "q3: ";
    q3.print();
    cout << "\n";
    Polynomial q4 = 3 * p1;
    cout << "q4: ";
    q4.print();
    cout << "\n";
    cout << "alive:" << Polynomial::alive << "\n";
    return 0;
}
