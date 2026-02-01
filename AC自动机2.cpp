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
#define ls u << 1
#define rs u << 1 | 1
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
const int N = 2e6 + 5, M = 2023 + 5;
const ll mod = 1e9 + 7;

#define int ll
//#define double long double
typedef pair<int, int> PII;
ll n, m, k, l, r;
// 出现命中，及时报警，无须离线
// 设置fail指针时，把命中标记前移防止绕圈
int alert[N];//报警标记
struct AhoCorasick
{
    static constexpr int ALPHABET = 10;
    struct Node
    {
        int len;
        int link;
        std::array<int, ALPHABET> next;
        Node() : len{ 0 }, link{ 0 }, next{} {}
    };
    std::vector<Node> t;

    AhoCorasick() { init(); }

    void init()
    {
        t.assign(2, Node());
        t[0].next.fill(1);//哥哥板子，根节点是1下标
        t[0].len = -1;
    }

    int newNode()
    {
        t.emplace_back();
        return t.size() - 1;
    }

    int add(const std::vector<int>& a)
    {
        int p = 1;
        for (auto x : a)
        {
            if (t[p].next[x] == 0)
            {
                t[p].next[x] = newNode();
                t[t[p].next[x]].len = t[p].len + 1;
            }
            p = t[p].next[x];
        }
        alert[p] = 1;//设置命中标记
        return p;
    }

    int add(const std::string& a, char offset = '0')
    {
        std::vector<int> b(a.size());
        for (int i = 0; i < a.size(); i++)
        {
            b[i] = a[i] - offset;
        }
        return add(b);
    }

    void setFail()
    {
        std::queue<int> q;
        q.push(1);
        while (!q.empty())
        {
            int x = q.front();
            q.pop();
            for (int i = 0; i < ALPHABET; i++)
            {
                if (t[x].next[i] == 0) t[x].next[i] = t[t[x].link].next[i];
                else
                {
                    t[t[x].next[i]].link = t[t[x].link].next[i];
                    q.push(t[x].next[i]);
                }
            }
            alert[x] |= alert[t[x].link]; //命中标记前移
        }
    }

    int next(int p, int x) { return t[p].next[x]; }
    int next(int p, char c, char offset = 'a') { return next(p, (int)c - '0'); }
    int link(int p) { return t[p].link; }
    int size() { return t.size(); }
    int len(int p) {return t[p].len;}
};

AhoCorasick ac;
int dp[1305][2005][2][2];
vector<int>num;
int f(int i, int j, int free, int has)
{
    if (i == 1 && j == 0 && free == 1 && has == 0)
        int hh = 0;
    if (alert[j])return 0;
    if (i == n)return has;
    if (dp[i][j][free][has] != -1)return dp[i][j][free][has];
    int ans = 0;
    int cur = num[i];
    if (has == 0)
    {
        if (free == 0)
        {
            ans = (ans + f(i + 1, j, 1, 0)) % mod;
            for (int p = 1; p < cur; p++)ans = (ans + f(i + 1, ac.next(j, p), 1, 1)) % mod;
            ans = (ans + f(i + 1, ac.next(j, cur), 0, 1)) % mod;
        }
        else
        {
            ans = (ans + f(i + 1, j, 1, 0)) % mod;
            for (int p = 1; p < 10; p++)ans = (ans + f(i + 1, ac.next(j, p), 1, 1)) % mod;
        }
    }
    else
    {
        if (free == 0)
        {
            for (int p = 0; p < cur; p++)ans = (ans + f(i + 1, ac.next(j, p), 1, 1)) % mod;
            ans = (ans + f(i + 1, ac.next(j, cur), 0, 1)) % mod;
        }
        else
        {
            for (int p = 0; p < 10; p++)
                ans = (ans + f(i + 1, ac.next(j, p), 1, 1)) % mod;
        }
    }
    dp[i][j][free][has] = ans;
    return ans;
}

void jiangly()
{
    string s; cin >> s;
    for (auto& c : s)num.pb(c - '0');
    n = num.size();
    cin >> m;
    for (int i = 1; i <= m; i++)
    {
        string s; cin >> s;
        vector<int>num;
        for (auto& c : s)num.pb(c - '0');
        alert[ac.add(num)] = 1;
    }
    ac.setFail();
    memset(dp, -1, sizeof dp);

    cout << f(0, 1, 0, 0) << endl;
}
/*


*/
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    //cout << fixed << setprecision(4);
    //cin >> T;
    while (T--)jiangly();
    return 0;
}
