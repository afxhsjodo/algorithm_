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
const int N = 2e5 + 5, M = 5e3 + 5;
const ll mod = 998244353;

//#define int ll
//#define double long double
typedef pair<int, int> PII;
ll n, m, k, l, r;

//https://acm.hdu.edu.cn/showproblem.php?pid=5919
//总空间O(n * 4 + n * log n)

int a[N];
struct PointPersistentST
{
public:
    vector<int>ls, rs, val, root;
    int cnt, n;
    PointPersistentST() {}
    PointPersistentST(int n, int m) :n(n) { init(m); }//值域是1~n，修改m次
    void init(int m)
    {
        cnt = 0;
        int k = m * 40;
        ls.assign(k + 5, 0);
        rs.assign(k + 5, 0);
        val.assign(k + 5, 0);
        root.assign(m + 5, 0);
        root[n + 1] = build(1, n);//第一个头
    }
    int build(int l, int r)
    {
        int rt = ++cnt;
        if (l == r) val[rt] = 0;//初始化节点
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
    int modify(int jobi, int jobv, int ver) { return modify(jobi, jobv, 1, n, root[ver]); }//modify会改头，请把头接好
    int modify(int jobi, int jobv, int l, int r, int u)
    {
        //先复制节点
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
    int query(int jobl, int jobr, int ver) { return query(jobl, jobr, 1, n, root[ver]); }
    int query(int jobl, int jobr, int l, int r, int u)
    {
        if (jobl <= l && r <= jobr) return val[u];
        int mid = (l + r) / 2;
        int ans = 0;
        if (jobl <= mid)
            ans += query(jobl, jobr, l, mid, ls[u]);
        if (jobr > mid)
            ans += query(jobl, jobr, mid + 1, r, rs[u]);
        return ans;
    }
    int queryKth(int jobk, int l, int r, int u) //查找区间第k个1
    {
        if (l == r)return l;
        int mid = (l + r) / 2;
        int lsize = val[ls[u]];
        if (lsize >= jobk)
            return queryKth(jobk, l, mid, ls[u]);
        else
            return queryKth(jobk - lsize, mid + 1, r, rs[u]);
    }
};
void jiangly()
{
    int cas; cin >> cas;
    for (int T = 1; T <= cas; T++)
    {
        cin >> n >> m;
        for (int i = 1; i <= n; i++)cin >> a[i];
        PointPersistentST st(n, m + 5);
        vector<int>pos(N);
        for (int i = n; i; i--)
        {
            st.root[i] = st.modify(i, 1, i + 1);
            if (pos[a[i]])st.root[i] = st.modify(pos[a[i]], -1, i);
            pos[a[i]] = i;
        }
        cout << "Case #" << T << ":";
        int lst = 0;
        for (int i = 1; i <= m; i++)
        {
            int l, r; cin >> l >> r;
            int t1 = (l + lst) % n + 1;
            int t2 = (r + lst) % n + 1;
            l = min(t1, t2), r = max(t1, t2);
            int cnt = st.query(l, r, l);
            int p = (cnt + 1) / 2;
            lst = st.queryKth(p, 1, n, st.root[l]);
            cout << " " << lst;
        }
        cout << endl;
    }

}
/*
2
5 2
2 5 2 1 2
2 3
2 4
5 2
3 3 1 5 4
2 2
4 4

*/
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    //cout << fixed << setprecision(6);
    //cin >> T;
    while (T--)jiangly();
    return 0;
}
