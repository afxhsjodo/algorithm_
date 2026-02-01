#include"head.h"

int son[N][26], cnt[N], idx;
void insert(string str)
{
    int p = 0;
    for (int i = 0; str[i]; i++)
    {
        int u = str[i] - 'a';
        if (!son[p][u]) son[p][u] = ++idx;
        p = son[p][u];
    }
    cnt[p]++;
}
int query(string str)// 查询字符串出现的次数
{
    int p = 0;
    for (int i = 0; str[i]; i++)
    {
        int u = str[i] - 'a';
        if (!son[p][u]) return 0;
        p = son[p][u];
    }
    return cnt[p];
}

class Trie
{
public:
    static constexpr int ALPHABET = 26;
    vector<array<int, ALPHABET>>trie;
    vector<int>cnt;
    int idx;
    Trie(int n) { init(n); }
    Trie() {}
    void init(int n) { trie.assign(n + 5, array<int, ALPHABET>()); idx = 0; cnt.assign(n + 5, 0); }
    int add(string s)
    {
        int p = 0;
        for (auto& c : s)
        {
            int k = c - 'a';
            if (!trie[p][k])trie[p][k] = ++idx;
            p = trie[p][k];
            cnt[p]++;
        }
        return p;
    }
};