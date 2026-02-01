#include"head.h" 

//AVL树的实现(C++版)
 //实现一种结构，支持如下操作，要求单次调用的时间复杂度O(log n)
 //1，增加x，重复加入算多个词频
 //2，删除x，如果有多个，只删掉一个
 //3，查询x的排名，x的排名为，比x小的数的个数+1
 //4，查询数据中排名为x的数
 //5，查询x的前驱，x的前驱为，小于x的数中最大的数，不存在返回整数最小值
 //6，查询x的后继，x的后继为，大于x的数中最小的数，不存在返回整数最大值
 //所有操作的次数 <= 10^5
 //-10^7 <= x <= +10^7
 //测试链接 : https://www.luogu.com.cn/problem/P3369
 //如下实现是C++的版本，C++版本和java版本逻辑完全一样
 //提交如下代码，可以通过所有测试用例

const int N = 100001;
int cnt = 0;
int head = 0;
int key[N];
int height[N];
int lson[N];
int rson[N];
int key_count[N];
int si[N];
void up(int i)
{
    si[i] = si[lson[i]] + si[rson[i]] + key_count[i];
    height[i] = max(height[lson[i]], height[rson[i]]) + 1;
}
int leftRotate(int i)
{
    int r = rson[i];
    rson[i] = lson[r];
    lson[r] = i;
    up(i);
    up(r);
    return r;
}
int rightRotate(int i)
{
    int l = lson[i];
    lson[i] = rson[l];
    rson[l] = i;
    up(i);
    up(l);
    return l;
}
int maintain(int i)
{
    int lh = height[lson[i]];
    int rh = height[rson[i]];
    if (lh - rh > 1) 
    {
        if (height[lson[lson[i]]] >= height[rson[lson[i]]]) i = rightRotate(i);
        else 
        {
            lson[i] = leftRotate(lson[i]);
            i = rightRotate(i);
        }
    }
    else if (rh - lh > 1) {
        if (height[rson[rson[i]]] >= height[lson[rson[i]]]) i = leftRotate(i);
        else 
        {
            rson[i] = rightRotate(rson[i]);
            i = leftRotate(i);
        }
    }
    return i;
}
int add(int i, int num)
{
    if (i == 0) 
    {
        key[++cnt] = num;
        key_count[cnt] = si[cnt] = height[cnt] = 1;
        return cnt;
    }
    if (key[i] == num) key_count[i]++;
    else if (key[i] > num) lson[i] = add(lson[i], num);
    else rson[i] = add(rson[i], num);
    up(i);
    return maintain(i);
}
void add(int num)
{
    head = add(head, num);
}
int getRank(int i, int num)
{
    if (i == 0) return 0;
    if (key[i] >= num)return getRank(lson[i], num);
    else return si[lson[i]] + key_count[i] + getRank(rson[i], num);
}
int getRank(int num)
{
    return getRank(head, num) + 1;
}
int removeMostLeft(int i, int mostLeft)
{
    if (i == mostLeft)return rson[i];
    else 
    {
        lson[i] = removeMostLeft(lson[i], mostLeft);
        up(i);
        return maintain(i);
    }
}
int remove(int i, int num)
{
    if (key[i] < num)rson[i] = remove(rson[i], num);
    else if (key[i] > num) lson[i] = remove(lson[i], num);
    else 
    {
        if (key_count[i] > 1) key_count[i]--;
        else 
        {
            if (lson[i] == 0 && rson[i] == 0)return 0;
            else if (lson[i] != 0 && rson[i] == 0)i = lson[i];
            else if (lson[i] == 0 && rson[i] != 0)i = rson[i];
            else 
            {
                int mostLeft = rson[i];
                while (lson[mostLeft] != 0)mostLeft = lson[mostLeft];
                rson[i] = removeMostLeft(rson[i], mostLeft);
                lson[mostLeft] = lson[i];
                rson[mostLeft] = rson[i];
                i = mostLeft;
            }
        }
    }
    up(i);
    return maintain(i);
}
void remove(int num)
{
    if (getRank(num) != getRank(num + 1)) head = remove(head, num);
}
int index(int i, int x)
{
    if (si[lson[i]] >= x) return index(lson[i], x);
    else if (si[lson[i]] + key_count[i] < x)return index(rson[i], x - si[lson[i]] - key_count[i]);
    return key[i];
}
int index(int x)
{
    return index(head, x);
}
int pre(int i, int num)
{
    if (i == 0)return INF;
    if (key[i] >= num)return pre(lson[i], num);
    else return max(key[i], pre(rson[i], num));
}
int pre(int num)
{
    return pre(head, num);
}
int post(int i, int num)
{
    if (i == 0) return INT_MAX;
    if (key[i] <= num)return post(rson[i], num);
    else return min(key[i], post(lson[i], num));
}
int post(int num)
{
    return post(head, num);
}
void clear()
{
    memset(key + 1, 0, cnt * sizeof(int));
    memset(height + 1, 0, cnt * sizeof(int));
    memset(lson + 1, 0, cnt * sizeof(int));
    memset(rson + 1, 0, cnt * sizeof(int));
    memset(key_count + 1, 0, cnt * sizeof(int));
    memset(si + 1, 0, cnt * sizeof(int));
    cnt = 0;
    head = 0;
}
int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;cin >> n;
    for (int i = 1, op, x; i <= n; i++) {
        cin >> op >> x;
        if (op == 1) add(x);
        else if (op == 2)remove(x);
        else if (op == 3)cout << getRank(x) << endl;
        else if (op == 4)cout << index(x) << endl;        
        else if (op == 5) cout << pre(x) << endl;
        else cout << post(x) << endl;
    }
    return 0;
}