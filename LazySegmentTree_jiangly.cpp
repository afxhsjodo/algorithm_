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
mt19937_64 gen(std::chrono::steady_clock::now().time_since_epoch().count());
//mt19937_64 gen(time(0));
int T = 1;
const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
const double eps = 1e-10;
const int N = 2e6 + 5, M = 13;
const ll mod = 998244353;

#define int ll
//#define double long double
typedef pair<int, int> PII;
ll n, m;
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
		cerr << " = " << a << ", \t";
		_dbg(f + 1, b...);
	}
#define dbg(...) _dbg(#__VA_ARGS__, __VA_ARGS__)
}
using namespace DBG;

//https://atcoder.jp/contests/abc426/tasks/abc426_f
//把最下面的set函数取消注释可通过该题

int ans = 0;

template<class Info, class Tag>
class LazySegmentTree
{
#define lc (u << 1)
#define rc (u << 1 | 1)
private:
	int n;
	std::vector<Info> info;
	std::vector<Tag> tag;
public:
	LazySegmentTree(int _n, Info _v = Info()) {
		init(_n, _v);
	}

	template<class T>
	LazySegmentTree(int _n, std::vector<T> _init) {
		init(_n, _init);
	}

	template<class T>
	void init(int _n, std::vector<T> _init)
	{
		n = _n;
		info.resize(4 * n + 5, Info());
		tag.resize(4 * n + 5, Tag());
		std::function<void(int, int, int)>build = [&](int u, int l, int r) -> void
			{
				if (l == r)
				{
					info[u] = _init[l];
					return;
				}
				int mid = (l + r) >> 1;
				build(lc, l, mid);
				build(rc, mid + 1, r);
				pushup(u);
			};

		build(1, 1, n);
	}

	void init(int _n, Info _v = Info()) {
		init(_n, std::vector<Info>(_n + 5, _v));
	}
	void pushup(int u) {
		info[u] = info[lc] + info[rc];
	}
	void apply(int u, const Tag& v)
	{
		info[u].apply(v);
		tag[u].apply(v);
	}
	void pushdown(int u)
	{
		apply(lc, tag[u]);
		apply(rc, tag[u]);
		tag[u] = Tag();
	}

	void update(int x, const Info& v) { update(1, 1, n, x, v); }//单点改
	void update(int u, int l, int r, int x, const Info& v) {
		if (l == r) {
			info[u] = v;
			return;
		}
		int mid = (l + r) >> 1;
		pushdown(u);
		if (x <= mid)update(lc, l, mid, x, v);
		else update(rc, mid + 1, r, x, v);
		pushup(u);
	}

	Info query(int l, int r) { return query(1, 1, n, l, r); }//区间查
	Info query(int u, int l, int r, int x, int y) {
		if (l > y || r < x)return Info();
		if (x <= l && r <= y)return info[u];
		int mid = (l + r) >> 1;
		pushdown(u);
		return query(lc, l, mid, x, y) + query(rc, mid + 1, r, x, y);
	}

	void modify(int l, int r, const Tag& v) { return modify(1, 1, n, l, r, v); }// 区间改
	void modify(int u, int l, int r, int x, int y, const Tag& v)
	{
		if (l > y || r < x)return;
		if (x <= l && r <= y)
		{
			apply(u, v);
			return;
		}
		int mid = (l + r) >> 1;
		pushdown(u);
		modify(lc, l, mid, x, y, v);
		modify(rc, mid + 1, r, x, y, v);
		pushup(u);
	}

	void debug() { cout << string(100, '-') << "\n"; debug(1, 1, n);  cout << string(100, '-') << "\n"; }
	void debug(int u, int l, int r)
	{
		dbg(l, r, u, info[u].mn, info[u].sum);
		if (l == r)return;
		int mid = l + r >> 1;
		debug(lc, l, mid);
		debug(rc, mid + 1, r);
	}

//	void set(int u, int l, int r)
//{
//	if (l == r)
//	{
//		if (info[u].mn <= 0)
//		{
//			ans += info[u].mn;
//			info[u] = { 1,INF };
//		}
//		return;
//	}
//	int mid = (l + r) >> 1;
//	pushdown(u);
//	if (info[lc].mn <= 0)set(lc, l, mid);
//	if (info[rc].mn <= 0)set(rc, mid + 1, r);
//	pushup(u);
//}

#undef lc
#undef rc
};
struct Tag
{
	int tag;
	Tag(int tag = 0) :tag(tag) {}
	void apply(Tag t)
	{
		if (t.tag)tag += t.tag;
	}
};
struct Info
{
	int sum;
	int mn;
	Info(int sum = 0, int mn = INF) : sum(sum), mn(mn) {}
	void apply(Tag t)
	{
		if (t.tag)
		{
			mn += t.tag;
		}
	}
};
Info operator+(const Info& a, const Info& b)
{
	Info c;
	c.mn = min(a.mn, b.mn);
	c.sum = a.sum + b.sum;
	return c;
}

void jiangly()
{
	cin >> n;
	vector<Info>a(n + 5);
	for (int i = 1; i <= n; i++)cin >> a[i].mn;
	LazySegmentTree<Info, Tag> st(n, a);
	//st.debug();
	cin >> m;
	while (m--)
	{
		int l, r, v; cin >> l >> r >> v;
		ans = (r - l + 1 - st.query(l, r).sum) * v;
		st.modify(l, r, -v);
		st.set(1, 1, n);
		cout << ans << endl;
		//if (m == 3)st.debug();
	}

}
/*

*/
signed main()
{
	ios::sync_with_stdio(0), cin.tie(0);
	cout << fixed << setprecision(12);
	//cin >> T;
	while (T--)jiangly();
	return 0;
}
