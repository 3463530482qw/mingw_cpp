#ifndef YouklxMainWindowCallbackwinreSize
#define YouklxMainWindowCallbackwinreSize

namespace Youklx {
    void Window::callbackwinreSize(Callback &callback, GLFWwindow* name, Size &resize) {
        callback.windowResize(name, [&resize](double x, double y) {
            resize.w = x;
            resize.h = y;
        });
    }
}

#endif // YouklxMainWindowCallbackwinreSize