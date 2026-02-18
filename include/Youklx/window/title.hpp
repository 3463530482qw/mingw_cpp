#ifndef YouklxMainWindowTitle
#define YouklxMainWindowTitle

namespace Youklx {
    void Window::title2(GLFWwindow* name, std::string title) {
        //设置窗口高度喵
        glfwSetWindowTitle(name, title.c_str());
    }
}

#endif