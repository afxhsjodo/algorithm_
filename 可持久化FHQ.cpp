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
const int N = 3e7 + 5, M = 50 + 5;
const ll mod = 998244353;

typedef pair<int, int> PII;
int n, m, k, l, r;
// 认为一开始是0版本的树，为空树，实现如下操作，操作一共发生n次
// v 1 x : 基于v版本的树，增加一个x，生成新版本的树
// v 2 x : 基于v版本的树，删除一个x，生成新版本的树
// v 3 x : 基于v版本的树，查询x的排名，生成新版本的树状况=v版本状况
// v 4 x : 基于v版本的树，查询数据中排名为x的数，生成新版本的树状况=v版本状况
// v 5 x : 基于v版本的树，查询x的前驱，生成新版本的树状况=v版本状况
// v 6 x : 基于v版本的树，查询x的后继，生成新版本的树状况=v版本状况
// 不管什么操作，都基于某个v版本，操作完成后得到新版本的树，但v版本不会变化
// 如果x的前驱不存在，返回-2^31 + 1，如果x的后继不存在，返回+2^31 - 1
// 1 <= n <= 5 * 10^5
// -10^9 <= x <= +10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3835

class FHQ
{
public:
    vector<int>key, lson, rson, si, head;
    vector<double>priority;
    int cnt;
    FHQ() {}
    FHQ(int n) { init(n); }
    void init(int n)
    {
        srand(time(0));
        key.assign(n + 1, 0);
        lson.assign(n + 1, 0);
        rson.assign(n + 1, 0);
        si.assign(n + 1, 0);
        head.assign(n + 1, 0);
        priority.assign(n + 1, 0);
        cnt = 0;
    }
    int copy(int i)
    {
        ++cnt;
        key[cnt] = key[i];
        lson[cnt] = lson[i];
        rson[cnt] = rson[i];
        si[cnt] = si[i];
        priority[cnt] = priority[i];
        return cnt;
    }
    void up(int i)
    {
        si[i] = si[lson[i]] + si[rson[i]] + 1;
    }
    void split(int l, int r, int i, int num)
    {
        if (i == 0) rson[l] = lson[r] = 0;
        else
        {
            i = copy(i);
            if (key[i] <= num)
            {
                rson[l] = i;
                split(i, r, rson[i], num);
            }
            else
            {
                lson[r] = i;
                split(l, i, lson[i], num);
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
            rson[l] = merge(rson[l], r);
            up(l);
            return l;
        }
        else
        {
            r = copy(r);
            lson[r] = merge(l, lson[r]);
            up(r);
            return r;
        }
    }
    void add(int v, int i, int num)
    {
        split(0, 0, i, num);
        int l = rson[0];
        int r = lson[0];
        lson[0] = rson[0] = 0;
        ++cnt;
        key[cnt] = num;
        si[cnt] = 1;
        priority[cnt] = (double)rand() / RAND_MAX;
        head[v] = merge(merge(l, cnt), r);
    }
    void remove(int v, int i, int num)
    {
        split(0, 0, i, num);
        int lm = rson[0];
        int r = lson[0];
        split(0, 0, lm, num - 1);
        int l = rson[0];
        int m = lson[0];
        lson[0] = rson[0] = 0;
        head[v] = merge(merge(l, merge(lson[m], rson[m])), r);
    }
    int small(int i, int num)
    {
        if (i == 0) return 0;
        if (key[i] >= num) return small(lson[i], num);
        else return si[lson[i]] + 1 + small(rson[i], num);
    }
    int index(int i, int x)
    {
        if (si[lson[i]] >= x)return index(lson[i], x);
        else if (si[lson[i]] + 1 < x)return index(rson[i], x - si[lson[i]] - 1);
        else return key[i];
    }
    int pre(int i, int num)
    {
        if (i == 0) return INT_MIN + 1;
        if (key[i] >= num)return pre(lson[i], num);
        else return max(key[i], pre(rson[i], num));
    }
    int post(int i, int num)
    {
        if (i == 0)return INT_MAX;
        if (key[i] <= num)return post(rson[i], num);
        else return min(key[i], post(lson[i], num));
    }
};

void jiangly()
{
    cin >> n;
    FHQ fhq(N);
    for (int i = 1; i <= n; ++i)
    {
        int version, op, x;
        cin >> version >> op >> x;
        if (op == 1) fhq.add(i, fhq.head[version], x);
        else if (op == 2) fhq.remove(i, fhq.head[version], x);
        else
        {
            fhq.head[i] = fhq.head[version];
            if (op == 3) cout << fhq.small(fhq.head[i], x) + 1 << "\n";
            else if (op == 4) cout << fhq.index(fhq.head[i], x) << "\n";
            else if (op == 5) cout << fhq.pre(fhq.head[i], x) << "\n";
            else cout << fhq.post(fhq.head[i], x) << "\n";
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
