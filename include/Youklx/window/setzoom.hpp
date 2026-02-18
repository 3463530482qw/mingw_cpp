#ifndef YouklxMainWindowSetZoom
#define YouklxMainWindowSetZoom

namespace Youklx {
    void Window::szoom2(
        Zoom &zoom, Size &size,\
        float setzoom, float zoomW, float zoomH \
    ) {
        size.targetWidth = setzoom;
        zoom.w = zoomW;
        zoom.h = zoomH;

        GLint sizewindow[4];
        glGetIntegerv(GL_VIEWPORT, sizewindow);
        zoom.ratio = (sizewindow[2]) / size.targetWidth;
    }
}


#endif // YouklxMainWindowSetZoom