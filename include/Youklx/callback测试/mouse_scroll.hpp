#ifndef YouklxCallbackMouseScroll
#define YouklxCallbackMouseScroll

namespace Youklx {
    void Callback::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (const auto& callback : cb->callbacks[window]->onMouseScroll) {
                    callback(xoffset, yoffset);
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::mouseScroll(GLFWwindow* window, MouseScrollCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onMouseScroll.push_back(callback);
    }
}

#endif // YouklxCallbackMouseScroll
