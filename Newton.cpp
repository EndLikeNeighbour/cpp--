#include<iostream>
#include<cmath>
using namespace std;

void calculate(double coefficient[], int order, double x, double &f, double &df) //order是阶数，记不清了
{
    f = coefficient[order];
    df = 0.0;
    for (int i = order - 1; i >= 0; i-=1) 
    {
        df = df * x + f;
        f = f * x + coefficient[i];
    }
}

void Newton()  //整理为f(x)=0形式
{
    int order = 1;
    cout << "输入多项式阶数：";
    cin >> order;

    double *coefficient = nullptr;
    coefficient =new double[order + 1];

    cout << "输入系数（从x^0到x^" << order << "）：";
    for (int i = 0; i <= order; i++)
    {
        cin >> coefficient[i];
    }

    double x, tolerance;
    int times;
    cout << "实根近似值：";
    cin >> x;
    cout << "容差：";
    cin >> tolerance;
    cout << "最大迭代次数：";
    cin >> times;

    for (int i = 0; i < times; i++) 
    {
        double f, df;
        calculate(coefficient, order, x, f, df);

        if (abs(f) < tolerance) 
        {
            cout << "\n解得x = " << x;

        }
        x -= f / df;
    }
    cout << "方程不收敛";
    delete[]coefficient;

}