#ifndef YouklxMainWindowIcon
#define YouklxMainWindowIcon

namespace Youklx {
    void Window::icon2(GLFWwindow* name, std::string path) {
        GLFWimage icon[1];
        icon[0].pixels = stbi_load(path.c_str(), &icon[0].width, &icon[0].height, 0, 4); 
        if (icon[0].pixels) {
            glfwSetWindowIcon(name, 1, icon);

            stbi_image_free(icon[0].pixels);
        } else {
            throw std::runtime_error("Icon image not found at path: " + path + ", meow!");
        }
    }
}

#endif // YouklxMainWindowIcon