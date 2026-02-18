#ifndef YouklxCallbackWindowIconify
#define YouklxCallbackWindowIconify

namespace Youklx {
    void Callback::windowIconifyCallback(GLFWwindow* window, int iconified) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (const auto& callback : cb->callbacks[window]->onWindowIconify) {
                    callback(iconified != 0);
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::windowIconify(GLFWwindow* window, WindowIconifyCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onWindowIconify.push_back(callback);
    }
}

#endif // YouklxCallbackWindowIconify
