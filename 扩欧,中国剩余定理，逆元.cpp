#include"head.h"

int exgcd(int a, int b, int& x, int& y)//要保证入参a和b没有负数
{
	if (!b)
	{
		x = 1; y = 0;
		return a;
	}
	int d = exgcd(b, a % b, y, x);
	y -= (a / b) * x;
	return d;
}

int inver(int a, int m = mod)//求逆元
{
	int x, y;
	exgcd(a, m, x, y);
	return (x % m + m) % m;
}

int inv[N];
void init(int N)//生成连续数逆元表
{
	inv[1] = 1;
	for (int i = 2; i < N; i++)inv[i] = mod - inv[mod % i] * (mod / i) % mod;
}

//中国剩余定理，P1475
ll n, m, k, q;
ll a[N], b[N];
void solve()
{
	cin >> n;
	ll m = 1;
	ll ans = 0;
	for (int i = 0; i < n; i++)cin >> a[i] >> b[i], m *= a[i];
	for (int i = 0; i < n; i++)
	{
		ll mi = m / gcd(m, a[i]);
		ll t, x;
		exgcd(mi, a[i], t, x);
		ans = (ans + b[i] * t * mi) % m;
	}
	cout << (ans % m + m) % m;
}

//扩展中国剩余定理，不要求m互质
//ans = lcm * x + t		式1
//ans = m * y + r		式2
//得 lcm * x - m * y = r - t	使用exgcd解出特解x0
//通解 = x0 + (b/d) * n，代入式1， 更新lcm和t：
//ans = lcm * (x0 + (b/d) * n) + tail
//ans = lcm * (b/d) * n + lcm * x0 + tail
//lcm' = lcm * ( b / d )
//t' = lcm' * x0 + t
int excrt(vector<int>& m, vector<int>& r)
{
	i128 t = 0, lcm = 1;
	for (int i = 1; i <= n; i++)
	{
		i128 a = lcm, b = m[i], c = (r[i] - t + b) % b;
		i128 x = 0, y = 0;
		i128 d = exgcd(a, b, x, y);
		if (c % d)return -1;
		x *= c / d;
		i128 dx = b / d;
		x %= dx;
		x = (x + dx) % dx;//x变为最小非负特解
		i128 p = lcm * dx;
		t = (t + x * lcm % p) % p;
		lcm = p;
	}
	return t;
}
