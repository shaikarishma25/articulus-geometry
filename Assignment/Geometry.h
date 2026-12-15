#pragma once
#include <math.h>

namespace geo {
const int side=20, count=side*side;
struct Point { double x,y; };
struct Curve { Point center; double a,b,angle; };
inline Point grid(int i) { return {double(i%side),double(i/side)}; }
inline double distance(Point p, Point q) { return hypot(p.x-q.x,p.y-q.y); }

struct Selection {
    bool on[count]{};
    int size=0;
    double inner=0, outer=0;

    void toggle(Point p) {
        const double hitRadius = 0.35, last = side - 1 + hitRadius;
        if(p.x < -hitRadius || p.y < -hitRadius || p.x > last || p.y > last) return;
        int i=int(round(p.y))*side+int(round(p.x));
        if(distance(grid(i),p)>hitRadius) return;
        on[i]=!on[i];
        size+=on[i]?1:-1;
    }

    void raster(Point center,double radius) {
        *this=Selection{};
        if(radius<=0) return;
        for(int i=0;i<count;i++){
            double d=distance(grid(i),center);
            if(fabs(d-radius)>.5) continue;
            on[i]=true;
            if(!size || d<inner) inner=d;
            if(d>outer) outer=d;
            ++size;
        }
    }
};

// Solve the augmented normal equations with partial pivoting.
inline bool solve(double m[5][6],int n) {
    for(int k=0;k<n;k++){
        int pivot=k;
        for(int i=k+1;i<n;i++)
            if(fabs(m[i][k])>fabs(m[pivot][k])) pivot=i;
        if(fabs(m[pivot][k])<1e-10) return false;
        for(int j=k;j<=n;j++){
            double tmp=m[k][j]; m[k][j]=m[pivot][j]; m[pivot][j]=tmp;
        }
        double d=m[k][k];
        for(int j=k;j<=n;j++) m[k][j]/=d;
        for(int i=0;i<n;i++) if(i!=k){
            double f=m[i][k];
            for(int j=k;j<=n;j++) m[i][j]-=f*m[k][j];
        }
    }
    return true;
}

// Coordinates are centered and scaled to limit roundoff.
// Ellipses use a trace-two quadratic form to remove arbitrary conic scale.
inline bool fit(const Selection& s,bool ellipse,Curve& result) {
    const int n=ellipse?5:3;
    if(s.size<n) return false;
    Point mean{};
    for(int i=0;i<count;i++) if(s.on[i]){
        mean.x+=grid(i).x/s.size;
        mean.y+=grid(i).y/s.size;
    }
    double m[5][6]{};
    const double scale=side/2.0;
    for(int i=0;i<count;i++) if(s.on[i]){
        double x=(grid(i).x-mean.x)/scale, y=(grid(i).y-mean.y)/scale;
        double row[]={x,y,1,x*x-y*y,2*x*y};
        for(int j=0;j<n;j++){
            for(int k=0;k<n;k++) m[j][k]+=row[j]*row[k];
            m[j][n]-=row[j]*(x*x+y*y);
        }
    }
    if(!solve(m,n)) return false;
    double u=ellipse?m[3][n]:0, v=ellipse?m[4][n]:0;
    double delta=hypot(u,v), det=1-delta*delta;
    if(det<1e-8) return false; // reject hyperbolas and nearly singular conics
    double dx=-m[0][n]/2, dy=-m[1][n]/2;
    double x=((1-u)*dx-v*dy)/det, y=((1+u)*dy-v*dx)/det;
    double r2=x*dx+y*dy-m[2][n];
    if(!(r2>0)) return false;
    Curve c={{mean.x+scale*x,mean.y+scale*y},
             scale*sqrt(r2/(1+delta)),scale*sqrt(r2/(1-delta)),
             delta>0?.5*atan2(v,u):0};
    if(!isfinite(c.center.x)||!isfinite(c.center.y)||
       !isfinite(c.a)||!isfinite(c.b)||!isfinite(c.angle)) return false;
    result=c;
    return true;
}
}



