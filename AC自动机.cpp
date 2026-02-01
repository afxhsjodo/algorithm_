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
const ll mod = 998244353;

#define int ll
//#define double long double
typedef pair<int, int> PII;
ll n, m, k, l, r;

//注意根节点是1
//注意add完后要setFail
struct AhoCorasick
{
    static constexpr int ALPHABET = 26;
    struct Node
    {
        int len;
        int link;
        std::array<int, ALPHABET> next;
        Node() : len{0}, link{0}, next{} {}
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
        return p;
    }

    int add(const std::string& a, char offset = 'a')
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
        }
    }

    vector<int>time;
    vector<vector<int>>g;
    void dfs(int u, int fa)
    {
        for (auto v : g[u])
        {
            if (v == fa)continue;
            dfs(v, u);
            time[u] += time[v];
        }
    }
    void count(string& s)//统计文章s，根据fail指针建立反图
    {
        int cnt = t.size();
        time.assign(cnt + 5, 0);
        g.assign(cnt + 5, vector<int>());
        int u = 1;
        for (auto c : s)
        {
            u = next(u, c);
            time[u]++;
        }
        for (int i = 1; i < cnt; i++)g[link(i)].pb(i);
        dfs(0, -1);
    }

    int next(int p, int x) { return t[p].next[x]; }
    int next(int p, char c, char offset = 'a') { return next(p, (int)c - 'a'); }
    int link(int p) { return t[p].link; }
    int size() { return t.size(); }
    int len(int p) {return t[p].len;}
    /*
    add完setFail()!!!!!!!!!!
    add完setFail()!!!!!!!!!!
    add完setFail()!!!!!!!!!!
    */
};

void jiangly()
{
    cin >> n;
    AhoCorasick ac;
    vector<int>ve;
    for (int i = 1; i <= n; i++)
    {
        string s; cin >> s;
        ve.pb(ac.add(s));
    }
    ac.setFail();
    string s; cin >> s;
    ac.count(s);

    for (auto& end : ve)cout << ac.time[end] << endl;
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
