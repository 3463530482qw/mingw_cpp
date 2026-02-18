#ifndef YouklxCallbackSetup
#define YouklxCallbackSetup

namespace Youklx {
    void Callback::setup(GLFWwindow* window) {
        if (!window) return;

        // 如果窗口没有回调数据，创建一个喵
        if (callbacks.find(window) == callbacks.end()) {
            callbacks[window] = std::make_unique<WindowCallbackData>();
        }

        // 设置用户指针喵
        glfwSetWindowUserPointer(window, this);

        // 注册所有GLFW回调喵
        glfwSetCursorPosCallback(window, cursorPosCallback);
        glfwSetFramebufferSizeCallback(window, windowSizeCallback);
    }

    void Callback::remove(GLFWwindow* window) {
        callbacks.erase(window);
    }

    void Callback::clear() {
        callbacks.clear();
    }
}

#endif // YouklxCallbackSetup
