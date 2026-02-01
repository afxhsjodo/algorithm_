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

#define int ull
//#define double long double
typedef pair<int, int> PII;
ll n, m, k, l, r, x, y;

//https://www.luogu.com.cn/problem/P2781

struct SegmentTree
{
public:
    vector<int>lc, rc, val, lz;
    int cnt;
    static constexpr int RangeL = 1, RangeR = 1e9;//值域范围
    SegmentTree() {}
    SegmentTree(int n) { init(n); }
    void init(int n)//n应是查询次数*60，再适当调大
    {
        cnt = 1;
        int m = n * 70;
        lc.assign(m + 5, 0);
        rc.assign(m + 5, 0);
        val.assign(m + 5, 0);
        lz.assign(m + 5, 0);
    }
    int newNode()
    {
        ++cnt;
        val[cnt] = 0;
        return cnt;
    }
    void cal(int u, int v, int len)
    {
        val[u] += v * len;
        lz[u] += v;
    }
    void up(int h, int l, int r)
    {
        val[h] = val[l] + val[r];
    }
    void down(int u, int ln, int rn)
    {
        if (lz[u])
        {
            // 懒更新任务下发，确保左右子节点存在
            if (lc[u] == 0)lc[u] = newNode();
            if (rc[u] == 0)rc[u] = newNode();
            cal(lc[u], lz[u], ln);// 应用懒更新到左子节点
            cal(rc[u], lz[u], rn);// 应用懒更新到右子节点
            lz[u] = 0;
        }
    }
    
    void modify(int jobl, int jobr, int jobv, int l = RangeL, int r = RangeR, int u = 1)
    {
        if (jobl <= l && r <= jobr)
        {
            cal(u, jobv, r - l + 1);
            return;
        }
        int mid = (l + r) >> 1;
        down(u, mid - l + 1, r - mid);
        if (jobl <= mid)
        {
            if (lc[u] == 0)lc[u] = newNode();
            modify(jobl, jobr, jobv, l, mid, lc[u]);
        }
        if (jobr > mid)
        {
            if (rc[u] == 0) rc[u] = newNode();
            modify(jobl, jobr, jobv, mid + 1, r, rc[u]);
        }
        up(u, lc[u], rc[u]);
    }
    int query(int jobl, int jobr, int l = RangeL, int r = RangeR, int u = 1)
    {
        if (jobl <= l && r <= jobr)return val[u];
        int mid = (l + r) >> 1;
        down(u, mid - l + 1, r - mid);
        int ans = 0;
        if (jobl <= mid && lc[u])ans += query(jobl, jobr, l, mid, lc[u]);
        if (jobr > mid && rc[u])ans += query(jobl, jobr, mid + 1, r, rc[u]);
        return ans;
    }
};

void jiangly()
{
    cin >> n >> m;
    SegmentTree st(2e3 + 5);
    for (int i = 1; i <= m; i++)
    {
        int t, x, y, k; cin >> t;
        if (t == 1)
        {
            cin >> x >> y >> k;
            st.modify(x, y, k);
        }
        else
        {
            cin >> x >> y;
            cout << st.query(x, y) << endl;
        }
    }
}
/*

*/
signed main()
{
    //ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    //cout << fixed << setprecision(12);
    //cin >> T;
    while (T--)jiangly();
    return 0;
}