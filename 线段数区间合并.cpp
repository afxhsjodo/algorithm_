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
const int N = 3e5 + 5, M = 5e3 + 5;
const ll mod = 998244353;

#define int ll
#define double long double
typedef pair<int, int> PII;
ll n, m, x, y, k, l, r;
//P2572
int a[N];
struct ST
{
    int l, r;
    ll sum;
    ll lz0, lz1;
    ll pre0, pre1, suf0, suf1, len0, len1;
}tr[N << 2];
void pushup(int u)
{
    tr[u].sum = tr[ls].sum + tr[rs].sum;
    int ln = tr[ls].r - tr[ls].l + 1, rn = tr[rs].r - tr[rs].l + 1;
    tr[u].pre0 = tr[ls].pre0 == ln ? tr[ls].pre0 + tr[rs].pre0 : tr[ls].pre0;
    tr[u].suf0 = tr[rs].suf0 == rn ? tr[rs].suf0 + tr[ls].suf0 : tr[rs].suf0;
    tr[u].len0 = max({ tr[ls].len0,tr[rs].len0,tr[ls].suf0 + tr[rs].pre0 });
    tr[u].pre1 = tr[ls].pre1 == ln ? tr[ls].pre1 + tr[rs].pre1 : tr[ls].pre1;
    tr[u].suf1 = tr[rs].suf1 == rn ? tr[rs].suf1 + tr[ls].suf1 : tr[rs].suf1;
    tr[u].len1 = max({ tr[ls].len1,tr[rs].len1,tr[ls].suf1 + tr[rs].pre1 });
}
void cover(int u)
{
    int len = tr[u].r - tr[u].l + 1;
    tr[u].sum = tr[u].lz0 == 1 ? 0 : len;
    tr[u].len1 = tr[u].pre1 = tr[u].suf1 = tr[u].lz0 == 1 ? 0 : len;
    tr[u].len0 = tr[u].pre0 = tr[u].suf0 = tr[u].lz0 == 1 ? len : 0;
    tr[ls].lz0 = tr[rs].lz0 = tr[u].lz0;
    tr[ls].lz1 = tr[rs].lz1 = 0;
}
void reverse(int u)
{
    int len = tr[u].r - tr[u].l + 1;
    tr[u].sum = len - tr[u].sum;
    swap(tr[u].len0, tr[u].len1), swap(tr[u].pre0, tr[u].pre1), swap(tr[u].suf0, tr[u].suf1);
    tr[ls].lz1 = !tr[ls].lz1;
    tr[rs].lz1 = !tr[rs].lz1;
}
void pushdown(int u)
{
    if (tr[u].lz0)
    {
        cover(ls), cover(rs);
        tr[u].lz0 = 0;
    }
    if (tr[u].lz1)
    {
        reverse(ls), reverse(rs);
        tr[u].lz1 = 0;
    }
}
void build(int u, int l, int r)
{
    tr[u] = { l,r,a[l],0,0,!a[l],a[l],!a[l],a[l],!a[l],a[l] };
    if (l == r)return;
    ll mid = l + r >> 1;
    build(ls, l, mid), build(rs, mid + 1, r);
    pushup(u);
}
ST merge(ST t1, ST t2)
{
    ST res;
    res.l = t1.l, res.r = t2.r;
    res.sum = t1.sum + t2.sum;
    int l1 = t1.r - t1.l + 1, l2 = t2.r - t2.l + 1;
    res.pre1 = t1.pre1 == l1 ? t1.pre1 + t2.pre1 : t1.pre1;
    res.suf1 = t2.suf1 == l2 ? t2.suf1 + t1.suf1 : t2.suf1;
    res.len1 = max({ t1.len1,t2.len1,t1.suf1 + t2.pre1 });
    return res;
}
ST query(int u, int l, int r)//区间查
{
    if (tr[u].l >= l && tr[u].r <= r)return tr[u];
    ll mid = tr[u].l + tr[u].r >> 1;
    pushdown(u);
    if (l <= mid && r > mid)return merge(query(ls, l, r), query(rs, l, r));
    if (l <= mid)
        return query(ls, l, r);
    if (r > mid)
        retrun query(rs, l, r);
}
void change(int u, int l, int r, ll a)//区间改
{
    if (l > tr[u].r || r < tr[u].l)return;
    pushdown(u);
    if (l <= tr[u].l && r >= tr[u].r)
    {
        if (a < 3)tr[u].lz0 = a, cover(u);
        else tr[u].lz1 = 1, reverse(u);
        return;
    }
    change(ls, l, r, a);
    change(rs, l, r, a);
    pushup(u);
}
void jiangly()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)cin >> a[i];
    build(1, 1, n);
    for (int i = 0; i < m; i++)
    {
        int type; cin >> type >> l >> r;
        type++, l++, r++;
        if (type <= 3)change(1, l, r, type);
        else
        {
            ST res = query(1, l, r);
            nmsl;
            if (type == 4)cout << res.sum << endl;
            else cout << res.len1 << endl;
        }
    }
}
/*

*/
signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    //cout << fixed << setprecision(15);
    //cin >> T;
    while (T--)jiangly();
    return 0;
}