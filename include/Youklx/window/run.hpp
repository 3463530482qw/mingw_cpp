#ifndef YouklxMainWindowRun
#define YouklxMainWindowRun

namespace Youklx {
    void Window::run2(GLFWwindow* name, Size &size, Zoom &zoom, Size &resize) {

        if (resize.w != size.w || resize.h != size.h){
            if (resize.w != size.w) {
                size.w = (resize.w / zoom.w) * zoom.w;
                size.h = (size.w / zoom.w) * zoom.h;
                zoom.ratio = size.w / size.targetWidth;
            } else {
                size.h = (resize.h / zoom.h) * zoom.h;
                size.w = (size.h / zoom.h) * zoom.w;
                zoom.ratio = size.w / size.targetWidth;
            }
            resize.h = size.h;
            resize.w = size.w;
            glfwSetWindowSize(name, size.w, size.h);
            glViewport(0, 0, size.w, size.h);
        }
        // 处理所有待处理的事件
        glfwPollEvents();
            
        // 交换前后缓冲区，显示渲染内容
        glfwSwapBuffers(name);
        
        // 设置清屏颜色
        glClearColor(0, 0, 0, 1.0f);
            
        // 清除颜色缓冲区
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    }
}

#endif // YouklxMainWindowRun
