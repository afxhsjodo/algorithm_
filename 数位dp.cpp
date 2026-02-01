#include"head.h"


//统计小于等于x的中，每个数出现了几次
vector<int> work(int x)
{
    vector<int>cnt(15), num, dp(15), ten(15);
    ten[0] = 1;
    for (int i = 1; i < 15; i++)ten[i] = ten[i - 1] * 10;
    for (int i = 1; i < 15; i++)dp[i] = ten[i - 1] * i;
    int t = x;
    num.pb(0);
    while (t)num.pb(t % 10), t /= 10;
    for (int i = num.size() - 1; i; i--)
    {
        for (int j = 0; j < 10; j++)cnt[j] += num[i] * dp[i - 1];
        for (int j = 0; j < num[i]; j++) cnt[j] += ten[i - 1];
        cnt[num[i]] += x % ten[i - 1] + 1;
        cnt[0] -= ten[i - 1];
    }
    return cnt;
}