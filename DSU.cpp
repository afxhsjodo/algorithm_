#include"head.h"

struct DSU
{
    std::vector<int> f, siz;
    DSU() {}
    DSU(int n) { init(n+1); }
    void init(int n)
    {
        f.resize(n);
        std::iota(f.begin(), f.end(), 0);
        siz.assign(n, 1);
    }
    int find(int x)
    {
        while (x != f[x]) x = f[x] = f[f[x]];
        return x;
    }
    bool same(int x, int y) { return find(x) == find(y); }
    bool merge(int x, int y)//y合并到x
    {
        x = find(x);
        y = find(y);
        if (x == y)return false;
        siz[x] += siz[y];
        f[y] = x;
        return true;
    }
    int size(int x) { return siz[find(x)]; }
};


//带权并查集
//维护一维数轴上的相对距离
struct DSU
{
    std::vector<int> f, siz, d;
    DSU() {}
    DSU(int n) { init(n + 1); }
    void init(int n)
    {
        f.resize(n);
        std::iota(f.begin(), f.end(), 0);
        siz.assign(n, 1);
        d.assign(n, 0);
    }
    int find(int x)
    {
        if (x != f[x])
        {
            int t = f[x];
            f[x] = find(t);
            d[x] = d[x] + d[t];
        }
        return f[x];
    }
    bool same(int x, int y) { return find(x) == find(y); }
    bool merge(int x, int y, int v)//y合并到x
    {
        int px = find(x);
        int py = find(y);
        if (px == py)return false;
        d[py] = d[x] - d[y] + v;
        siz[px] += siz[py];
        f[py] = px;
        return true;
    }
    int size(int x) { return siz[find(x)]; }
};