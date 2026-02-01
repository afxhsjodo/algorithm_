#include <bits/stdc++.h>
#include <random>
#include <chrono>
#include<array>
using namespace std;

#define x first
#define y second
#define pb push_back
#define __lg(x) (int)log2(x)
#define epb emplace_back
#define ep emplace
#define lowbit(x) (x & (-x))
#define T_T 0
#define endl "\n"
#define Endl "\n"
//#define ls u << 1
//#define rs u << 1 | 1
#define i128 __int128
#define nmsl cout << "输出：\t"; // 农贸税率
#define retrun return
#define all(a) a.begin()+1,a.begin()+1+n
#define ALL(a) a.begin(),a.end()
#define alln(a,n) a.begin()+1,a.begin()+1+n
typedef long long ll;
typedef double db;
typedef ll LL;
typedef unsigned long long ull;
typedef pair<string, int> PSI;
typedef pair<double, double> PDD;
//mt19937_64 gen(std::chrono::steady_clock::now().time_since_epoch().count());
//mt19937_64 gen(time(0));
int T = 1;
const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
const double eps = 1e-8;
const int N = 1e5 + 5, M = 5005;
const ll mod = 998244353;

#define int ll
//#define double long double
typedef pair<int, int> PII;
typedef array<int, 3> a3;
typedef array<int, 4> a4;
int n, m, k, l, r, x, y;
int a[N];
vector<int>g[N];
int fa[N], si[N], son[N];
int ts = 0;
int cnt[N];
int diff = 0;
int ans[N];
void effect(int u)
{
    if (++cnt[a[u]] == 1) diff++;
    for (int v : g[u])
    {
        if (v == fa[u])continue;
        effect(v);
    }
}
void cancel(int u)
{
    cnt[a[u]] = 0;
    for (int v : g[u])
    {
        if (v == fa[u])continue;
        cancel(v);
    }
}
void dfs1(int u, int f)
{
    fa[u] = f;
    si[u] = 1;
    for (int v : g[u])
    {
        if (v == f)continue;
        dfs1(v, u);
        si[u] += si[v];
        if (son[u] == 0 || si[v] > si[son[u]])son[u] = v;
    }
}
void dfs2(int u, int keep)
{
    for (int v : g[u])//统计轻儿子子树答案，然后取消贡献
    {
        if (v == fa[u])continue;
        if (v == son[u])continue;
        dfs2(v, 0);
    }
    if (son[u])dfs2(son[u], 1); //统计重儿子子树答案，然后保留贡献
    if (++cnt[a[u]] == 1)diff++; //统计当前节点贡献
    for (int v : g[u])//统计轻儿子子树答案，重新贡献
    {
        if (v == fa[u])continue;
        if (v == son[u])continue;
        effect(v);
    }
    ans[u] = diff;
    if (keep == 0)
    {
        diff = 0;
        cancel(u);
    }
}

void jiangly()
{
    cin >> n;
    for (int i = 1, u, v; i < n; i++)
    {
        cin >> u >> v;
        g[u].pb(v), g[v].pb(u);
    }
    for (int i = 1; i <= n; i++)cin >> a[i];
    dfs1(1, 0);
    dfs2(1, 0);
    cin >> m;
    for (int i = 1, cur; i <= m; i++)
    {
        cin >> cur;
        //nmsl;
        cout << ans[cur] << "\n";
    }
}
/*

*/
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    //cout << fixed << setprecision(15);
    //cin >> T;
    while (T--)jiangly();
    return 0;
};
