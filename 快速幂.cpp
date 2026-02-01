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

const int M = 105;
void mul(int b[M][M], int a[M][M])//矩阵乘
{
	int c[M][M] = { 0 };
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			for (int k = 0; k < n; k++)
			{
				c[i][j] = (c[i][j] + b[i][k] * a[k][j]) % mod;
			}
	memcpy(b, c, sizeof c);
}

static int res[M][M];//矩阵快速幂的结果存在这里
void ksm(int a[M][M], int u)//矩阵快速幂
{
	for (int i = 0; i < n; i++)res[i][i] = 1;
	while (u)
	{
		if (u & 1)mul(res, a);
		mul(a, a);
		u >>= 1;
	}
}


