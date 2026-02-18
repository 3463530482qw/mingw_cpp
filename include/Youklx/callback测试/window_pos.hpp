#ifndef YouklxCallbackWindowPos
#define YouklxCallbackWindowPos

namespace Youklx {
    void Callback::windowPosCallback(GLFWwindow* window, int xpos, int ypos) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (const auto& callback : cb->callbacks[window]->onWindowPos) {
                    callback(xpos, ypos);
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::windowPos(GLFWwindow* window, WindowPosCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onWindowPos.push_back(callback);
    }
}

#endif // YouklxCallbackWindowPos
