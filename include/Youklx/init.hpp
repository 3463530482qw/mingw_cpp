#ifndef YouklxInit
#define YouklxInit

namespace Youklx {
    void init() {
        // OpenGL初始化喵
        if (!glfwInit()) {
            throw std::runtime_error("Youklx::Error::init::glfwInit failed.");
        }
        Youklx::window.createInit();
        glfwSwapInterval(1);
        // Glad初始化喵
        gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
        // 着色器初始化喵
        sharder_image_init();
    }
    
}

#endif // YouklxInit