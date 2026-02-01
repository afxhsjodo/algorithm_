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
const int N = 1e5 + 5, M = 50 + 5;
const ll mod = 998244353;

#define int ll
#define double long double
typedef pair<int, int> PII;
int n, m, k, l, r;
// FHQ-Treap，不用词频压缩，FHQ-Treap最常规的实现，C++版
// 实现一种结构，支持如下操作，要求单次调用的时间复杂度O(log n)
// 1，增加x，重复加入算多个词频
// 2，删除x，如果有多个，只删掉一个
// 3，查询x的排名，x的排名为，比x小的数的个数+1
// 4，查询数据中排名为x的数
// 5，查询x的前驱，x的前驱为，小于x的数中最大的数，不存在返回整数最小值
// 6，查询x的后继，x的后继为，大于x的数中最小的数，不存在返回整数最大值
// 所有操作的次数 <= 10^5
// -10^7 <= x <= +10^7
// 测试链接 : https://www.luogu.com.cn/problem/P3369
class FHQ
{
public:
    vector<int>key, lson, rson, si;
    vector<double>priority;
    int head, cnt;
    FHQ() {}
    FHQ(int n) { init(n); }
    void init(int n)
    {
        srand(time(0));
        key.assign(n + 1, 0);
        lson.assign(n + 1, 0);
        rson.assign(n + 1, 0);
        si.assign(n + 1, 0);
        priority.assign(n + 1, 0);
        head = cnt = 0;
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
        if (l == 0 || r == 0) return l + r;
        if (priority[l] >= priority[r])
        {
            rson[l] = merge(rson[l], r);
            up(l);
            return l;
        }
        else
        {
            lson[r] = merge(l, lson[r]);
            up(r);
            return r;
        }
    }
    void add(int num)
    {
        split(0, 0, head, num);
        key[++cnt] = num;
        si[cnt] = 1;
        priority[cnt] = (double)rand() / RAND_MAX;
        head = merge(merge(rson[0], cnt), lson[0]);
    }
    void remove(int num)
    {
        split(0, 0, head, num);
        int lm = rson[0];
        int r = lson[0];
        split(0, 0, lm, num - 1);
        int l = rson[0];
        int m = lson[0];
        head = merge(merge(l, merge(lson[m], rson[m])), r);
    }
    int getRank(int num)
    {
        split(0, 0, head, num - 1);
        int ans = si[rson[0]] + 1;
        head = merge(rson[0], lson[0]);
        return ans;
    }
    int index(int i, int x)
    {
        if (si[lson[i]] >= x) return index(lson[i], x);
        else if (si[lson[i]] + 1 < x) return index(rson[i], x - si[lson[i]] - 1);
        else return key[i];
    }
    int index(int x) //查询数据中排名为x的数
    {
        if (x > si[head])return INF;//不存在
        return index(head, x);
    }
    int pre(int i, int num)
    {
        if (i == 0) return -INF;
        if (key[i] >= num) return pre(lson[i], num);
        else return max(key[i], pre(rson[i], num));
    }
    int pre(int num) { return pre(head, num); }
    int post(int i, int num)
    {
        if (i == 0) return INF;
        if (key[i] <= num)return post(rson[i], num);
        else return min(key[i], post(lson[i], num));
    }
    int post(int num) { return post(head, num); }
};

void jiangly()
{
    int n; cin >> n;
    FHQ fhq(n + 5);
    for (int i = 1, op, x; i <= n; i++)
    {
        cin >> op >> x;
        if (op == 1) fhq.add(x);
        else if (op == 2)fhq.remove(x);
        else if (op == 3)cout << fhq.getRank(x) << endl;
        else if (op == 4)cout << fhq.index(x) << endl;
        else if (op == 5)cout << fhq.pre(x) << endl;
        else cout << fhq.post(x) << endl;
    }
}
/*
1
4 2
8 13 6 1
9 15 14 4

28
*/
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    //cout << fixed << setprecision(15);
    //cin >> T;
    while (T--)jiangly();
    return 0;
}
