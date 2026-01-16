#ifndef _YoukLx_window_data_constant_
#define _YoukLx_window_data_constant_

struct lxw_constant{
    double w;       //宽度喵
    double h;       //高度喵
    double zoom;    //缩放喵
}lxw = {0,0,1};     //窗口常用值喵

//根据分辨率率调整缩放率喵
void lxj_zoom(int lxw_zoom)
{
    GLint sizew[4];
    glGetIntegerv(GL_VIEWPORT, sizew);
    lxw.zoom = static_cast<double>(sizew[2]) / lxw_zoom;
}


#endif