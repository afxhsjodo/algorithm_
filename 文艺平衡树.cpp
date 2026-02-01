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
const int N = 2e6 + 5, M = 50 + 5;
const ll mod = 998244353;

#define int ll
#define double long double
typedef pair<int, int> PII;
int n, m, k, l, r;
// 长度为n的序列，下标从1开始，一开始序列为1, 2, ..., n
// 接下来会有k个操作，每个操作给定l，r，表示从l到r范围上的所有数字翻转
// 做完k次操作后，从左到右打印所有数字
// 1 <= n, k <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3391

class FHQ {
public:
    vector<int>key;
    vector<int>lson, rson, si, rev;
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
        rev.assign(n + 1, 0);
        priority.assign(n + 1, 0);
        head = cnt = 0;
    }
    void up(int i)
    {
        si[i] = si[lson[i]] + si[rson[i]] + 1;
    }
    void down(int i)
    {
        if (rev[i])
        {
            swap(lson[i], rson[i]);
            rev[lson[i]] ^= 1;
            rev[rson[i]] ^= 1;
            rev[i] = 0;
        }
    }
    void split(int l, int r, int i, int rank)
    {
        if (i == 0) rson[l] = lson[r] = 0;
        else
        {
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
        if (l == 0 || r == 0) return l + r;
        if (priority[l] >= priority[r])
        {
            down(l);
            rson[l] = merge(rson[l], r);
            up(l);
            return l;
        }
        else
        {
            down(r);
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
    void reverse(int l, int r)
    {
        split(0, 0, head, r);
        int t1 = rson[0];
        int t2 = lson[0];
        split(0, 0, t1, l - 1);
        int t3 = rson[0];
        int t4 = lson[0];
        rev[t4] ^= 1;
        head = merge(merge(t3, t4), t2);
    }
    void inorder(int i, vector<int>& v)
    {
        if (i != 0)
        {
            down(i);
            inorder(lson[i], v);
            v.push_back(key[i]);
            inorder(rson[i], v);
        }
    }
};
void jiangly()
{
    FHQ fhq(N);
    cin >> n >> m;
    for (int i = 1; i <= n; i++)fhq.add(i);
    for (int i = 0; i < m; i++)
    {
        int l, r; cin >> l >> r;
        fhq.reverse(l, r);
    }
    vector<int>ans;
    fhq.inorder(fhq.head, ans);
    for (int i : ans)cout << i << " ";
    cout << endl;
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
