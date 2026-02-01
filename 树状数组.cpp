#include"head.h"
struct Fenwick
{
    int n;
    vector<int>tr;
    Fenwick(int n = 0) { init(n); }
    void init(int n) { this->n = n; tr.assign(n + 1, 0); }
    void add(int x, int c)
    {
        for (int i = x; i <= n; i += lowbit(i))tr[i] += c;     
    }
    int sum(int x)
    {
        if (!x)return 0;
        int res = 0;
        for (int i = x; i; i -= lowbit(i))res += tr[i];
        return res;
    }
};

int tr[N];
void add(int x, int c)
{
    for (int i = x; i <= N; i += lowbit(i))tr[i] += c;//注意是i<=N,不是i<=n
}
int sum(int x)
{
    if (!x)return 0;
    int res = 0;
    for (int i = x; i; i -= lowbit(i))res += tr[i];
    return res;
}

int tr1[N], tr2[N];//tr1和tr2分别找左右最近的点
void add1(int x, int c)//维护左边
{
    for (int i = x + 1; i <= 4 * n; i += lowbit(i))tr1[i] = max(tr1[i], c);
}
int sum1(int x)
{
    int res = 0;
    for (int i = x + 1; i; i -= lowbit(i))res = max(res, tr1[i]);
    return res;
}
void add2(int x, int c)//维护右边
{
    x = n - x + 1;
    for (int i = x + 1; i <= 4 * n; i += lowbit(i))
        tr2[i] = min(tr2[i], c);//注意是i<=N,不是i<=n，x+1是为了防止x=0的情况，x=0时会死循环
}
int sum2(int x)
{
    x = n - x + 1;
    int res = INF;
    for (int i = x + 1; i; i -= lowbit(i))res = min(res, tr2[i]);
    return res;
}

void add1(int x, int c)//树状数组求LIS,两个函数中都只需把+=改成max
{
    for (int i = x+1; i <= N; i += lowbit(i))tr[i] = max(tr[i], c);  
}
int sum1(int x)//树状数组求LIS
{
    int res = 0;
    for (int i = x+1; i; i -= lowbit(i))res = max(res, tr[i]);
    return res;
}
/*
树状LIS的main函数内：
/for (int i = 1; i <= n; i++)
{
    f[i] = sum(a[i]) + 1;//单调降写法：a[i]->N-a[i]+1,下面的add也一样
    add(a[i], f[i]);
}
*/


int d[N];//求区间最大值
void add(int x, int c)
{
    d[x + 1] = c;
    for (int i = x + 1; i <= n; i += lowbit(i))tr[i] = max(tr[i], c);
}
int query(int x, int y)
{
    int res = 0;
    x++, y++;
    while (x <= y)
    {
        while (y - x >= lowbit(y))//能跳就跳
        {
            res = max(res, tr[y]);
            y -= lowbit(y);
        }
        res = max(res, d[y]);//不能跳了就单点处理
        y--;
    }
    return res;
}