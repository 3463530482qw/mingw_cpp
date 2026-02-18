#ifndef YouklxCallbackMouseClick
#define YouklxCallbackMouseClick

namespace Youklx {
    void Callback::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (const auto& callback : cb->callbacks[window]->onMouseClick) {
                    callback(button, action, mods);
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::mouseClick(GLFWwindow* window, MouseClickCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onMouseClick.push_back(callback);
    }
}

#endif // YouklxCallbackMouseClick
