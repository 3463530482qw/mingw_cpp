#ifndef YouklxCallbackKey
#define YouklxCallbackKey

namespace Youklx {
    void Callback::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (const auto& callback : cb->callbacks[window]->onKey) {
                    callback(key, scancode, action, mods);
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::key(GLFWwindow* window, KeyCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onKey.push_back(callback);
    }
}

#endif // YouklxCallbackKey
