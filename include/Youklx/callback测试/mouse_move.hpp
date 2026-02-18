#ifndef YouklxCallbackMouseMove
#define YouklxCallbackMouseMove

namespace Youklx {
    void Callback::cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (const auto& callback : cb->callbacks[window]->onMouseMove) {
                    callback(xpos, ypos);
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::mouseMove(GLFWwindow* window, MouseMoveCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onMouseMove.push_back(callback);
    }
}

#endif // YouklxCallbackMouseMove
