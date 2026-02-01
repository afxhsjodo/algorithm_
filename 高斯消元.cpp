#include"head.h"

int a[N][N];
int gauss() //高斯消元法
{
    int c, r;
    for (c = 0, r = 0; c < n; c++)
    {
        int t = r;
        for (int i = r; i < n; i++)         //找到当前这一列绝对值最大的这一行
            if (fabs(a[i][c]) > fabs(a[t][c]))t = i;
        if (fabs(a[t][c]) < eps) continue;   //小于eps时，认为是0
        for (int i = c; i < n + 1; i++) swap(a[t][i], a[r][i]);  //把这一行交换到第一行上去
        for (int i = n; i >= c; i--) a[r][i] /= a[r][c];         //倒着来，最后更新第一个数，把第一个数变成1
        for (int i = r + 1; i < n; i++)                          //把下面所有行的这列都消成0
            if (fabs(a[i][c]) > eps)                             //已经是0就不用消了
                for (int j = n; j >= c; j--)                     //从后往前消
                    a[i][j] -= a[r][j] * a[i][c];
        r++;
    }
    if (r < n)   //r小于n，就不是唯一解
    {
        for (int i = r; i < n; i++)
            if (fabs(a[i][n]) > eps) return 2;       //无解， 0 = !0
        return 1;               //无穷多组解   0 = 0
    }
    for (int i = n - 1; i >= 1; i--)//i是用来消的行，下面由上三角矩阵化为对角矩阵
        for (int j = 0; j < i; j++)//j是被消的行
            for (int k = n; k >= i; k--)//k是列，要倒着消
                a[j][k] -= a[j][i] * a[i][k];
    return 0;  //唯一解
}

bitset<40>b[40];
bool Gauss() //高斯消元解异或方程组
{
    bool flag = 1;
    for (int i = 1; i <= n; ++i)
    {
        int k = i;
        while (k <= n && !b[k][i]) k++;
        if (k > n) { flag = 0; continue; }//多解
        swap(b[i], b[k]);
        for (int j = 1; j <= n; j++)
        {
            if (i == j || !b[j][i]) continue;
            b[j] ^= b[i];
        }
    }
    return flag;//唯一解
}


const int MN = 63;//二进制位数
int a[MN + 1], tmp[MN + 1];
bool zero = 0;
int ins(ll x)//插入一个数
{
    for (int i = MN; ~i; i--)
        if (x & (1ll << i))//位运算别忘开ll
            if (!a[i]) { a[i] = x; return 1; }
            else x ^= a[i];
    zero = true;//没有插入新的基，说明有0
    return 0;
}
ll qmax(ll res = 0)//取最大异或值
{
    for (int i = MN; ~i; i--)
        res = max(res, res ^ a[i]);
    return res;
}
ll qmin()//最小异或值
{
    if (zero)return 0;
    for (int i = 0; i <= MN; i++)
        if (a[i])return a[i];//没有0则为最小的基
}
ll query(ll k)//查询第k小
{
    ll res = 0, cnt = 0;
    k -= zero; if (!k)return 0;
    for (int i = 0; i <= MN; i++)//高斯消元
    {
        for (int j = i - 1; ~j; j--)
            if (a[i] & (1ll << j))a[i] ^= a[j];
        if (a[i])tmp[cnt++] = a[i];
    }
    if (k >= (1ll << cnt))return -1;
    for (int i = 0; i < cnt; i++)
        if (k & (1ll << i))res ^= tmp[i];
    return res;
}