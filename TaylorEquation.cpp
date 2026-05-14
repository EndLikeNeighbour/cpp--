//形如e^(sin(x))这样的都能积分算，用分部积分法，就是麻烦；
//求任意函数的泰勒展开式还是太困难了
// 试一试给出形如 $$\sin{\sum_{k=1}^{n} a_k\cdot x^k}$$，也就是sin(u),u为多项式的泰勒展开式，精度范围内应该能解决
// u是复合函数时先展开，使积分具有可行性

#include <iostream>
#include <cmath>
using namespace std;

const int max_order = 100;  // 最大展开阶数

double Fac(int n) 
{
    if (n == 0) 
    { 
        return 1.0; 
    }
    double result = 1.0;
    for (int i = 1; i <= n; ++i) 
    {
        result *= i;
    }
    return result;
}

void coefficient_taylor(double a, int order, double coefficient[], double taylor[])   //泰勒系数
{
    fill(taylor, taylor + max_order, 0.0);     //填充
    for (int n = 0; n < max_order; ++n) 
    {
        double derivative = 0.0;
        for (int j = n; j <= order; ++j) 
        {
            if (j >= n) 
            {
                double C = Fac(j) / Fac(j - n);
                derivative += coefficient[j] * C * pow(a, j - n);
            }
        }
        taylor[n] = derivative / Fac(n); 
    }
}

void multiply(double a[], double b[], double result[])   //多项式乘积
{
    fill(result, result + 2 * max_order, 0.0);  
    for (int i = 0; i < max_order; ++i) 
    {
        for (int j = 0; j < max_order; ++j) 
        {
            if (i + j < 2 * max_order) 
            {
                result[i + j] += a[i] * b[j];
            }
        }
    }
}

void power(double poly[], int exp, double result[])   //幂次
{
    fill(result, result + 2 * max_order, 0.0);
    result[0] = 1.0;

    double current[2 * max_order] = { 0 };
    copy(poly, poly + max_order, current);    //复制赋值

    for (int k = 1; k <= exp; ++k) 
    { 
        double temp[2 * max_order] = { 0 };
        multiply(result, current, temp);
        copy(temp, temp + 2 * max_order, result);
    }
}

void sin_u(double u_taylor[], int terms, double result[])   //展开sin(u(x))
{
    fill(result, result + max_order, 0.0);
    double term_buffer[2 * max_order] = { 0 };

    for (int k = 0; k < terms; ++k) 
    {
        int exp = 2 * k + 1;
        double coef = pow(-1, k) / Fac(2 * k + 1); 

        double u_power[2 * max_order] = { 0 };
        power(u_taylor, exp, u_power);

        for (int i = 0; i < max_order; ++i) 
        {
            result[i] += coef * u_power[i];
        }
    }
}

void TaylorEquation() 
{
    int order = 0;
    double a = 0.0;
    int terms = 5;

    double coefficient[max_order] = { 0 };
    cout << "输入多项式u(x)的次数：";
    cin >> order;
    cout << "输入多项式u(x)从x^0开始的各项系数：";
    for (int i = 0; i <= order; ++i) {
        cin >> coefficient[i];
    }
    cout << "输入展开点x=a: ";
    cin >> a;
    cout << "输入展开项数: ";
    cin >> terms;

    double u_taylor[max_order] = { 0 };
    coefficient_taylor(a, order, coefficient, u_taylor);

    double result[max_order] = { 0 };
    sin_u(u_taylor, terms, result);

    cout << "sin(u(x))在x=" << a << "处的泰勒展开式（前" << terms << "项）:"<<endl;
    for (int i = 0; i < terms; ++i) 
    {
            cout << " + ";
            cout << result[i] << "*(x-" << a << ")^" << i;    
    }
    cout << endl;
}