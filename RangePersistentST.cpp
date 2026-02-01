#include <bits/stdc++.h>
#include <random>
#include <chrono>
#include<array>
using namespace std;

//#define x first
//#define y second
#define fi first
#define se second
#define pb push_back
#define __lg(x) (int)log2(x)
#define ep emplace
#define lowbit(x) (x & (-x))
#define T_T 0
#define endl "\n"
#define Endl "\n"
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
mt19937_64 gen(std::chrono::steady_clock::now().time_since_epoch().count());
//mt19937_64 gen(time(0));
int T = 1;
const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
const double eps = 1e-8;
const int N = 2e6 + 5, M = 5e3 + 5;
const ll mod = 998244353;

#define int ll
//#define double long double
typedef pair<int, int> PII;
ll n, m, k, l, r;

//总空间O(n * 4 + n * log n + m * log n)


int a[N];
struct RangePersistentST
{
public:
    vector<int>ls, rs, val, root, lz;
    int cnt, n;
    RangePersistentST() {}
    RangePersistentST(int n, int m) :n(n) { init(m); }//值域是1~n，查询m次
    void init(int m)
    {
        cnt = 0;
        int k = m * 70;
        ls.assign(k + 5, 0);
        rs.assign(k + 5, 0);
        val.assign(k + 5, 0);
        lz.assign(k + 5, 0);
        root.assign(m + 5, 0);
        root[0] = build(1, n);
    }
    int clone(int i)
    {
        int rt = ++cnt;
        ls[rt] = ls[i];
        rs[rt] = rs[i];
        val[rt] = val[i];
        lz[rt] = lz[i];
        return rt;
    }
    void up(int i)
    {
        val[i] = val[ls[i]] + val[rs[i]];
    }
    void lazy(int i, long long v, int n)
    {
        val[i] += v * n;
        lz[i] += v;
    }
    void down(int i, int ln, int rn)
    {
        if (lz[i] != 0)
        {
            ls[i] = clone(ls[i]);
            rs[i] = clone(rs[i]);
            lazy(ls[i], lz[i], ln);
            lazy(rs[i], lz[i], rn);
            lz[i] = 0;
        }
    }
    int build(int l, int r)
    {
        int rt = ++cnt;
        lz[rt] = 0;
        if (l == r)val[rt] = a[l];
        else
        {
            int mid = (l + r) / 2;
            ls[rt] = build(l, mid);
            rs[rt] = build(mid + 1, r);
            up(rt);
        }
        return rt;
    }
    int modify(int jobl, int jobr, int jobv, int ver) { return modify(jobl, jobr, jobv, 1, n, root[ver]); }
    int modify(int jobl, int jobr, int jobv, int l, int r, int i)
    {
        int rt = clone(i);
        if (jobl <= l && r <= jobr)lazy(rt, jobv, r - l + 1);
        else
        {
            int mid = (l + r) / 2;
            down(rt, mid - l + 1, r - mid);
            if (jobl <= mid)
                ls[rt] = modify(jobl, jobr, jobv, l, mid, ls[rt]);
            if (jobr > mid)
                rs[rt] = modify(jobl, jobr, jobv, mid + 1, r, rs[rt]);
            up(rt);
        }
        return rt;
    }
    int query(int jobl, int jobr, int ver) { return query(jobl, jobr, 1, n, root[ver]); }
    int query(int jobl, int jobr, int l, int r, int u)
    {
        if (jobl <= l && r <= jobr) return val[u];
        int mid = (l + r) / 2;
        down(u, mid - l + 1, r - mid);
        int ans = 0;
        if (jobl <= mid)
            ans += query(jobl, jobr, l, mid, ls[u]);
        if (jobr > mid)
            ans += query(jobl, jobr, mid + 1, r, rs[u]);
        return ans;
    }
};
void jiangly()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)cin >> a[i];
    RangePersistentST st(n + 5, m + 5);
    int t = 0;
    for (int i = 1; i <= m; i++)
    {
        char op; cin >> op;
        if (op == 'C')
        {
            int l, r, d; cin >> l >> r >> d;
            st.root[t + 1] = st.modify(l, r, d, t);
            t++;
        }
        else if (op == 'Q')
        {
            int l, r; cin >> l >> r;
            cout << st.query(l, r, t) << endl;
        }
        else if (op == 'H')
        {
            int l, r, tt; cin >> l >> r >> tt;
            cout << st.query(l, r, tt) << endl;
        }
        else
        {
            cin >> t;
        }
    }
}
/*
1
19
1 12 1 3 8 3 5 13 14 5 9 5 9 4 13 6 10 8 15
*/
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    //cout << fixed << setprecision(6);
    //cin >> T;
    while (T--)jiangly();
    return 0;
}
