#include"head.h"

ll inv[N];//预处理逆元数组
ll getCatalan(int n)//递推写法
{
    int res = 1;
    inv[1] = 1;
    for (int i = 2; i <= n + 1; i++)inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    for (int i = 2; i <= n; i++)res = res * (4 * i - 2) % mod * inv[i + 1] % mod;
    return res;
}


int inv[N];
void init(int n)//组合数写法
{
    inv[1] = 1;
    for (int i = 2; i <= 2 * n; i++)inv[i] = (mod - mod / i) * inv[mod % i] % mod;
}
int C(int n, int m)
{
    int res = 1;
    for (int i = 1; i <= n; i++)res = res * i % mod;
    for (int i = 1; i <= m; i++)res = res * inv[i] % mod;
    for (int i = 1; i <= n - m; i++)res = res * inv[i] % mod;
    return res;
}
ll getCatalan(int n)
{
    return (C(2 * n, n) - C(2 * n, n - 1) + mod) % mod;
}


int f[N];
void getCalatan(int n)//复杂度O(n^2),不用求逆元
{
    f[0] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < i; j++)
            f[i] = (f[i] + f[j] * f[i - 1 - j]) % mod;
}


//下面是py写法
/*
n = int(input())
c = 1
for i in range(1, n + 1) :
    c = c * (4 * i - 2)//(i+1)
    print(c % mod)
*/


