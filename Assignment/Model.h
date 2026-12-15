#pragma once
#include "Geometry.h"
using geo::Point;
#ifdef FITTING
const bool fitting=true;
#else
const bool fitting=false;
#endif
struct Model {
    geo::Selection selected;
    geo::Curve curve{};
    bool dragging=false, visible=false, ellipse=false;
    const char* warning=nullptr;

    void down(Point p){
        if(fitting){
            int before=selected.size;
            selected.toggle(p);
            if(selected.size!=before){visible=false; warning=nullptr;}
        }else{
            *this=Model{};
            curve.center=p;
            dragging=true;
        }
    }
    void move(Point p,bool finish){
        if(!dragging) return;
        curve.a=curve.b=geo::distance(curve.center,p);
        visible=curve.a>0;
        if(finish){
            dragging=false;
            selected.raster(curve.center,curve.a);
            if(!selected.size) warning="No grid points in range. Drag another circle.";
        }
    }
    void key(int k){
        if(k=='C') *this=Model{};
        if(!fitting || (k!='G' && k!='E')) return;
        ellipse=k=='E';
        visible=geo::fit(selected,ellipse,curve);
        warning=nullptr;
        if(!visible){
            if(selected.size<(ellipse?5:3))
                warning=ellipse?"Select at least 5 points for an ellipse.":"Select at least 3 points for a circle.";
            else warning="No stable fit. Try a more widely spread selection.";
        }
    }
};



