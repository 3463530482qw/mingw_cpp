#ifndef YouklxMainWindowDefinition
#define YouklxMainWindowDefinition

namespace Youklx {

    struct GLFWwindowDeleter {
        void operator()(GLFWwindow* window) {
            if (window) {
                glfwDestroyWindow(window);
            }
        }
    };

    using Win = std::unique_ptr<GLFWwindow, GLFWwindowDeleter>;

    GLFWwindow* DefaultContext;

}

#endif // YouklxMainWindowDefinition