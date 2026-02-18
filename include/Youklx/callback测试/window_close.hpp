#ifndef YouklxCallbackWindowClose
#define YouklxCallbackWindowClose

namespace Youklx {
    void Callback::windowCloseCallback(GLFWwindow* window) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (const auto& callback : cb->callbacks[window]->onWindowClose) {
                    callback();
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::windowClose(GLFWwindow* window, WindowCloseCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onWindowClose.push_back(callback);
    }
}

#endif // YouklxCallbackWindowClose
