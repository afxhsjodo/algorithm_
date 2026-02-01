#include <bits/stdc++.h>
#include<array>
#include<random>
#include<chrono>
using namespace std;

#define x first
#define y second
#define pb push_back
#define __lg(x) (int)log2(x)
#define ep emplace
#define lowbit(x) (x & (-x))
#define T_T 0
//#define endl "\n"
#define Endl "\n"
#define ls u << 1
#define rs u << 1 | 1
#define i128 __int128
#define nmsl cout << "输出：\t"; // 农贸税率
#define retrun return
#define n(a) a.begin()+1,a.begin()+1+n
#define all(a) a.begin(),a.begin()+n
typedef long long ll;
typedef double db;
typedef ll LL;
typedef unsigned long long ull;
typedef pair<string, int> PSI;
typedef pair<double, double> PDD;
mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
// mt19937_64 rng(time(0));
int T = 1;

namespace DBG {
    template <class T>
    ostream& operator<<(ostream& os, const vector<T>& v) {
        os << "[ ";
        for (const auto& x : v)
            os << x << ", ";
        os << "]";
        return os;
    }

    template <class A, class B>
    ostream& operator<<(ostream& os, const map<A, B>& mp) {
        os << "{ ";
        for (const auto& [k, v] : mp)
            os << k << ":" << v << ", ";
        os << "}";
        return os;
    }

    template <class T>
    void _dbg(const char* f, T t) {
        cerr << f << " = " << t << '\n';
    }

    template <class A, class... B>
    void _dbg(const char* f, A a, B... b) {
        while (*f != ',')
            cerr << *f++;
        cerr << " = " << a << ", ";
        _dbg(f + 1, b...);
    }
#define dbg(...) _dbg(#__VA_ARGS__, __VA_ARGS__)
}
using namespace DBG;

const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
const double eps = 1e-8;
const int N = 1e6 + 5, M = 5e3 + 5;
const ll mod = 998244353;

#define int ll
#define double long double
typedef pair<int, int> PII;
ll n, m, x, y, k;
vector<int>g[N];
int top[N], son[N], fa[N], dfn[N], len[N], ts;
void dfs1(int u, int f)
{
    fa[u] = f;
    for (int v : g[u])
    {
        if (v == f)continue;
        dfs1(v, u);
        if (len[son[u]] < len[v])son[u] = v;
    }
    len[u] = len[son[u]] + 1;
}
void dfs2(int u, int t)
{
    dfn[u] = ++ts;
    top[u] = t;
    f[dfn[u]] = 1;
    if (!son[u])return;
    dfs2(son[u], t);
    for (int v : g[u])
    {
        if (v == fa[u] || v == son[u])continue;
        dfs2(v, v);
    }
}