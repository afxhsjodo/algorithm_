#include"head.h"

void work1(int a[])
{
    vector<int>p(n);
    for (int i = 1; i <= n; i++)p[i - 1] = a[i];
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    for (int i = 1; i <= n; i++)a[i] = lower_bound(p.begin(), p.end(), a[i]) - p.begin() + 1;
}

void work2(int a[])//不去重，原来在前面的数更小
{
    vector<int>p(n + 1);//p是a的下标
    for (int i = 1; i <= n; i++)p[i] = i;
    sort(p.begin() + 1, p.end(), [&](int x, int y) {return a[x] < a[y]; });
    for (int i = 1; i <= n; i++)a[p[i]] = i;
}