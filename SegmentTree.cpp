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
namespace DBG {
	template <class T>
	ostream& operator<<(ostream& os, const vector<T>& v) {
		os << "[ ";
		for (const auto& x : v)
			os << x << ", ";
		os << "]";
		return os;
	}

	template <class A, class B>
	ostream& operator<<(ostream& os, const map<A, B>& mp) {
		os << "{ ";
		for (const auto& [k, v] : mp)
			os << k << ":" << v << ", ";
		os << "}";
		return os;
	}

	template <class T>
	void _dbg(const char* f, T t) {
		cerr << f << " = " << t << '\n';
	}

	template <class A, class... B>
	void _dbg(const char* f, A a, B... b) {
		while (*f != ',')
			cerr << *f++;
		cerr << " = " << a << ", ";
		_dbg(f + 1, b...);
	}
#define dbg(...) _dbg(#__VA_ARGS__, __VA_ARGS__)
}
using namespace DBG;

//#define int ll
//#define double long double
typedef pair<int, int> PII;
ll n, m, k, l, r, x, y;
struct SegmentTree
{
#define ls (u<<1)
#define rs (u<<1|1)
public:
	vector<ll>val, lz;
	int n;
	SegmentTree() {}
	SegmentTree(int n) { init(n); }//值域是1~n
	SegmentTree(int n, vector<ll>a) { init(n, a); }
	void init(int n)
	{
		this->n = n;
		int m = n * 4;
		val.assign(m + 5, 0);
		lz.assign(m + 5, 0);
		function<void(int, int, int)> build = [&](int l, int r, int u)
			{
				if (l == r)val[u] = 0;
				else
				{
					int mid = (l + r) >> 1;
					build(l, mid, ls);
					build(mid + 1, r, rs);
					up(u);
				}
			};
		build(1, n, 1);
	}
	void init(int n, vector<ll>a)
	{
		this->n = n;
		int m = n * (log(n) + 1);
		val.assign(m + 5, 0);
		lz.assign(m + 5, 0);
		function<void(int, int, int)> build = [&](int l, int r, int u)
			{
				if (l == r)val[u] = a[l];
				else
				{
					int mid = (l + r) >> 1;
					build(l, mid, ls);
					build(mid + 1, r, rs);
					up(u);
				}
			};
		build(1, n, 1);
	}
	void up(int u)
	{
		val[u] = val[ls] + val[rs];
	}
	void down(int u, int ln, int rn)//ln左区间长度，rn右区间长度
	{
		if (lz[u] != 0)
		{
			calc(ls, lz[u], ln);
			calc(rs, lz[u], rn);
			lz[u] = 0;
		}
	}
	void calc(int u, ll v, int len)
	{
		val[u] += v * len;
		lz[u] += v;
	}
	void modify(int jobl, int jobr, ll jobv) { modify(jobl, jobr, jobv, 1, n, 1); }
	void modify(int jobl, int jobr, ll jobv, int l, int r, int u)
	{
		if (jobl <= l && r <= jobr)calc(u, jobv, r - l + 1);
		else
		{
			int mid = (l + r) >> 1;
			down(u, mid - l + 1, r - mid);
			if (jobl <= mid)
				modify(jobl, jobr, jobv, l, mid, ls);
			if (jobr > mid)
				modify(jobl, jobr, jobv, mid + 1, r, rs);
			up(u);
		}
	}
	ll query(int jobl, int jobr) { return query(jobl, jobr, 1, n, 1); }
	ll query(int jobl, int jobr, int l, int r, int u)
	{
		if (jobl <= l && r <= jobr) return val[u];
		int mid = (l + r) >> 1;
		down(u, mid - l + 1, r - mid);
		ll ans = 0;
		if (jobl <= mid)
			ans += query(jobl, jobr, l, mid, ls);
		if (jobr > mid)
			ans += query(jobl, jobr, mid + 1, r, rs);
		return ans;
	}
	void debug() { debug(1, n, 1); }
	void debug(int l, int r, int u)
	{
		dbg(l, r, u, val[u]);
		if (l == r)return;
		int mid = l + r >> 1;
		debug(l, mid, ls);
		debug(mid + 1, r, rs);
	}
};

void jiangly()
{
	cin >> n >> m;
	vector<ll>a(n + 5);
	for (int i = 1; i <= n; i++)cin >> a[i];
	SegmentTree st(n, a);
	//st.debug();
	for (int i = 1; i <= m; i++)
	{
		int op; cin >> op;
		if (op == 1)
		{
			ll l, r, k; cin >> l >> r >> k;
			st.modify(l, r, k);
		}
		else
		{
			int l, r; cin >> l >> r;
			cout << st.query(l, r) << endl;
		}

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