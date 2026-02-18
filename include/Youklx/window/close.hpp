#ifndef YouklxMainWindowClose
#define YouklxMainWindowClose

namespace Youklx {
    void Window::close2(Win &name) {
        //删除窗口实例喵
        glfwMakeContextCurrent(nullptr);
        name.reset();
    }
}

#endif // YouklxMainWindowClose