#include"head.h"

double pi = acos(-1);
int sgn(double x)  // 符号函数
{
    if (fabs(x) < eps) return 0;
    if (x < 0) return -1;
    return 1;
}
int cmp(double x, double y)  // 比较函数
{
    if (fabs(x - y) < eps) return 0;
    if (x < y) return -1;
    return 1;
}

struct Point
{
    double x, y;
    Point(){}
    Point(double x,double y):x(x),y(y){}
    Point operator + (Point b) { return Point(x + b.x, y + b.y); }
    Point operator - (Point b) { return Point(x - b.x, y - b.y); }
    Point operator * (double k) { return Point(x * k, y * k); }
    Point operator / (double k) { return Point(x / k, y / k); }
    bool operator == (Point b) { return sgn(x - b.x) == 0 && sgn(y - b.y) == 0; }
    bool operator < (Point b) { return sgn(x - b.x) < 0 || (sgn(x - b.x) == 0 && sgn(y - b.y) < 0); }
};
using P = Point;
typedef Point Vector;

double distance(Point a, Point b) { return hypot(a.x - b.x, a.y - b.y); }//两点距离

double disSqu(Point a, Point b) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y); }//两点距离的平方

double dot(Point a, Point b){return a.x * b.x + a.y * b.y;}//点积

double cross(Point a, Point b){return a.x * b.y - b.x * a.y;}//外积(叉积)AxB=|A||B|sin(C),几何意义:向量A与B张成的平行四边形的有向面积。B在A的逆时针方向为正。

double length(Point a){return sqrt(dot(a, a));}//取模

double angle(Point a, Point b){return acos(dot(a, b) / length(a) / length(b));}//计算向量夹角

double area(Point a, Point b, Point c){return cross(b - a, c - a);}//计算两个向量构成的平行四边形有向面积

Vector rotate(Vector a, double rad){return Vector(a.x * cos(rad) + a.y * sin(rad), -a.x * sin(rad) + a.y * cos(rad));}//向量A顺时针旋转C的角度

bool parallel(Vector a, Vector b) { return sgn(cross(a, b)) == 0; }//判断平行，返回1表示平行或重合

struct Line
{
    Point p1, p2;
    Line() {}
    Line(Point p1, Point p2) :p1(p1), p2(p2) {}
    Line(Point p, double angle)
    {
        p1 = p;
        if (sgn(angle - pi / 2) == 0)p2 = p1 + Point(0, 1);
        else p2 = p1 + Point(1, tan(angle));
    }
    Line(double a, double b, double c)
    {
        if (sgn(a) == 0)p1 = Point(0, -c / b), p2 = Point(1, -c / b);
        else if (sgn(b) == 0)p1 = Point(-c / a, 0), p2 = Point(-c / a, 1);
        else p1 = Point(0, -c / b), p2 = Point(1, (-c - a) / b);
    }
};
typedef Line Segment;

int point_line_relation(Point p, Line v)//点和直线关系
{
    int c = sgn(cross(p - v.p1, v.p2 - v.p1));
    if (c < 0)return 1;//p在v的右侧
    if (c > 0)return 2;//p在v的左侧
    return 0;//p在v上
}

bool on_segment(Point p, Line v){return sgn(cross(p - v.p1, v.p2-v.p1)) == 0 && sgn(dot(p - v.p1, p - v.p2)) <= 0;}//点是否在线段上

double dis_point_line(Point p, Line v){return fabs(cross(p - v.p1, v.p2 - v.p1)) / distance(v.p1, v.p2);}//点到直线的距离

Point point_line_proj(Point p, Line v)//点在直线上投影
{
    double k = dot(v.p2 - v.p1, p - v.p1) / length(v.p2 - v.p1);
    return v.p1 + (v.p2 - v.p1) * k;
}

Point point_line_symmetry(Point p, Line v)//点关于直线的对称点
{
    Point q = point_line_proj(p, v);
    return Point(2 * q.x - p.x, 2 * q.y - p.y);
}

double dis_point_seg(Point p, Segment v)//点到线段距离
{
    if (sgn(dot(p - v.p1, v.p2 - v.p1)) < 0 || sgn(dot(p - v.p2, v.p1 - v.p2)) < 0)return min(distance(p, v.p1), distance(p, v.p2));
    return dis_point_line(p, v);
}

int line_relation(Line v1, Line v2)//两直线位置关系
{
    if (sgn(cross(v1.p2 - v1.p1, v2.p2 - v2.p1) == 0))
    {
        if (point_line_relation(v1.p1, v2) == 0)return 1;//重合
        else return 0;//平行
    }
    return 2;//相交
}

Point cross_point(Point a, Point b, Point c, Point d)//两直线交点，线段1：ab，线段2：cd
{
    double s1 = cross(b - a, c - a), s2 = cross(b - a, d - a);
    return Point(c.x * s2 - d.x * s1, c.y * s2 - d.y * s1) / (s2 - s1);//此处用了除法，调用函数前应保证s1!=s2，即两直线不共线不平行
}

bool cross_segment(Point a, Point b, Point c, Point d)//两条线段是否相交，线段1：ab，线段2：cd
{
    double c1 = cross(b - a, c - a), c2 = cross(b - a, d - a), d1 = cross(d - c, a - c), d2 = cross(d - c, b - c);
    return sgn(c1) * sgn(c2) < 0 && sgn(d1) * sgn(d2) < 0;//1相交，0不相交
}

Point get_line_intersection(Point p, Vector v, Point q, Vector w)
{
    Vector u = p - q;
    double t = cross(w, u) / cross(v, w);
    return p + v * t;
}

int convex_hull(Point* p, int n, Point* ch)//凸包
{
    n = unique(p, p + n) - p;
    sort(p, p + n);
    int v = 0;
    for (int i = 0; i < n; i++)//求下凸包，如果p[i]是拐弯的，这个点不在凸包上，退回
    {
        while (v > 1 && sgn(cross(ch[v - 1] - ch[v - 2], p[i] - ch[v - 1])) <= 0)v--;//后面的ch[v-1]改成ch[v-2]也可以
        ch[v++] = p[i];
    }
    int j = v;
    for (int i = n - 2; i >= 0; i--)
    {
        while (v > j && sgn(cross(ch[v - 1] - ch[v - 2], p[i] - ch[v - 1])) <= 0)v--;//后面的ch[v-1]改成ch[v-2]也可以
        ch[v++] = p[i];
    }
    if (n > 1)v--;
    return v;
}

int rotating_calipers(int n, Point* ch)//旋转卡壳，返回距离的平方
{
    double res = 0;
    int j = 1;
    for (int i = 0; i < n; ++i) {
        while (area(ch[i], ch[i + 1], ch[j]) < area(ch[i], ch[i + 1], ch[j + 1])) j = (j + 1) % n;
        res = max(res, max(disSqu(ch[i], ch[j]), disSqu(ch[i + 1], ch[j])));
    }
    return res;
}

//无浮点极角排序
//对于有些题目给定点坐标均为整数，此时为避免浮点数的丢精度问题，可使用如下无需浮点运算的极角排序，使用时直接将 cmp 传入 sort 函数即可
int qua(P p)
{
    if (p.x > 0 && p.y >= 0)
        return 0;
    else if (p.x <= 0 && p.y > 0)
        return 1;
    else if (p.x < 0 && p.y <= 0)
        return 2;
    else
        return 3;
}
bool cmp1(P l, P r)
{
    if (qua(l) != qua(r))
        return qua(l) < qua(r);
    else
        return cross(l, r) > 0;
}

5. 多边形
5.1 三角形
5.1.1 面积
(1) 叉积
(2) 海伦公式
p = (a + b + c) / 2;
S = sqrt(p(p - a) * (p - b) * (p - c));
5.1.2 三角形四心
(1) 外心，外接圆圆心
三边中垂线交点。到三角形三个顶点的距离相等
(2) 内心，内切圆圆心
角平分线交点，到三边距离相等
(3) 垂心
三条垂线交点
(4) 重心
三条中线交点（到三角形三顶点距离的平方和最小的点，三角形内到三边距离之积最大的点）
5.2 普通多边形
通常按逆时针存储所有点
5.2.1 定义
(1) 多边形
由在同一平面且不再同一直线上的多条线段首尾顺次连接且不相交所组成的图形叫多边形
(2) 简单多边形
简单多边形是除相邻边外其它边不相交的多边形
(3) 凸多边形
过多边形的任意一边做一条直线，如果其他各个顶点都在这条直线的同侧，则把这个多边形叫做凸多边形
任意凸多边形外角和均为360°
任意凸多边形内角和为(n−2)180°
5.2.2 常用函数
(1) 求多边形面积（不一定是凸多边形）
我们可以从第一个顶点除法把凸多边形分成n − 2个三角形，然后把面积加起来。
double polygon_area(Point p[], int n)
{
    double s = 0;
    for (int i = 1; i + 1 < n; i++)
        s += cross(p[i] - p[0], p[i + 1] - p[i]);
    return s / 2;
}
(2) 判断点是否在多边形内（不一定是凸多边形）
a.射线法，从该点任意做一条和所有边都不平行的射线。交点个数为偶数，则在多边形外，为奇数，则在多边形内。
b.转角法
(3) 判断点是否在凸多边形内
只需判断点是否在所有边的左边（逆时针存储多边形）。
5.3 皮克定理
皮克定理是指一个计算点阵中顶点在格点上的多边形面积公式该公式可以表示为 :
S = a + b / 2 - 1
其中a表示多边形内部的点数，b表示多边形边界上的点数，S表示多边形的面积。
6. 圆
(1) 圆与直线交点
(2) 两圆交点
(3) 点到圆的切线
(4) 两圆公切线
(5) 两圆相交面积