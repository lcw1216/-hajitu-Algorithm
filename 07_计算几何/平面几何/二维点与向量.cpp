#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 二维浮点几何，eps 为绝对误差，按坐标范围调整
const double eps = 1e-9;
int sign(double x){
    return (x>eps)-(x<-eps);
}
struct Point{
    double x,y;
    Point operator+(Point b) const{return {x+b.x,y+b.y};}
    Point operator-(Point b) const{return {x-b.x,y-b.y};}
    Point operator*(double k) const{return {x*k,y*k};}
};

// 点积为 0 表示两个非零向量垂直
double dot(Point a,Point b){
    return a.x*b.x+a.y*b.y;
}

// cross(b-a,c-a) 为正表示 c 在有向直线 ab 左侧，为负在右侧
double cross(Point a,Point b){
    return a.x*b.y-a.y*b.x;
}

double dist(Point a,Point b){
    return hypot(a.x-b.x,a.y-b.y);
}

// p 是否在线段 ab 上，包含端点
bool on_segment(Point p,Point a,Point b){
    return sign(cross(b-a,p-a))==0 &&
           p.x>=min(a.x,b.x)-eps && p.x<=max(a.x,b.x)+eps &&
           p.y>=min(a.y,b.y)-eps && p.y<=max(a.y,b.y)+eps;
}

// 判断闭线段 ab 与 cd 是否相交，端点相接、共线重叠也算
bool intersect(Point a,Point b,Point c,Point d){
    if(on_segment(a,c,d) || on_segment(b,c,d)) return true;
    if(on_segment(c,a,b) || on_segment(d,a,b)) return true;
    return sign(cross(b-a,c-a))*sign(cross(b-a,d-a))<0 &&
           sign(cross(d-c,a-c))*sign(cross(d-c,b-c))<0;
}

// 点 p 到直线 ab 的距离，要求 a 和 b 不重合
double line_dist(Point p,Point a,Point b){
    return abs(cross(b-a,p-a))/dist(a,b);
}

// 点 p 到线段 ab 的最短距离，投影落在外面时取最近端点
double segment_dist(Point p,Point a,Point b){
    if(dot(p-a,b-a)<=0) return dist(p,a);
    if(dot(p-b,a-b)<=0) return dist(p,b);
    return line_dist(p,a,b);
}

// 简单多边形面积，顶点按边界顺时针或逆时针给出，O(n)
double area(const vector<Point>& p){
    double sum = 0;
    for(int i=2;i<(int)p.size();i++)
        sum += cross(p[i-1]-p[0],p[i]-p[0]);
    return abs(sum)/2;
}

// 使用示例（放在 solve 里）
// Point a{0,0},b{3,0},c{0,4};
// assert(abs(area({a,b,c})-6)<eps);
// assert(intersect(a,b,{1,-1},{1,1}));
// assert(abs(segment_dist({4,0},a,b)-1)<eps);
// assert(abs(line_dist({4,0},a,b))<eps);
