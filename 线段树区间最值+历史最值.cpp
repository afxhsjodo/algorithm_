#include <bits/stdc++.h>
#include<array>
using namespace std;

#define x first
#define y second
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
// mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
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
const int N = 5e5 + 5, M = 5e3 + 5;
const ll mod = 998244353;

#define int ll
#define double long double
typedef pair<int, int> PII;
ll n, m, x, y, k, l, r;
int a[N];
struct ST
{
    int l, r;
    ll sum;
    ll mx;
    ll cnt;
    ll sem;
    ll mxh;
    ll lz1, lz2, lz3, lz4;//lz1是最大值增加，lz2是其他值增加，lz3是最大值的历史最大提升幅度，lz4是其他值的历史最大提升幅度
}tr[N << 2];
void pushup(int u)
{
    tr[u].sum = tr[ls].sum + tr[rs].sum;
    tr[u].mx = max(tr[ls].mx, tr[rs].mx);
    tr[u].mxh = max(tr[ls].mxh, tr[rs].mxh);
    if (tr[ls].mx > tr[rs].mx)
    {
        tr[u].cnt = tr[ls].cnt;
        tr[u].sem = max(tr[ls].sem, tr[rs].mx);
    }
    else if (tr[ls].mx < tr[rs].mx)
    {
        tr[u].cnt = tr[rs].cnt;
        tr[u].sem = max(tr[rs].sem, tr[ls].mx);
    }
    else
    {
        tr[u].cnt = tr[ls].cnt + tr[rs].cnt;
        tr[u].sem = max(tr[ls].sem, tr[rs].sem);
    }
}
void cal(int u, ll a1, ll a2, ll a3, ll a4)
{
    int len = tr[u].r - tr[u].l + 1;
    tr[u].mxh = max(tr[u].mxh, tr[u].mx + a3);
    tr[u].lz3 = max(tr[u].lz3, tr[u].lz1 + a3);
    tr[u].lz4 = max(tr[u].lz4, tr[u].lz2 + a4);
    tr[u].sum += a1 * tr[u].cnt + a2 * (len - tr[u].cnt);
    tr[u].mx += a1;
    tr[u].sem += tr[u].sem == -INF ? 0 : a2;
    tr[u].lz1 += a1;
    tr[u].lz2 += a2;
}
void pushdown(int u)
{
    int t = max(tr[ls].mx, tr[rs].mx);
    if (tr[ls].mx == t)cal(ls, tr[u].lz1, tr[u].lz2, tr[u].lz3, tr[u].lz4);
    else cal(ls, tr[u].lz2, tr[u].lz2, tr[u].lz4, tr[u].lz4);
    if (tr[rs].mx == t)cal(rs, tr[u].lz1, tr[u].lz2, tr[u].lz3, tr[u].lz4);
    else cal(rs, tr[u].lz2, tr[u].lz2, tr[u].lz4, tr[u].lz4);
    tr[u].lz1 = tr[u].lz2 = tr[u].lz3 = tr[u].lz4 = 0;
}
void add(int u, int l, int r, int v)
{
    if (l <= tr[u].l && r >= tr[u].r)cal(u, v, v, v, v);
    else
    {
        int mid = tr[u].l + tr[u].r >> 1;
        pushdown(u);
        if (l <= mid)add(ls, l, r, v);
        if (r > mid)add(rs, l, r, v);
        pushup(u);
    }
}
void setMin(int u, int l, int r, int v)
{
    if (tr[u].mx <= v)return;
    if (l <= tr[u].l && r >= tr[u].r && tr[u].sem < v)cal(u, v - tr[u].mx, 0, v - tr[u].mx, 0);
    else
    {
        int mid = tr[u].l + tr[u].r >> 1;
        pushdown(u);
        if (l <= mid)setMin(ls, l, r, v);
        if (r > mid)setMin(rs, l, r, v);
        pushup(u);
    }
}
void build(int u, int l, int r)
{
    tr[u] = { l,r,a[l],a[l],1, -INF,a[l],0,0,0,0 };
    if (l == r)return;
    ll mid = l + r >> 1;
    build(ls, l, mid), build(rs, mid + 1, r);
    pushup(u);
}
ll querySum(int u, int l, int r)//区间查
{
    if (tr[u].l >= l && tr[u].r <= r)return tr[u].sum;
    ll mid = tr[u].l + tr[u].r >> 1;
    pushdown(u);
    ll res = 0;
    if (l <= mid)res = querySum(ls, l, r) + res;
    if (r > mid)res = querySum(rs, l, r) + res;
    return res;
}
ll queryMax(int u, int l, int r)//区间查
{
    if (tr[u].l >= l && tr[u].r <= r)return tr[u].mx;
    ll mid = tr[u].l + tr[u].r >> 1;
    pushdown(u);
    ll res = -INF;
    if (l <= mid)res = max(res, queryMax(ls, l, r));
    if (r > mid)res = max(res, queryMax(rs, l, r));
    return res;
}
ll queryHistory(int u, int l, int r)//区间查
{
    if (tr[u].l >= l && tr[u].r <= r)return tr[u].mxh;
    ll mid = tr[u].l + tr[u].r >> 1;
    pushdown(u);
    ll res = -INF;
    if (l <= mid)res = max(res, queryHistory(ls, l, r));
    if (r > mid)res = max(res, queryHistory(rs, l, r));
    return res;
}
void jiangly()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)cin >> a[i];
    build(1, 1, n);
    for (int i = 0; i < m; i++)
    {
        int op; cin >> op;
        if (op == 1)
        {
            cin >> l >> r >> k;
            add(1, l, r, k);
        }
        else if (op == 2)
        {
            cin >> l >> r >> k;
            setMin(1, l, r, k);
        }
        else if (op == 3)
        {
            cin >> l >> r;
            cout << querySum(1, l, r) << endl;
        }
        else if (op == 4)
        {
            cin >> l >> r;
            cout << queryMax(1, l, r) << endl;
        }
        else if (op == 5)
        {
            cin >> l >> r;
            cout << queryHistory(1, l, r) << endl;
        }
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
}