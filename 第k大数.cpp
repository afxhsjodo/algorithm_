#include <bits/stdc++.h>
#include <random>
#include <chrono>
#include<array>
using namespace std;

//#define x first
//#define y second
#define pb push_back
#define __lg(x) (int)log2(x)
#define epb emplace_back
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
const int N = 1e6 + 5, M = 305;
const ll mod = 998244353;

#define int ll
//#define double long double
typedef pair<int, int> PII;
ll n, m, k, l, r, x, y;
struct PointPersistentST
{
public:
    vector<int>ls, rs, val, root;
    int cnt, n;
    PointPersistentST() {}
    PointPersistentST(int n, int m) :n(n) { init(m); }//值域是1~n，查询m次
    void init(int m)
    {
        cnt = 0;
        int k = m * 23;
        ls.assign(k + 5, 0);
        rs.assign(k + 5, 0);
        val.assign(k + 5, 0);
        root.assign(m + 5, 0);
        root[0] = build(1, n);
    }
    int build(int l, int r)
    {
        int rt = ++cnt;
        if (l == r) val[rt] = 0;
        else
        {
            int mid = (l + r) >> 1;
            ls[rt] = build(l, mid);
            rs[rt] = build(mid + 1, r);
        }
        return rt;
    }
    void up(int u)
    {
        val[u] = val[ls[u]] + val[rs[u]];
    }
    int modify(int jobi, int jobv, int ver) { return modify(jobi, jobv, 1, n, root[ver]); }
    int modify(int jobi, int jobv, int l, int r, int u)
    {
        int rt = ++cnt;
        ls[rt] = ls[u];
        rs[rt] = rs[u];
        val[rt] = val[u];
        if (l == r)val[rt] += jobv;
        else
        {
            int mid = (l + r) >> 1;
            if (jobi <= mid)
                ls[rt] = modify(jobi, jobv, l, mid, ls[rt]);
            else
                rs[rt] = modify(jobi, jobv, mid + 1, r, rs[rt]);
            up(rt);
        }

        return rt;
    }
    int query(int jobi, int ver) { return query(jobi, 1, n, root[ver]); }
    int query(int jobi, int l, int r, int u)
    {
        if (l == r)return val[u];
        int mid = (l + r) >> 1;
        if (jobi <= mid) {
            return query(jobi, l, mid, ls[u]);
        }
        else {
            return query(jobi, mid + 1, r, rs[u]);
        }
    }
    int kth(int l, int r, int k) { return kth(k, 1, n, root[l - 1], root[r]); }
    int kth(int jobk, int l, int r, int u, int v)
    {
        if (l == r)return l;
        int lsiz = val[ls[v]] - val[ls[u]];
        int mid = (l + r) >> 1;
        if (lsiz >= jobk) {
            return kth(jobk, l, mid, ls[u], ls[v]);
        }
        else {
            return l = kth(jobk - lsiz, mid + 1, r, rs[u], rs[v]);
        }
    }
};

void jiangly()
{
    cin >> n >> m;
    vector<int>a(n + 5);
    for (int i = 1; i <= n; i++)cin >> a[i];
    PointPersistentST st(n, n);
    auto b = a;
    sort(all(b));
    for (int i = 1; i <= n; i++)
    {
        a[i] = lower_bound(all(b), a[i]) - b.begin();
    }
    for (int i = 1; i <= n; i++)
    {
        st.root[i] = st.modify(a[i], 1, i - 1);
    }
    for (int i = 1; i <= m; i++)
    {
        int l, r, k; cin >> l >> r >> k;
        int t = st.kth(l, r, k);
        cout << b[t] << endl;

    }
}
/*

*/
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    //cout << fixed << setprecision(12);
    //cin >> T;
    while (T--)jiangly();
    return 0;
}