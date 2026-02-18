#ifndef YouklxMainWindowCallbackMouseMove
#define YouklxMainWindowCallbackMouseMove

namespace Youklx {
    void Window::callbackmouseMove(Callback &callback, GLFWwindow* name, Mouse &mouse) {
        callback.mouseMove(name, [&mouse](double x, double y) {
            mouse.x = x;
            mouse.y = y;
        });
    }
}

#endif // YouklxMainWindowCallbackMouseMove