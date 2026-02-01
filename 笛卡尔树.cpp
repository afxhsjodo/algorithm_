#include"head.h"

int lson[N];
int rson[N];
void build(int n, vector<int>& a)
{
    vector<int>sta(n + 5);
    int top = 0;
    for (int i = 1; i <= n; i++)
    {
        int pos = top;
        while (pos > 0 && a[sta[pos]] > a[i])pos--;//a小的在上面，想让大的在上只需改成<
        if (pos > 0)rson[sta[pos]] = i;
        if (pos < top)lson[i] = sta[pos + 1];
        sta[++pos] = i;
        top = pos;
    }
}