#include <bits/stdc++.h>
#include <random>
#include <chrono>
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
// mt19937_64 gen(std::chrono::steady_clock::now().time_since_epoch().count());
// mt19937_64 gen(time(0));
int T = 1;

const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
const double eps = 1e-8;
const int N = 2e7 + 5, M = 50 + 5;
const ll mod = 998244353;

//#define int ll
//#define double long double
typedef pair<int, int> PII;
int n, m, k, l, r;
// 可持久化文艺平衡树，FHQ-Treap实现，C++版
// 一开始序列为空，实现如下操作，操作一共发生n次
// v 1 x y : 基于v版本的序列，在第x个数后插入y，生成新版本的序列
// v 2 x   : 基于v版本的序列，删除第x个数，生成新版本的序列
// v 3 x y : 基于v版本的序列，范围[x,y]所有数字翻转，生成新版本的序列
// v 4 x y : 基于v版本的序列，查询范围[x,y]所有数字的和，生成新版本的序列状况=v版本状况
// 不管什么操作，都基于某个v版本，操作完成后得到新版本的序列，但v版本不会变化
// 本题目要求强制在线，具体规则可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P5055
class FHQ {
public:
    vector<ll>key, sum;
    vector<int>lson, rson, si, rev, head;
    vector<double>priority;
    int cnt;
    FHQ() {}
    FHQ(int n) { init(n); }
    void init(int n)
    {
        srand(time(0));
        key.assign(n + 1, 0);
        sum.assign(n + 1, 0);
        lson.assign(n + 1, 0);
        rson.assign(n + 1, 0);
        si.assign(n + 1, 0);
        rev.assign(n + 1, 0);
        head.assign(n + 1, 0);
        priority.assign(n + 1, 0);
        cnt = 0;
    }
    int copy(int i) 
    {
        key[++cnt] = key[i];
        lson[cnt] = lson[i];
        rson[cnt] = rson[i];
        si[cnt] = si[i];
        rev[cnt] = rev[i];
        sum[cnt] = sum[i];
        priority[cnt] = priority[i];
        return cnt;
    }
    void up(int i) 
    {
        si[i] = si[lson[i]] + si[rson[i]] + 1;
        sum[i] = sum[lson[i]] + sum[rson[i]] + key[i];
    }
    void down(int i) 
    {
        if (rev[i]) 
        {
            if (lson[i] != 0) 
            {
                lson[i] = copy(lson[i]);
                rev[lson[i]] ^= 1;
            }
            if (rson[i] != 0) 
            {
                rson[i] = copy(rson[i]);
                rev[rson[i]] ^= 1;
            }
            swap(lson[i], rson[i]);
            rev[i] = false;
        }
    }
    void split(int l, int r, int i, int rank) 
    {
        if (i == 0)rson[l] = lson[r] = 0;
        else 
        {
            i = copy(i);
            down(i);
            if (si[lson[i]] + 1 <= rank) 
            {
                rson[l] = i;
                split(i, r, rson[i], rank - si[lson[i]] - 1);
            }
            else 
            {
                lson[r] = i;
                split(l, i, lson[i], rank);
            }
            up(i);
        }
    }
    int merge(int l, int r) 
    {
        if (l == 0 || r == 0)return l + r;
        if (priority[l] >= priority[r]) 
        {
            l = copy(l);
            down(l);
            rson[l] = merge(rson[l], r);
            up(l);
            return l;
        }
        else 
        {
            r = copy(r);
            down(r);
            lson[r] = merge(l, lson[r]);
            up(r);
            return r;
        }
    }
    void add(int v, int p, int num, int i)
    {
        split(0, 0, head[v], p);
        l = rson[0];
        r = lson[0];
        lson[0] = rson[0] = 0;
        key[++cnt] = num;
        si[cnt] = 1;
        sum[cnt] = num;
        priority[cnt] = (double)rand() / RAND_MAX;
        head[i] = merge(merge(l, cnt), r);
    }
    void del(int v, int p, int i)
    {
        split(0, 0, head[v], p);
        int lm = rson[0];
        int r = lson[0];
        split(0, 0, lm, p - 1);
        int l = rson[0];
        int m = lson[0];
        lson[0] = rson[0] = 0;
        head[i] = merge(l, r);
    }
    void reverse(int v, int x, int y, int i)
    {
        split(0, 0, head[v], y);
        int lm = rson[0];
        int r = lson[0];
        split(0, 0, lm, x - 1);
        int l = rson[0];
        int m = lson[0];
        lson[0] = rson[0] = 0;
        rev[m] ^= 1;
        head[i] = merge(merge(l, m), r);
    }
    ll query(int v, int x, int y, int i)
    {
        split(0, 0, head[v], y);
        int lm = rson[0];
        int r = lson[0];
        split(0, 0, lm, x - 1);
        int l = rson[0];
        int m = lson[0];
        lson[0] = rson[0] = 0;
        ll res = sum[m];
        head[i] = merge(merge(l, m), r);
        return res;
    }
};
void jiangly()
{
    FHQ fhq(N);
    cin >> n;
    ll last = 0;
    for (int i = 1; i <= n; i++) 
    {
        int version, op;
        ll x, y = 0;
        cin >> version >> op >> x;
        x ^= last;
        if (op != 2) 
        {
            cin >> y;
            y ^= last;
        }
        int l, m, lm, r;
        if (op == 1)fhq.add(version, x, y, i);
        else if (op == 2) fhq.del(version, x, i);
        else if (op == 3) fhq.reverse(version, x, y, i);
        else
        {
            last = fhq.query(version, x, y, i);
            cout << last << endl;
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
