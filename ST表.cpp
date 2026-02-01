#include"head.h"

struct Sparse 
{
    int mx[20][200005], lg[200005];//内存太大，只能在堆区初始化，不能在主函数内初始化
    int n;
    void build(vector<int>& a) 
    {
        n = a.size();
        for (int i = 0; i < n; i++) mx[0][i] = a[i];
        lg[0] = lg[1] = 0;
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
        for (int k = 1; k < 20; k++)
            for (int i = 0; i + (1 << k) - 1 < n; i++)mx[k][i] = max(mx[k - 1][i], mx[k - 1][i + (1 << (k - 1))]);           
    }
    int get(int l, int r) 
    {
        if (l > r) return -1e9;
        int k = lg[r - l + 1];
        return max(mx[k][l], mx[k][r - (1 << k) + 1]);
    }
};

//最大值ST表
struct ST
{
    int n, m;
    vector<vector<int>>v;
    vector<int>lg;
    ST() = default;
    ST(vector<int>& a) { build(a); }
    ST(vector<int>& a, int n) { build(a, n); }
    void build(vector<int>& a)//下标从1开始 
    {
        n = a.size(), m = log2(n + 1);
        work(a);
    }
    void build(vector<int>& a, int n)//指定大小
    {
        this->n = n, m = log2(n + 1);
        work(a);
    }
    void work(vector<int>& a)
    {
        v.assign(m + 1, vector<int>());
        lg.assign(n + 1, 0);
        for (int i = 0; i <= m; i++)v[i].assign(n + 1, 0);
        for (int i = 1; i <= n; i++)v[0][i] = a[i];
        lg[0] = lg[1] = 0;
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
        for (int k = 1; k <= m; k++)
            for (int i = 1; i + (1 << k) - 1 <= n; i++)
                v[k][i] = max(v[k - 1][i], v[k - 1][i + (1 << (k - 1))]);
    }
    int get(int l, int r)
    {
        if (l > r) return -1e9;
        int k = lg[r - l + 1];
        return max(v[k][l], v[k][r - (1 << k) + 1]);
    }
};
//最小值ST表
struct ST
{
    int n, m;
    vector<vector<int>>v;
    vector<int>lg;
    ST() = default;
    ST(vector<int>& a) { build(a); }
    ST(vector<int>& a, int n) { build(a, n); }
    void build(vector<int>& a)//下标从1开始 
    {
        n = a.size(), m = log2(n + 1);
        work(a);
    }
    void build(vector<int>& a, int n)//指定大小
    {
        this->n = n, m = log2(n + 1);
        work(a);
    }
    void work(vector<int>& a)
    {
        v.assign(m + 1, vector<int>());
        lg.assign(n + 1, 0);
        for (int i = 0; i <= m; i++)v[i].assign(n + 1, 0);
        for (int i = 1; i <= n; i++)v[0][i] = a[i];
        lg[0] = lg[1] = 0;
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
        for (int k = 1; k <= m; k++)
            for (int i = 1; i + (1 << k) - 1 <= n; i++)v[k][i] = min(v[k - 1][i], v[k - 1][i + (1 << (k - 1))]);
    }
    int get(int l, int r)
    {
        if (l > r) return 1e9;
        int k = lg[r - l + 1];
        return min(v[k][l], v[k][r - (1 << k) + 1]);
    }
};
