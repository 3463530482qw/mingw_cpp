#ifndef YouklxCallbackFileDrop
#define YouklxCallbackFileDrop

namespace Youklx {
    void Callback::fileDropCallback(GLFWwindow* window, int count, const char** paths) {
        try {
            Callback* cb = static_cast<Callback*>(glfwGetWindowUserPointer(window));
            if (cb && cb->callbacks.find(window) != cb->callbacks.end()) {
                for (int i = 0; i < count; ++i) {
                    for (const auto& callback : cb->callbacks[window]->onFileDrop) {
                        callback(paths[i]);
                    }
                }
            }
        } catch (...) {
            // 忽略异常喵
        }
    }

    void Callback::fileDrop(GLFWwindow* window, FileDropCallback callback) {
        if (!window || !callback) return;
        setup(window);
        callbacks[window]->onFileDrop.push_back(callback);
    }
}

#endif // YouklxCallbackFileDrop
