#ifndef YouklxCallbackWindowRefresh
#define YouklxCallbackWindowRefresh

namespace Youklx {
    void Callback::windowRefreshCallback(GLFWwindow* window) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (const auto& callback : cb->callbacks[window]->onWindowRefresh) {
                    callback();
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::windowRefresh(GLFWwindow* window, WindowRefreshCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onWindowRefresh.push_back(callback);
    }
}

#endif // YouklxCallbackWindowRefresh
