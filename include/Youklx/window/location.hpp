#ifndef YouklxMainWindowLocation
#define YouklxMainWindowLocation

namespace Youklx {
    void Window::location2(GLFWwindow* name, int x, int y, int choose) {
        int windowWidth, windowHeight;
        glfwGetWindowSize(name, &windowWidth, &windowHeight);
        if(choose == 0) {
            glfwSetWindowPos(name, x, y);
        } else {
            int screenWidth, screenHeight;
            glfwGetMonitorWorkarea(glfwGetPrimaryMonitor(), nullptr, nullptr, &screenWidth, &screenHeight);
            if(choose == 1) {
                // 居中喵
                int xPos = (screenWidth - windowWidth) / 2;
                int yPos = (screenHeight - windowHeight) / 2;
                glfwSetWindowPos(name, xPos, yPos);
            } else {
                throw std::runtime_error("path:<Youklx/window/location.hpp>erro:Implement it yourself ばか, meow.");
            }
            
        }
        
    }
}

#endif // YouklxMainWindowLocation