#include<bits/stdc++.h>
using namespace std;
const int N = 2e6 + 5;
// 文本编辑器，FHQ-Treap实现区间移动，C++版本
// 一开始文本为空，光标在文本开头，也就是1位置，请实现如下6种操作
// Move k     : 将光标移动到第k个字符之后，操作保证光标不会到非法位置
// Insert n s : 在光标处插入长度为n的字符串s，光标位置不变
// Delete n   : 删除光标后的n个字符，光标位置不变，操作保证有足够字符
// Get n      : 输出光标后的n个字符，光标位置不变，操作保证有足够字符
// Prev       : 光标前移一个字符，操作保证光标不会到非法位置
// Next       : 光标后移一个字符，操作保证光标不会到非法位置
// Insert操作时，字符串s中ASCII码在[32,126]范围上的字符一定有n个，其他字符请过滤掉
// 测试链接 : https://www.luogu.com.cn/problem/P4008

class FHQ {
public:
    vector<int>key;
    vector<int>lson, rson, si;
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
    void split(int l, int r, int i, int rank)
    {
        if (i == 0) rson[l] = lson[r] = 0;
        else
        {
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
    void move(int l, int r, int p)//[l,r]区间移动到p位置
    {
        if (p >= l && p <= r)return;
        split(0, 0, head, r);
        int t1 = lson[0];
        int t2 = rson[0];
        split(0, 0, t2, l - 1);
        int t3 = lson[0];
        int t4 = rson[0];
        split(0, 0, t4, p - 1);
        int t5 = lson[0];
        int t6 = rson[0];
        merge(merge(merge(t6, t3), t5), t1);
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
    void inorder(int i, vector<int>& v)
    {
        if (i != 0)
        {
            inorder(lson[i], v);
            v.push_back(key[i]);
            inorder(rson[i], v);
        }
    }
    void insert(int pos, int len)
    {
        split(0, 0, head, pos);
        int l = rson[0];
        int r = lson[0];
        for (int j = 1; j <= len; j++)
        {
            char ch = getchar();
            while (ch < 32 || ch > 126)
            {
                ch = getchar();
            }
            key[++cnt] = ch;
            si[cnt] = 1;
            priority[cnt] = (double)rand() / RAND_MAX;
            l = merge(l, cnt);
        }
        head = merge(l, r);
    }
    void del(int pos, int len)
    {
        split(0, 0, head, pos + len);
        int lm = rson[0];
        int r = lson[0];
        split(0, 0, lm, pos);
        int l = rson[0];
        head = merge(l, r);
    }
    void output(int pos, int len)
    {
        split(0, 0, head, pos + len);
        int lm = rson[0];
        int r = lson[0];
        split(0, 0, lm, pos);
        int l = rson[0];
        int m = lson[0];
        vector<int>ans;
        inorder(m, ans);
        head = merge(merge(l, m), r);
        for (auto j : ans)cout << (char)j;
        cout << '\n';
    }
};

signed main() {
    FHQ fhq(N);
    int pos = 0, len;
    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        string op; cin >> op;
        if (op[0] == 'P') pos--;
        else if (op[0] == 'N') pos++;
        else if (op[0] == 'M') cin >> pos;
        else if (op[0] == 'I')
        {
            cin >> len;
            fhq.insert(pos, len);
        }
        else if (op[0] == 'D')
        {
            cin >> len;
            fhq.del(pos, len);
        }
        else
        {
            cin >> len;
            fhq.output(pos, len);
        }
    }
    return 0;
}