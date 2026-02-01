#include"head.h"

//求最大回文子串长度
//s中以i为中心回文串长度为L，在ss串里的长度将会是2L+1，回文半径将会是L+1，那么答案就是len-1
//Manacher算法的加速过程：
//当来到的中心点i：
//1，i没有被r包住，那么以i为中心直接扩展
//2，i被r包住，对称点 2 * c - i 的回文半径，在大回文区域以内，直接确定p[i] = p[2 * c - i]
//3，i被r包住，对称点 2 * c - i 的回文半径，在大回文区域以外，直接确定p[i] = r - i
//4，i被r包住，对称点 2 * c - i 的回文半径，撞线大回文区域的边界，从r之外的位置进行扩展
//时间复杂度O(n)

vector<int> manacher(const string& s)//返回以i为中心的的回文长度！！！
{
	string ss = "#";
	for (auto& c : s)
	{
		ss += c;
		ss += '#';
	}
	int n = ss.size();
	vector<int> p(n);
	for (int i = 0, c = 0, r = 0, len; i < n; i++)//c是中心，r是以c为中心的回文右边界,len是回文半径
	{
		len = r > i ? min(p[2 * c - i], r - i) : 1;
		while (i + len < n && i - len >= 0 && ss[i + len] == ss[i - len]) len++;
		if (i + len > r)
		{
			r = i + len;
			c = i;
		}
		p[i] = len - 1;//s字符串中，以i为中心的的回文长度
	}
	return p;
}

//kmp，在s中匹配p
//时间复杂度O(n+m)
void kmp()
{
	string s, p; cin >> s >> p;
	int n = s.size(), m = p.size();
	s = " " + s;
	p = " " + p;
	vector<int>ne(m + 1);//失配时的跳转位置
	//求next数组
	for (int i = 2, j = 0; i <= m; i++)
	{
		while (j && p[i] != p[j + 1]) j = ne[j];
		if (p[i] == p[j + 1]) j++;
		ne[i] = j;
	}
	// 匹配
	for (int i = 1, j = 0; i <= n; i++)
	{
		while (j && s[i] != p[j + 1]) j = ne[j];
		if (s[i] == p[j + 1]) j++;
		if (j == m)
		{
			j = ne[j];
			// 匹配成功后的逻辑
		}
	}
}


//扩展KMP模版，又称Z算法或Z函数
//给定两个字符串a、b，求出两个数组
//b与b每一个后缀串的最长公共前缀长度，z数组
//b与a每一个后缀串的最长公共前缀长度，e数组
//z[i]表示b从i开始的字符串和b从0开始的字符串的最长公共前缀长度
//e[i]表示a从i开始的字符串和b从0开始的字符串的最长公共前缀长度
//理解扩展KMP的过程:
//当来到的出发点i
//1，i没有被r包住，那么以i为出发点直接扩展
//2，i被r包住，但是前点 i - c 的扩展长度，对应在大扩展区域以内，直接确定z[i] = z[i - c]
//3，i被r包住，但是前点 i - c 的扩展长度，对应在大扩展区域以外，直接确定z[i] = r - i
//4，i被r包住，但是前点 i - c 的扩展长度，对应在大扩展区域的边界，从r之外的位置进行扩展
void zArray(const string& s, vector<int>& z)
{
	n = s.size();
	z.assign(n, 0);
	z[0] = n;
	for (int i = 1, c = 1, r = 1, len; i < n; i++)
	{
		len = r > i ? min(r - i, z[i - c]) : 0;
		while (i + len < n && s[i + len] == s[len]) len++;
		if (i + len > r)
		{
			r = i + len;
			c = i;
		}
		z[i] = len;
	}
}
void eArray(const string& a, const string& b, vector<int>& z, vector<int>& e)
{
	int n = a.size(), m = b.size();
	e.assign(n, 0);
	for (int i = 0, c = 0, r = 0, len; i < n; i++)
	{
		len = r > i ? min(r - i, z[i - c]) : 0;
		while (i + len < n && len < m && a[i + len] == b[len])len++;
		if (i + len > r)
		{
			r = i + len;
			c = i;
		}
		e[i] = len;
	}
}


class StringHash
{
private:
	using ll = long long;
	vector<ll> prefix;   // 前缀哈希数组
	vector<ll> power;    // 存储 base 的幂次
	ll base;
	ll mod;

public:
	// 初始化哈希参数，可自定义 base 和 mod,默认参数 base=131, mod=1e9+7
	explicit StringHash(const string& s, ll base = 131, ll mod = 1e9 + 7) : base(base), mod(mod)
	{
		int n = s.size();
		prefix.resize(n + 1);
		power.resize(n + 1);
		power[0] = 1; // base^0 = 1

		for (int i = 0; i < n; ++i)// 预处理前缀哈希和幂次数组
		{
			prefix[i + 1] = (prefix[i] * base % mod + s[i]) % mod;
			power[i + 1] = power[i] * base % mod;
		}
	}

	ll getHash(int left, int right)// 计算子串 s[left..right] 的哈希值（闭区间，0-based）
	{
		// 公式：hash = (prefix[right+1] - prefix[left] * power[right-left+1]) % mod
		ll res = (prefix[right + 1] - prefix[left] * power[right - left + 1] % mod) % mod;
		return res < 0 ? res + mod : res; // 保证结果非负
	}
};



class DoubleHash
{
private:
	struct SingleHash
	{
		vector<ll> prefix, power;
		ll base, mod;

		SingleHash(const string& s, ll base, ll mod) : base(base), mod(mod) // 单个哈希的初始化
		{
			int n = s.size();
			prefix.resize(n + 1);
			power.resize(n + 1);
			power[0] = 1;
			for (int i = 0; i < n; ++i)
			{
				prefix[i + 1] = (prefix[i] * base % mod + s[i]) % mod;
				power[i + 1] = (power[i] * base) % mod;
			}
		}

		ll getHash(int l, int r) // 获取单个哈希值
		{
			ll res = (prefix[r + 1] - prefix[l] * power[r - l + 1] % mod) % mod;
			return res < 0 ? res + mod : res;
		}
	};
	SingleHash h1, h2;// 使用两组不同的 base 和 mod 参数

public:
	// 构造函数（可自定义参数）
	explicit DoubleHash(const string& s,
		ll base1 = 131, ll mod1 = 1e9 + 7,
		ll base2 = 13331, ll mod2 = 1e18 + 3)
		: h1(s, base1, mod1), h2(s, base2, mod2) {}

	// 返回双哈希值（pair形式）
	pair<ll, ll> getHash(int l, int r)
	{
		return { h1.getHash(l, r), h2.getHash(l, r) };
	}
};
