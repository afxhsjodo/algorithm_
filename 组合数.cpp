#include"head.h"

int c[M][M];
void init()
{
	for (int i = 0; i < M; i++)
		for (int j = 0; j <= i; j++)
		{
			if (!j)c[i][j] = 1;
			else c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
		}
}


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
ll a[N], fact[N], ie[N];
void init()
{
	fact[0] = ie[0] = 1;
	for (int i = 1; i < N; i++)
	{
		fact[i] = fact[i - 1] * i % mod;
		ie[i] = inv(fact[i]);
	}
}
ll C(ll n, ll m)
{
	if (m > n || m < 0)
		return 0;
	return fact[n] * ie[m] % mod * ie[n - m] % mod;
}


void catalan(int n)//卡特兰数,Cal(n)=C(2n,n)/(n+1)=C(2n,n)-C(2n,n-1)
{
	for (int i = 1; i <= 2 * n; i++)
	{
		c[i][0] = c[i][i] = 1;
		for (int j = 1; j < i; j++)
		{
			c[i][j] = c[i - 1][j] + c[i - 1][j - 1];
		}
	}
	cout<<c[2 * n][n] - c[2 * n][n - 1];
}
/*
py实现:
n>500时，catalan数极大，此时使用的公式是，Cal(n)=(4n-2)/n+1*Cal(n-1)
	n=int(input())
	c=1
	for i in range (1,n+1):
		c=c*(4*i-2)//(i+1)
	print(c)
*/