#include <bits/stdc++.h>
#include <random>
#include <chrono>
#include<array>
using namespace std;

//#define x first
//#define y second
#define pb push_back
#define __lg(x) (int)log2(x)
#define ep emplace
#define lowbit(x) (x & (-x))
#define T_T 0
#define endl "\n"
#define Endl "\n"
#define ls u << 1
#define rs u << 1 | 1
#define i128 __int128
#define nmsl cout << "输出：\t"; // 农贸税率
#define retrun return
typedef long long ll;
typedef double db;
typedef ll LL;
typedef unsigned long long ull;
typedef pair<string, int> PSI;
typedef pair<double, double> PDD;
//mt19937_64 gen(std::chrono::steady_clock::now().time_since_epoch().count());
// mt19937_64 gen(time(0));
int T = 1;
const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
const double eps = 1e-8;
const int N = 1e6 + 5, M = 300 + 5;
const ll mod = 998244353;

#define int ll
#define double long double
typedef pair<int, int> PII;
int n, m, k, l, r;
int root, p;
int a[N];
vector<int>g[N];
int fa[N], dep[N], si[N], son[N], top[N], dfn[N], seg[N];
int ts = 0;
struct ST
{
    int l, r;
    ll sum;
    ll lz;
}tr[N << 2];
void pushup(int u)
{
    tr[u].sum = (tr[ls].sum + tr[rs].sum) % p;
}
void pushdown(int u)
{
    tr[ls].lz += tr[u].lz;
    tr[rs].lz += tr[u].lz;
    tr[ls].sum += tr[u].lz * (tr[ls].r - tr[ls].l + 1);
    tr[rs].sum += tr[u].lz * (tr[rs].r - tr[rs].l + 1);
    tr[ls].lz %= p;
    tr[rs].lz %= p;
    tr[ls].sum %= p;
    tr[rs].sum %= p;
    tr[u].lz = 0;
}
void build(int u, int l, int r)
{
    tr[u] = { l,r,a[seg[l]] % p,0 };
    if (l == r)return;
    ll mid = l + r >> 1;
    build(ls, l, mid), build(rs, mid + 1, r);
    pushup(u);
}
ll query(int u, int l, int r)//区间查
{
    if (tr[u].l >= l && tr[u].r <= r)return tr[u].sum;
    ll mid = tr[u].l + tr[u].r >> 1;
    pushdown(u);
    ll s = 0;
    if (l <= mid)
        s = (query(ls, l, r) + s) % p;
    if (r > mid)
        s = (query(rs, l, r) + s) % p;
    return s;
}
void change(int u, int l, int r, ll a)//区间改
{
    if (l > tr[u].r || r < tr[u].l)return;
    if (l <= tr[u].l && r >= tr[u].r)
    {
        tr[u].lz += a;
        tr[u].sum += a * (tr[u].r - tr[u].l + 1);
        tr[u].sum %= p;
        return;
    }
    pushdown(u);
    change(ls, l, r, a);
    change(rs, l, r, a);
    pushup(u);
}
void dfs1(int u, int f)
{
    fa[u] = f;
    dep[u] = dep[f] + 1;
    si[u] = 1;
    for (int v : g[u])
    {
        if (v == f)continue;
        dfs1(v, u);
        si[u] += si[v];
        if (son[u] == 0 || si[v] > si[son[u]])son[u] = v;
    }
}
void dfs2(int u, int t)
{
    top[u] = t;
    dfn[u] = ++ts;
    seg[ts] = u;
    if (!son[u])return;
    dfs2(son[u], t);
    for (int v : g[u])
    {
        if (v == fa[u] || v == son[u])continue;
        dfs2(v, v);
    }
}

void pathAdd(int x, int y, int v)
{
    while (top[x] != top[y]) 
    {
        if (dep[top[x]] <= dep[top[y]]) 
        {
            change(1, dfn[top[y]], dfn[y], v);
            y = fa[top[y]];
        }
        else 
        {
            change(1, dfn[top[x]], dfn[x], v);
            x = fa[top[x]];
        }
    }
    change(1, min(dfn[x], dfn[y]), max(dfn[x], dfn[y]), v);
}
int pathSum(int x, int y)
{
    int ans = 0;
    while (top[x] != top[y]) 
    {
        if (dep[top[x]] <= dep[top[y]]) 
        {
            ans = (ans + query(1, dfn[top[y]], dfn[y])) % p;
            y = fa[top[y]];
        }
        else 
        {
            ans = (ans + query(1, dfn[top[x]], dfn[x])) % p;
            x = fa[top[x]];
        }
    }
    ans = (ans + query(1, min(dfn[x], dfn[y]), max(dfn[x], dfn[y]))) % p;
    return ans;
}

void jiangly()
{
    cin >> n >> m >> root >> p;
    for (int i = 1; i <= n; i++)cin >> a[i];

    for (int i = 1; i < n; i++)
    {
        int u, v; cin >> u >> v;
        g[u].pb(v), g[v].pb(u);
    }
    dfs1(root, 0);
    dfs2(root, root);
    build(1, 1, n);
    for (int i = 0; i < m; i++)
    {
        int op; cin >> op;
        if (op == 1)
        {
            int x, y, z; cin >> x >> y >> z;
            pathAdd(x, y, z % p);
        }
        else if (op == 2)
        {
            int x, y; cin >> x >> y;
            cout << pathSum(x, y) % p << endl;
        }
        else if (op == 3)
        {
            int x, z; cin >> x >> z;
            int l = dfn[x], r = dfn[x] + si[x] - 1;
            change(1, l, r, z % p);
        }
        else if (op == 4)
        {
            int x; cin >> x;
            int l = dfn[x], r = dfn[x] + si[x] - 1;
            cout << query(1, l, r) % p << endl;
        }
    }
}
/*

*/
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    //cout << fixed << setprecision(20);
    //cin >> T;
    while (T--)jiangly();
    return 0;
}
