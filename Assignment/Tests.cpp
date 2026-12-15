#include "Geometry.h"
#include <stdio.h>
using namespace geo;
int main(){
    int checks=0;
#define CHECK(expr) do { ++checks; if(!(expr)){ printf("FAIL line %d: %s\n",__LINE__,#expr); return 1; } } while(0)
    Selection s;
    Curve c{};
    CHECK(count==400 && s.size==0);
    s.toggle({1.45,2}); s.toggle({20,1});
    CHECK(s.size==0);
    s.toggle({1.2,2}); CHECK(s.on[41]);
    s.toggle({1,2}); CHECK(!s.size);
    s.raster({10,10},5);
    CHECK(s.size==28 && s.on[215] && !s.on[210]);
    CHECK(fabs(s.inner-sqrt(25.0))<.001);
    CHECK(fabs(s.outer-sqrt(29.0))<.001);
    s.raster({0,0},0); CHECK(!s.size);
    s.raster({.5,.5},.01); CHECK(!s.size);
    s.raster({0,0},2); CHECK(s.size && s.on[2] && !s.on[215]);
    s.raster({0,0},100); CHECK(!s.size);
    for(int i=0;i<6;i++){
        CHECK(!fit(s,false,c) && !fit(s,true,c));
        s.toggle({double(i),double(i)});
    }
    s={};
    Point ring[]={{5,10},{10,5},{15,10},{10,15},{13,14}};
    for(auto p:ring) s.toggle(p);
    CHECK(fit(s,false,c) && distance(c.center,{10,10})<1e-8 && fabs(c.a-5)<1e-8);
    s.toggle({6,6}); CHECK(fit(s,false,c) && c.a>5 && c.a<5.5);
    for(int mode=0;mode<3;mode++){
        s={};
        Point offsets[]={{5,0},{-5,0},{3,-8},{-3,8},{3,8},{-3,-8}};
        for(auto p:offsets){
            if(mode==0) s.toggle({9+p.x,9+p.y});
            if(mode==1) s.toggle({9+p.y,9+p.x});
            if(mode==2) s.toggle({9+(p.x+p.y*.5),9+p.y*.5});
        }
        CHECK(fit(s,true,c));
        CHECK(distance(c.center,{9,9})<1e-6);
        CHECK(fabs(c.b-(mode==2?sqrt(12.5*(3+sqrt(5.))):10.))<1e-6);
        CHECK(fabs(c.a-(mode==2?sqrt(12.5*(3-sqrt(5.))):5.))<1e-6);
    }
    printf("%d geometry checks passed\n",checks);
}




