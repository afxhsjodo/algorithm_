#include"head.h"

//luogu3379
vector<int>g[N];
int depth[N];
int fa[N][22];
void init()
{
	for (int i = 1; i <= n; i++)
	{
		depth[i] = 0;
		for (int j = 0; j < 22; j++)fa[i][j] = 0;
		g[i].clear();
	}
}
void dfs(int u, int f)
{
	depth[u] = depth[f] + 1;
	fa[u][0] = f;
	for (int i = 1; i <= 21; i++)fa[u][i] = fa[fa[u][i - 1]][i - 1];
	for (int v : g[u])
	{
		if (v == f)continue;
		dfs(v, u);
	}
}
int lca(int a, int b)//倍增法
{
	if (depth[a] < depth[b])swap(a, b);
	for (int i = 21; i >= 0; i--)
		if (depth[fa[a][i]] >= depth[b])a = fa[a][i];
	if (a == b)return a;
	for (int i = 21; i >= 0; i--)
		if (fa[a][i] != fa[b][i])
		{
			a = fa[a][i];
			b = fa[b][i];
		}
	return fa[a][0];
}

void bfs(int root)//bfs写法，传入根节点,预处理fa和depth数组
{
	for (int i = 1; i <= n; i++)depth[i] = INF; //memset(depth, 0x3f, sizeof depth);
	depth[0] = 0, depth[root] = 1;
	queue<int>q;
	q.push(root);
	while (q.size())
	{
		int t = q.front();
		q.pop();
		for (int i = 0; i < g[t].size(); i++)
		{
			int j = g[t][i];
			if (depth[j] > depth[t] + 1)
			{
				depth[j] = depth[t] + 1;
				q.push(j);
				fa[j][0] = t;
				for (int k = 1; k <= 21; k++)fa[j][k] = fa[fa[j][k - 1]][k - 1];
			}
		}
	}
}

int main()
{
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int s;
	cin >> n >> m >> s;
	init();
	for (int i = 0; i < n - 1; i++)
	{
		int u, v; cin >> u >> v;
		if (u != v)g[v].pb(u), g[u].pb(v);
	}
	bfs(s);
	for (int i = 0; i < m; i++)
	{
		int u, v; cin >> u >> v;
		if (u == v)cout << u << endl;
		else cout << lca(u, v) << endl;
	}
	return T_T;
}


//下面是tarjan算法
vector<PII>query[N];
int ans[N];
int st[N];
int p[N];
int find(int x)
{
	if (p[x] != x)p[x] = find(p[x]);
	return p[x];
}
void tarjan(int u)
{
	st[u] = 1;
	for (int i = 0; i < g[u].size(); i++)
	{
		int j = g[u][i];
		if (!st[j])
		{
			tarjan(j);
			p[j] = u;
		}
	}
	for (auto i : query[u])
	{
		int t = i.x, id = i.y;
		if (st[t] == 2)ans[id] = find(t);
	}
	st[u] = 2;
}