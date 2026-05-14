#include <iostream>
#include <cmath>
#include <vector>
#define N 10
using namespace std;

class Mat 
{
public:
    int m = 1, n = 1; // 行数和列数
    double mat[N][N] = { 0 }; // 矩阵元素

    Mat() {}
    Mat(int mm, int nn) : m(mm), n(nn) {}

    void create();
    void augmat(Mat a, Mat b);
    bool solve(Mat a, Mat b);
    void printFullSolution();
    void computeNullspace(Mat a);
    vector<vector<double>> nullspace;  // 基础解系 
    vector<double> special_sol;        // 特解      
  
};

void Mat::create()    //类构造函数初始化 类的声明与构造 C++P163
{
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            cin >> mat[i][j];
}


void Mat::augmat(Mat a, Mat b) 
{
    m = a.m;
    n = a.n + 1;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j < n; j++)
            mat[i][j] = a.mat[i][j];
        mat[i][n] = b.mat[i][1];
    }
}

bool Mat::solve(Mat a, Mat b) 
{
    Mat aa;
    aa.augmat(a, b);
    int n_vars = a.n;
    int r = 1;
      
    for (int col = 1; col <= n_vars && r <= aa.m; col++)   //高斯消元法 化为行阶梯
    {
        int k;
        for (k = r; k <= aa.m; k++)
            if (fabs(aa.mat[k][col]) > 1e-10)
            {
                break;
            }

        if (k > aa.m)
        {
            continue;
        }

        for (int j = col; j <= aa.n; j++)
            swap(aa.mat[r][j], aa.mat[k][j]);

        for (int i = r + 1; i <= aa.m; i++) 
        {
            double c = aa.mat[i][col] / aa.mat[r][col];
            for (int j = col; j <= aa.n; j++)
            {
                aa.mat[i][j] -= c * aa.mat[r][j];
            }
        }
        r++;
    }

    // 检查无解
    for (int i = r; i <= aa.m; i++) 
    {
        if (fabs(aa.mat[i][aa.n]) < 1e-10)
        {
            continue;
        }
        bool all_zero = true;
        for (int j = 1; j <= n_vars; j++)
        {
            if (fabs(aa.mat[i][j]) > 1e-10)
            {
                all_zero = false;
            }
        }
        if (all_zero)
        {
            return false;
        }
    }

    // 化为行最简形
    r = 1;
    for (int col = 1; col <= n_vars && r <= aa.m; col++) 
    {
        if (fabs(aa.mat[r][col]) < 1e-10)
        {
            continue;
        }

        double pivot = aa.mat[r][col];
        for (int j = col; j <= aa.n; j++)
            aa.mat[r][j] /= pivot;

        for (int i = 1; i <= aa.m; i++) 
        {
            if (i == r)
            {
                continue;
            }
            double c = aa.mat[i][col];
            for (int j = col; j <= aa.n; j++)
            {
                aa.mat[i][j] -= c * aa.mat[r][j];
            }
        }
        r++;
    }

    // 初始化解向量
    this->m = n_vars;
    this->n = 1;
    for (int i = 1; i <= n_vars; i++)
    {
        mat[i][1] = 0.0;
    }

    // 设置主变量
    for (int i = 1; i <= aa.m; i++) 
    {
        for (int j = 1; j <= n_vars; j++) 
        {
            if (fabs(aa.mat[i][j] - 1.0) < 1e-10) 
            {
                mat[j][1] = aa.mat[i][aa.n];
                break;
            }
        }
    }
    special_sol.clear(); // 清空特解存储
    for (int i = 1; i <= n_vars; ++i) // 保存当前解作为特解
        special_sol.push_back(mat[i][1]);

    // 计算基础解系（当存在自由变量时）
    if (r - 1 < n_vars) 
    {  // 判断秩是否小于变量数（r从1开始）
        cout << "\n存在自由变量，正在计算基础解系..." << endl;
        computeNullspace(a);
    }
    return true;
}

void Mat::computeNullspace(const Mat a) 
{
    int n = a.n;        
    vector<int> pivot_cols; 

    // 识别主元列（从消元后的矩阵）
    for (int i = 1; i < a.m; ++i)              // 遍历所有行
    { 
        for (int j = 1; j <= n; ++j) 
        {
            if (fabs(a.mat[i][j] - 1.0) < 1e-8) 
            { // 找行最简形的主元1
                pivot_cols.push_back(j);
                break;
            }
        }
    }

    // 确定自由变量（非主元列）
    vector<int> free_cols;
    for (int j = 1; j <= n; ++j) 
    {
        if (find(pivot_cols.begin(), pivot_cols.end(), j) == pivot_cols.end())
            free_cols.push_back(j);
    }

    // 生成基础解系
    for (int free : free_cols) 
    {
        vector<double> basis(n, 0.0);   // 初始化全0向量
        basis[free - 1] = 1.0;          // 自由变量设为1

        // 回代计算主变量值
        for (int i = pivot_cols.size() - 1; i >= 0; --i) 
        {
            int pivot = pivot_cols[i] - 1; // 转换为0-based索引
            double sum = 0.0;

            // 计算已知项的累加和
            for (int j = pivot; j < n; ++j)
                sum += a.mat[i + 1][j + 1] * basis[j];

            basis[pivot] = -sum; // 主变量 = -∑(系数*对应值)
        }
        nullspace.push_back(basis);
    }
}

void Mat::printFullSolution() 
{
    cout << "\n============== 方程通解 ==============\n";
    cout << "x = 特解 + 齐次解线性组合\n\n";

    // 输出特解（转换为1-based格式）
    cout << "特解 x0：\n[ ";
    for (double val : special_sol)
        cout << val << "\t";
    cout << "]^T\n\n";

    // 输出基础解系
    if (!nullspace.empty()) 
    {
        cout << "齐次方程基础解系（自由参数 k1, k2, ...）：\n";
        for (size_t i = 0; i < nullspace.size(); ++i) 
        {
            cout << "[ ";
            for (double val : nullspace[i])
                cout << val << "\t";
            cout << "]^T";
            if (i != nullspace.size() - 1) cout << " × k" << (i + 1) << " + \n";
            else cout << " × k" << (i + 1) << endl;
        }
    }
}

void MatrixEquation() 
{
    int m, n;
    cout << "输入A的行数和列数: ";
    cin >> m >> n;
    Mat a(m, n);
    cout << "输入" << m << "x" << n << "矩阵A:\n";
    a.create();

    cout << "输入b的行数: ";
    cin >> m;
    Mat b(m, 1);
    cout << "输入" << m << "x1向量b:\n";
    b.create();

    Mat x;
    if (x.solve(a, b)) 
    {
        x.printFullSolution();
    }
    else 
    {
        cout << "无解或有无穷解\n";
    }
}