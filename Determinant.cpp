#include <iostream>
#include <vector>
#include <algorithm>

/**
 * 计算排列的逆序数
 * @param perm 排列数组
 * @return 逆序数
 */
int count_inversions(const std::vector<int>& perm)
{
    int inversions = 0;
    size_t n = perm.size();
    for (size_t i = 0; i < n; ++i)
    {
        for (size_t j = i + 1; j < n; ++j)
        {
            if (perm[i] > perm[j])
            {
                ++inversions;
            }
        }
    }
    return inversions;
}

/**
 * 递归生成全排列，计算行列式每一项并累加
 * @param perm 当前排列
 * @param pos  当前要交换的位置
 * @param matrix 矩阵
 * @param result 累加结果（引用传递）
 */
void generate_permutations(std::vector<int>& perm, size_t pos,
                           const std::vector<std::vector<int>>& matrix,
                           int& result)
{
    size_t n = perm.size();

    if (pos == n)
    {
        int inversions = count_inversions(perm);
        int sign = (inversions % 2 == 0) ? 1 : -1;

        int product = 1;
        for (size_t i = 0; i < n; ++i)
        {
            product *= matrix[i][perm[i]];
        }

        result += sign * product;
        return;
    }

    for (size_t i = pos; i < n; ++i)
    {
        std::swap(perm[pos], perm[i]);
        generate_permutations(perm, pos + 1, matrix, result);
        std::swap(perm[pos], perm[i]);  // 回溯
    }
}

/**
 * 计算 n 阶行列式的值（使用全排列定义法）
 * @param matrix 方阵
 * @return 行列式的值
 */
int calculate_determinant(const std::vector<std::vector<int>>& matrix)
{
    size_t n = matrix.size();
    std::vector<int> perm(n);
    for (size_t i = 0; i < n; ++i)
    {
        perm[i] = static_cast<int>(i);
    }

    int result = 0;
    generate_permutations(perm, 0, matrix, result);
    return result;
}

void Determinant()
{
    int order;
    std::cout << "请输入行列式的阶数：";
    std::cin >> order;

    if (order <= 0)
    {
        std::cout << "阶数必须为正整数！" << std::endl;
        return;
    }

    std::vector<std::vector<int>> matrix(order, std::vector<int>(order));
    std::cout << "请逐行输入行列式（每行 " << order << " 个整数，用空格分隔）：\n";

    for (int i = 0; i < order; ++i)
    {
        for (int j = 0; j < order; ++j)
        {
