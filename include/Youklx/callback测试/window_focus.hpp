#ifndef YouklxCallbackWindowFocus
#define YouklxCallbackWindowFocus

namespace Youklx {
    void Callback::windowFocusCallback(GLFWwindow* window, int focused) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (const auto& callback : cb->callbacks[window]->onWindowFocus) {
                    callback(focused != 0);
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::windowFocus(GLFWwindow* window, WindowFocusCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onWindowFocus.push_back(callback);
    }
}

#endif // YouklxCallbackWindowFocus
