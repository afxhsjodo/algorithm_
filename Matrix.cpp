#include"head.h"



int qmi(int m, int k, int p = mod)//快速幂
{
    int res = 1 % p, t = m;
    while (k)
    {
        if (k & 1) res = res * t % p;
        t = t * t % p;
        k >>= 1;
    }
    return res;
}
int inv(int x) { return qmi(x, mod - 2); }

class Matrix
{
public:
	int n, m;
	static ll Mod;
	vector<vector<ll>> mat;

	Matrix() = default;
	void init(int rows, int cols)
	{
		n = rows, m = cols;
		mat.resize(n, vector<ll>(m, 0));
	}
	Matrix(int rows, int cols) : n(rows), m(cols) {
		mat.resize(n, vector<ll>(m, 0));
	}
	Matrix(const vector<vector<ll>>& arr) : n(arr.size()), m(arr[0].size()), mat(arr) {}

	static Matrix identity(int n)// 生成n阶单位矩阵，用于矩阵快速幂 
	{
		Matrix res(n, n);
		for (int i = 0; i < n; ++i)res.mat[i][i] = 1;
		return res;
	}

	Matrix operator + (const Matrix& other) const
	{
		Matrix res(n, m);
		for (int i = 0; i < n; ++i)
			for (int j = 0; j < m; ++j)
				res.mat[i][j] = (mat[i][j] + other.mat[i][j] + Mod) % Mod;
		return res;
	}
	Matrix operator * (const Matrix& other) const
	{
		int row = n;
		int col = other.m;
		Matrix res(row, col);
		for (int i = 0; i < row; ++i)
			for (int k = 0; k < m; ++k)
				for (int j = 0; j < col; ++j)
				{
					res.mat[i][j] = (res.mat[i][j] + mat[i][k] * other.mat[k][j]) % Mod;
					if (res.mat[i][j] < 0) res.mat[i][j] += Mod;
				}
		return res;
	}
	Matrix& operator += (const Matrix& other) { return *this = *this + other; }
	Matrix& operator *= (const Matrix& other) { return *this = *this * other; }

	Matrix pow(ll k) //仅支持方阵
	{
		Matrix base = *this;
		Matrix& res = *this;
		res = Matrix::identity(n);
		while (k > 0)
		{
			if (k & 1)res = res * base;
			base *= base;
			k >>= 1;
		}
		return *this;
	}

	Matrix inverse() const //若可逆返回逆矩阵，否则返回空矩阵
	{
		int size = n;
		vector<vector<ll>> aug(size, vector<ll>(2 * size, 0));// 构造增广矩阵 [原矩阵 | 单位矩阵]
		for (int i = 0; i < size; ++i)
		{
			for (int j = 0; j < size; ++j)
			{
				aug[i][j] = mat[i][j] % Mod;
				if (aug[i][j] < 0) aug[i][j] += Mod;
			}
			aug[i][i + size] = 1; // 右侧单位矩阵
		}
		for (int col = 0; col < size; ++col) // 高斯消元核心步骤
		{
			int pivot = -1;// 1. 找主元（当前列中，从当前行开始的非零元素行）
			for (int row = col; row < size; ++row)
				if (aug[row][col] != 0)
				{
					pivot = row;
					break;
				}
			if (pivot == -1) // 主元为0，矩阵不可逆（行列式为0）
			{
				cerr << "矩阵求逆：矩阵不可逆（行列式模Mod为0）" << endl;
				return Matrix(0, 0);
			}
			swap(aug[col], aug[pivot]);// 2. 交换当前行和主元行
			ll inv_pivot = inv(aug[col][col]);// 3. 归一化主元行：主元列变为1（乘主元的逆元）
			for (int j = col; j < 2 * size; ++j)
			{
				aug[col][j] = (aug[col][j] * inv_pivot) % Mod;
				if (aug[col][j] < 0) aug[col][j] += Mod;
			}
			for (int row = 0; row < size; ++row)// 4. 消去其他行的当前列元素
				if (row != col && aug[row][col] != 0)
				{
					ll factor = aug[row][col];
					for (int j = col; j < 2 * size; ++j)
					{
						aug[row][j] = (aug[row][j] - factor * aug[col][j]) % Mod;
						if (aug[row][j] < 0) aug[row][j] += Mod;
					}
				}
		}
		Matrix res(size, size);// 提取右侧的逆矩阵
		for (int i = 0; i < size; ++i)
			for (int j = 0; j < size; ++j)
				res.mat[i][j] = aug[i][j + size];
		return res;
	}

	void print() const
	{
		for (int i = 0; i < n; ++i)
			for (int j = 0; j < m; ++j) cout << mat[i][j] << " \n"[j == m - 1];
	}
};
ll Matrix::Mod = mod;