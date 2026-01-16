#ifndef _YoukLx_window_judgment_button_
#define _YoukLx_window_judgment_button_

//判断鼠标是否处于按钮范围喵
bool lxj_button(int minx,int maxx,int miny,int maxy)
{
    if(mouse.x >= minx * lxw.zoom && mouse.x <= maxx * lxw.zoom && mouse.y >= miny * lxw.zoom && mouse.y <= maxy * lxw.zoom)
        return true;
    else
        return false;
}

#endif