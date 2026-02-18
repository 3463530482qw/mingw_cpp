#ifndef YouklxMainWindowCreate
#define YouklxMainWindowCreate

namespace Youklx {

    void Window::create2(Win &name, const Zoom &zoom, Size &size, Size &resize, int w, int h, int x, int y, std::string title) {
        // 获取主窗显示器喵
        GLFWmonitor* monitor = glfwGetPrimaryMonitor();

        // 获取窗口模式喵
        const GLFWvidmode* mode = glfwGetVideoMode(monitor);

        GLFWwindow* raw_win = nullptr;

        // 设置窗口大小喵
        if(w == 0 && h == 0) {
            (mode->width) > (((mode->height)) << 1) ? \
            (mode->width) > mode->height + (((mode->height)) >> 2) ? \
            w = (mode->width) >> 3, h = (mode->height) >> 3 : \
            w = (mode->height) >> 3, h = (mode->width) >> 3 : \
            (mode->height) > mode->width + (((mode->width)) >> 2) ? \
            w = (mode->height) >> 3, h = (mode->width) >> 3 : \
            w = (mode->width) >> 3, h = (mode->height) >> 3;

            for(int i = 0; i < 2; i++) {
                (mode->width) > (((mode->height)) << 1) ? \
                w = (h = ((int)((h ^ (mode->width)) * 0.8)) << 1) / zoom.w * zoom.h :\
                w = (h = ((int)((h ^ (mode->height)) * 0.8)) << 1) / zoom.w * zoom.h;

                (h + (h >> 3)) > mode->width ? \
                w = (h = ((int)((h >> 2) + (h >> 3)))) / zoom.w * zoom.h : true;
                ((h << 1) + (h >> 3)) < mode->width ? \
                w = (h = ((int)(h + (h >> 2) + (h >> 3)))) / zoom.w * zoom.h : true;
            }
            if(w <= 0 || h <= 0 || w > mode->height || h > mode->width) {
                throw std::runtime_error("path:<Youklx/window/creat.hpp>erro:zako~ What kind of weird thing are you using to run code, meow!");
            }
            size.w = h, size.h = w;
            resize = size;
            // 生成窗口喵
            raw_win = glfwCreateWindow(h, w, title.c_str(), nullptr, nullptr);
        } else {
            size.w = w, size.h = h;
            resize = size;
            // 生成窗口喵
            raw_win = glfwCreateWindow(w, h, title.c_str(), nullptr, nullptr);
        }

        DefaultContext = raw_win;

        Win win(raw_win); // 使用智能指针包装喵

        name = std::move(win); //移动窗口id喵
        if(x == 0 && y == 0) {
            Window::location2(name.get(), 0, 0, 1); //窗口居中喵
        } else {
            Window::location2(name.get(), x, y, 0);
        }
        

        glfwMakeContextCurrent(name.get()); //设置上下文喵

        
    }

    void Window::create3(Win &name, const Zoom &zoom, Size &size, Size &resize, GLFWwindow* context, int w, int h, int x, int y, std::string title) {
        // 获取主窗显示器喵
        GLFWmonitor* monitor = glfwGetPrimaryMonitor();

        // 获取窗口模式喵
        const GLFWvidmode* mode = glfwGetVideoMode(monitor);

        GLFWwindow* raw_win = nullptr;
        // 设置窗口大小喵
        if(w == 0 && h == 0) {
            (mode->width) > (((mode->height)) << 1) ? \
            (mode->width) > mode->height + (((mode->height)) >> 2) ? \
            w = (mode->width) >> 3, h = (mode->height) >> 3 : \
            w = (mode->height) >> 3, h = (mode->width) >> 3 : \
            (mode->height) > mode->width + (((mode->width)) >> 2) ? \
            w = (mode->height) >> 3, h = (mode->width) >> 3 : \
            w = (mode->width) >> 3, h = (mode->height) >> 3;

            for(int i = 0; i < 2; i++) {
                (mode->width) > (((mode->height)) << 1) ? \
                w = (h = ((int)((h ^ (mode->width)) * 0.8)) << 1) / zoom.w * zoom.h :\
                w = (h = ((int)((h ^ (mode->height)) * 0.8)) << 1) / zoom.w * zoom.h;

                (h + (h >> 3)) > mode->width ? \
                w = (h = ((int)((h >> 2) + (h >> 3)))) / zoom.w * zoom.h : true;
                ((h << 1) + (h >> 3)) < mode->width ? \
                w = (h = ((int)(h + (h >> 2) + (h >> 3)))) / zoom.w * zoom.h : true;
            }
            if(w <= 0 || h <= 0 || w > mode->height || h > mode->width) {
                throw std::runtime_error("path:<Youklx/window/creat.hpp>erro:zako~ What kind of weird thing are you using to run code, meow!");
            }
            size.w = h, size.h = w;
            resize = size;
            // 生成窗口喵
            raw_win = glfwCreateWindow(h, w, title.c_str(), nullptr, nullptr);
        } else {
            size.w = w, size.h = h;
            resize = size;
            // 生成窗口喵
            raw_win = glfwCreateWindow(w, h, title.c_str(), nullptr, nullptr);
        }

        Win win(raw_win); // 使用智能指针包装喵

        name = std::move(win); //移动窗口id喵

        if(x == 0 && y == 0) {
            Window::location2(name.get(), 0, 0, 1); //窗口居中喵
        } else {
            Window::location2(name.get(), x, y, 0);
        }

        glfwMakeContextCurrent(name.get()); //设置上下文喵

        
    }
}

#endif // YouklxMainWindowCreate