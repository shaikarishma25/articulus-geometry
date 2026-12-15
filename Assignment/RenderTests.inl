// Included beside the callbacks to exercise the same code used by GLUT.
bool MyCanvas::capture(const char* path){
    int w=_width,h=_height;
    int stride=(3*w+3)&~3;
    unsigned char* pixels=(unsigned char*)calloc(h,stride);
    if(!pixels) return false;
    render();
    glReadBuffer(GL_BACK);
    glPixelStorei(GL_PACK_ALIGNMENT,4);
    glReadPixels(0,0,w,h,GL_RGB,GL_UNSIGNED_BYTE,pixels);
    bool ok=glGetError()==GL_NO_ERROR;
    // Every untouched dot center must be visible in the initial framebuffer.
    if(!model.selected.size){
        for(int i=0;i<geo::count;i++){
            Point p=pixel(geo::grid(i));
            int x=int(round(p.x)), y=h-1-int(round(p.y));
            if(x<0 || x>=w || y<0 || y>=h){ ok=false; break; }
            auto rgb=pixels+y*stride+3*x;
            if(rgb[0]<175 || rgb[0]>205 || rgb[0]!=rgb[1] || rgb[1]!=rgb[2]) ok=false;
        }
    }
    int blues=0,reds=0,grays=0;
    for(int y=0;y<h;y++) for(int x=0;x<w;x++){
        auto p=pixels+y*stride+x*3;
        blues+=p[2]>180 && p[0]<80;
        reds+=p[0]>180 && p[2]<100;
        grays+=p[0]>175 && p[0]<205 && p[2]>175;
    }
    ok=ok && grays>300 && (model.selected.size?blues>0:blues==0);
    if(!fitting && model.selected.size) ok=ok && reds>0;
    for(int y=0;y<h;y++) for(int x=0;x<w;x++){
        auto p=pixels+y*stride+x*3;
        unsigned char r=p[0];p[0]=p[2];p[2]=r;
    }
    BITMAPINFOHEADER info{};
    info.biSize=sizeof info; info.biWidth=w; info.biHeight=h;
    info.biPlanes=1;info.biBitCount=24;
    BITMAPFILEHEADER header{};
    header.bfType=0x4d42;
    header.bfOffBits=sizeof header+sizeof info;
    header.bfSize=header.bfOffBits+stride*h;
    FILE* f=fopen(path,"wb");
    if(f){
        ok=ok && fwrite(&header,sizeof header,1,f)==1 && fwrite(&info,sizeof info,1,f)==1
              && fwrite(pixels,stride,h,f)==size_t(h);
        fclose(f);
    }else ok=false;
    free(pixels);
    return ok;
}
int MyCanvas::runTests(){
#define VERIFY(condition) do{if(!(condition)) return __LINE__;}while(0)
    auto click=[this](Point p){
        Point q=pixel(p);
        onMouseButton(GLUT_LEFT_BUTTON,GLUT_DOWN,int(round(q.x)),int(round(q.y)));
        onMouseButton(GLUT_LEFT_BUTTON,GLUT_UP,int(round(q.x)),int(round(q.y)));
    };
    VERIFY(GetModuleHandleA("glut32.dll") != nullptr);
    VERIFY(geo::count==400 && model.selected.size==0);
    VERIFY(capture(fitting?"build/02-grid.bmp":"build/01-grid.bmp"));
    if(fitting){
        onKeyboard('g',0,0); VERIFY(model.warning && !model.visible);
        click({3.5,2.5}); VERIFY(!model.selected.size);
        click({3,2}); click({3,2}); VERIFY(!model.selected.size);
        click({2,2});click({4,4});click({5,5});
        onKeyboard('G',0,0);VERIFY(!model.visible && model.warning);
        onKeyboard('c',0,0);
        Point ring[]={{3,9},{4,6},{7,3},{12,3},{16,7},{16,12},{12,16},{7,16},{4,13}};
        for(auto p:ring) click(p);
        VERIFY(model.selected.size==9 && capture("build/03-selection.bmp"));
        onKeyboard('g',0,0);
        VERIFY(model.visible && !model.ellipse && capture("build/04-circle.bmp"));
        click(ring[0]); VERIFY(!model.visible);
        onKeyboard('C',0,0); VERIFY(!model.selected.size);
        onKeyboard('e',0,0); VERIFY(model.warning);
        Point oval[]={{3,5},{6,4},{10,5},{14,7},{17,11},{16,14},{13,15},{9,14},{5,12},{2,8}};
        for(auto p:oval) click(p);
        onKeyboard('E',0,0);
        VERIFY(model.visible && model.ellipse && capture("build/05-ellipse.bmp"));
    }else{
        click({1,1}); VERIFY(!model.visible && !model.selected.size);
        onMouseButton(GLUT_LEFT_BUTTON,GLUT_DOWN,418,286);
        onMotion(480,420);
        VERIFY(model.dragging && model.visible && !model.selected.size);
        VERIFY(fabs(pixel(model.curve.center).x-418)<1e-6);
        onMouseButton(GLUT_LEFT_BUTTON,GLUT_UP,619,286);
        VERIFY(!model.dragging && model.selected.size && capture("build/01-raster.bmp"));
        onMouseButton(GLUT_LEFT_BUTTON,GLUT_DOWN,60,90);
        VERIFY(!model.visible && !model.selected.size);
        onMouseButton(GLUT_LEFT_BUTTON,GLUT_UP,150,90);
        VERIFY(model.selected.size>0);
    }
    int n=model.selected.size;
    reshape(540,500);display();
    VERIFY(model.selected.size==n && model.visible && glGetError()==GL_NO_ERROR);
    onKeyboard('c',0,0);
    VERIFY(!model.selected.size && !model.visible && !model.warning);
    return 0;
#undef VERIFY
}



