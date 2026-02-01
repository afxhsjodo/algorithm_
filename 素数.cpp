#include"head.h"
const int N = 1e5 + 5;
//线性筛
//int pr[N], cnt, fac[N];//fac记录最小质因子
//void get_prime(int n)//不要在这里输入N，有越界风险
//{
//	for (int i = 2; i <= n; i++)
//	{
//		if (!fac[i])pr[cnt++] = i, fac[i] = i;
//		for (int j = 0;j < cnt; j++)
//		{
//			if (pr[j] >= n / i)break;
//			fac[pr[j] * i] = pr[j];
//			if (i % pr[j] == 0)break;
//		}
//	}
//}

vector<int> fac, pr;
void sieve(int n)
{
    fac.assign(n + 1, 0);
    pr.clear();
    for (int i = 2; i <= n; i++)
    {
        if (fac[i] == 0)
        {
            fac[i] = i;
            pr.push_back(i);
        }
        for (auto p : pr)
        {
            if (i * p > n)break;
            fac[i * p] = p;
            if (p == fac[i])break;
        }
    }
}
map<int, int> factor(int v) //质因数分解，返回每个质因子的次数
{
    map<int, int> res;
    for (int p : pr) 
    {
        if (v == 1) break;
        if ((ll)(p) * p > v) break;
        int cnt = 0;
        while (v % p == 0) 
        {
            cnt++;
            v /= p;
        }
        if (cnt) res[p] = cnt;
    }
    if (v > 1) res[v] = 1; // final large prime.
    return res;
}
vector<int> div(int v)//返回所有除数，返回数组无序，对于1e9范围内的每个数，最多有1008个约数，x的被除数大致最多为x的三次方根

{
    map<int, int> f = factor(v);
    vector<int> res;
    res.push_back(1);
    for (auto [p, c] : f) 
    {
        int t = res.size(), x = 1;
        for (int i = 0; i < c; ++i) 
        {
            x *= p;
            for (int j = 0; j < t; ++j)
                res.push_back(res[j] * x);
        }
    }
    return res;
}