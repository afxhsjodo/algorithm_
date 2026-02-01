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

//#define int ll
//#define double long double
typedef pair<int, int> PII;
ll n, m, k, l, r;

//https://acm.hdu.edu.cn/submit.php?pid=4348
//标记永久化减少空间，但无叠加性的修改不可用，如重置，最大值，最小值
//总空间O(n * 4 + n * log n)


ll a[N];
struct RangePersistentST
{
public:
    vector<int>ls, rs, root;
    vector<ll>val, lz;
    int cnt, n;
    RangePersistentST() {}
    RangePersistentST(int n, int m) :n(n) { init(m); }//值域是1~n，查询m次
    void init(int m)
    {
        cnt = 0;
        int k = m * 25;
        ls.assign(k + 5, 0);
        rs.assign(k + 5, 0);
        val.assign(k + 5, 0);
        lz.assign(k + 5, 0);
        root.assign(m + 5, 0);
        root[0] = build(1, n);
    }
    int build(int l, int r)
    {
        int rt = ++cnt;
        lz[rt] = 0;
        if (l == r) {
            val[rt] = a[l];
        }
        else {
            int mid = (l + r) / 2;
            ls[rt] = build(l, mid);
            rs[rt] = build(mid + 1, r);
            val[rt] = val[ls[rt]] + val[rs[rt]];
        }
        return rt;
    }
    ll modify(int jobl, int jobr, int jobv, int ver) { return modify(jobl, jobr, jobv, 1, n, root[ver]); }
    ll modify(int jobl, int jobr, ll jobv, int l, int r, int u)
    {
        int rt = ++cnt, a = max(jobl, l), b = min(jobr, r);
        ls[rt] = ls[u];
        rs[rt] = rs[u];
        val[rt] = val[u] + jobv * (b - a + 1);
        lz[rt] = lz[u];
        if (jobl <= l && r <= jobr)lz[rt] += jobv;
        else
        {
            int mid = (l + r) / 2;
            if (jobl <= mid)
                ls[rt] = modify(jobl, jobr, jobv, l, mid, ls[rt]);
            if (jobr > mid)
                rs[rt] = modify(jobl, jobr, jobv, mid + 1, r, rs[rt]);
        }
        return rt;
    }
    ll query(int jobl, int jobr, int ver) { return query(jobl, jobr, 0, 1, n, root[ver]); }
    ll query(int jobl, int jobr, ll addHistory, int l, int r, int u)
    {
        if (jobl <= l && r <= jobr)return val[u] + addHistory * (r - l + 1);
        int mid = (l + r) / 2;
        ll ans = 0;
        if (jobl <= mid) {
            ans += query(jobl, jobr, addHistory + lz[u], l, mid, ls[u]);
        }
        if (jobr > mid) {
            ans += query(jobl, jobr, addHistory + lz[u], mid + 1, r, rs[u]);
        }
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
