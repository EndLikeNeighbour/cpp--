//不好写哈，CPP在编译时不能自己定义函数，技术力不太够...
//不能自己输入，泰勒展开又是第一点的问题
//一定是随机输入吗？还是用泰勒展开

#include <iostream>
#include <cmath>
using namespace std;

void Integral() 
{
    // 输入多项式信息
    int order;
    cout << "请输入多项式阶数: ";
    cin >> order;

    double* coefficient = new double[order + 1];
    cout << "请从x^0项到高次项输入系数:\n";
    for (int j = 0; j <= order; ++j) 
    {  
        cout << "x^" << j << "系数: ";
        cin >> coefficient[j];
    }

    // 输入积分参数
    double a, b;
    int n;
    cout << "请输入积分区间[a b]: ";
    cin >> a >> b;
    cout << "请输入分割细度: ";
    cin >> n;

    // 积分计算
    double sum = 0.0;
    double dx = (b - a) / n;

    for (int i = 0; i < n; ++i) 
    {
        double x = a + (i + 0.5) * dx;  // 中点法提高精度
        double term = 0.0;

        // 直接计算多项式值
        for (int j = 0; j <= order; ++j) 
        {
            term += coefficient[j] * pow(x, j);
        }

        sum += term * dx;
    }

    // 结果输出
    cout << "\n∫_" << a << "^" << b << " (";
    for (int j = 0; j <= order; ++j) 
    {
        if (j > 0) cout << " + ";
        cout << coefficient[j] << "x^" << j;
    }
    cout << ") dx ≈ " << sum << endl;

    delete[] coefficient;  // 释放内存
}