#ifndef YouklxMainWindowIsOpen
#define YouklxMainWindowIsOpen

namespace Youklx {
    bool Window::isOpen2(Win &name) {
        if(name.get() && glfwWindowShouldClose(name.get())) {
            // 先设置为 NULL 上下文，再销毁窗口喵
            glfwMakeContextCurrent(nullptr);
            name.reset();
            return false;
        }
        return name.get() != nullptr;
    }
}

#endif // YouklxMainWindowIsOpen