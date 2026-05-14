#include<iostream>
#include"Newton.cpp"
#include"TaylorEquation.cpp"
#include"MatrixEquation.cpp"
#include"Determinant.cpp"
#include"Integral.cpp"

using namespace std;

template<typename T>
void safeDelete(T* ptr) { if (ptr) delete[] ptr; }

void waitEnter() {
    cout << "\n按回车继续...";
    cin.ignore();
    cin.get();
}

int main() 
{
    while (true) 
    {
        system("cls");
        cout << "===== 高等数学工具集 ====="
            << "\n1. 定积分计算"
            << "\n2. 泰勒展开"
            << "\n3. 方程求解"
            << "\n4. 行列式计算"
            << "\n5. 矩阵方程"
            << "\n0. 退出"
            << "\n选择功能: ";

        int choice;
        cin >> choice;

        switch (choice) 
        {
            case 1: Integral(); break;
            case 2: TaylorEquation(); break;
            case 3: Newton(); break;
            case 4: Determinant(); break;
            case 5: MatrixEquation(); break;
            case 0: return 0;
            default: cout << "无效输入!";
        }
        waitEnter();
    }
}