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
const int N = 2e5 + 5, M = 2005;
const ll mod = 1e9 + 7;

//#define int ll
//#define double long double
typedef pair<int, int> PII;
ll n, m, k, l, r;


//P2572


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
#undef lc
#undef rc
};

struct Tag
{
	int t0, t1;
	Tag(int t0 = 0, int t1 = 0) :t0(t0), t1(t1) {}
	void apply(Tag t)
	{
		if (t.t0)
		{
			t0 = t.t0;
			t1 = 0;
		}
		else if (t.t1)
		{
			if (t0)t0 = (t0 == 1) ? 2 : 1;
			else t1 ^= 1;
		}
	}
};
struct Info
{
	int l, r;
	ll sum;
	ll pre0, pre1, suf0, suf1, len0, len1;
	Info(int l = 0, int r = 0, ll sum = 0, ll pre0 = 0, ll pre1 = 0, ll suf0 = 0, ll suf1 = 0, ll len0 = 0, ll len1 = 0)
		:l(l), r(r), sum(sum), pre0(pre0), pre1(pre1), suf0(suf0), suf1(suf1), len0(len0), len1(len1) {}
	void apply(Tag t)
	{
		if (t.t0)
		{
			int len = r - l + 1;
			sum = t.t0 == 1 ? 0 : len;
			len1 = pre1 = suf1 = t.t0 == 1 ? 0 : len;
			len0 = pre0 = suf0 = t.t0 == 1 ? len : 0;
		}
		if (t.t1)
		{
			int len = r - l + 1;
			sum = len - sum;
			swap(len0, len1), swap(pre0, pre1), swap(suf0, suf1);
		}
	}
};
Info operator+(const Info& a, const Info& b)
{
	Info c;
	c.l = a.l, c.r = b.r;
	c.sum = a.sum + b.sum;
	int ln = a.r - a.l + 1, rn = b.r - b.l + 1;
	c.pre0 = a.pre0 == ln ? a.pre0 + b.pre0 : a.pre0;
	c.suf0 = b.suf0 == rn ? b.suf0 + a.suf0 : b.suf0;
	c.len0 = max({ a.len0,b.len0,a.suf0 + b.pre0 });
	c.pre1 = a.pre1 == ln ? a.pre1 + b.pre1 : a.pre1;
	c.suf1 = b.suf1 == rn ? b.suf1 + a.suf1 : b.suf1;
	c.len1 = max({ a.len1,b.len1,a.suf1 + b.pre1 });
	return c;
}
void jiangly()
{
	cin >> n >> m;
	vector<Info>a(n + 5);
	for (int i = 1; i <= n; i++)
	{
		a[i].l = a[i].r = i;
		int t; cin >> t;
		if (t == 0)a[i].len0 = a[i].pre0 = a[i].suf0 = 1;
		else a[i].len1 = a[i].pre1 = a[i].suf1 = a[i].sum = 1;
	}
	LazySegmentTree<Info, Tag>st(n, a);
	for (int i = 0; i < m; i++)
	{
		int type; cin >> type >> l >> r;
		type++, l++, r++;
		Tag t;
		if (type <= 3)
		{
			if (type == 3)t.t1 = 1;
			else t.t0 = type;
			st.modify(l, r, t);
			//change(1, l, r, type);
		}
		else
		{
			auto res = st.query(l, r);
			if (type == 4)cout << res.sum << endl;
			else cout << res.len1 << endl;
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