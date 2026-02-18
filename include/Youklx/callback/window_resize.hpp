#ifndef YouklxCallbackWindowResize
#define YouklxCallbackWindowResize

namespace Youklx {
    void Callback::windowSizeCallback(GLFWwindow* window, int width, int height) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (const auto& callback : cb->callbacks[window]->onWindowResize) {
                    callback(width, height);
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::windowResize(GLFWwindow* window, WindowResizeCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onWindowResize.push_back(callback);
    }
}

#endif // YouklxCallbackWindowResize
