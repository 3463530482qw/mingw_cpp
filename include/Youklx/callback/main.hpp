#ifndef YouklxMainCallbackMain
#define YouklxMainCallbackMain

#include <Youklx/callback/definition.hpp>

namespace Youklx {
    class Callback {
    public:
        std::map<GLFWwindow*, std::unique_ptr<WindowCallbackData>> callbacks;
        static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
        static void windowSizeCallback(GLFWwindow* window, int width, int height);
        
        // 鼠标移动喵
        void mouseMove(GLFWwindow* window, MouseMoveCallback callback);

        // 窗口大小改变喵
        void windowResize(GLFWwindow* window, WindowResizeCallback callback);

        // 为窗口初始化回调系统喵
        void setup(GLFWwindow* window);

        void remove(GLFWwindow* window);

        // 清除所有回调喵
        void clear();
        
    };
}

#include <Youklx/callback/setup.hpp>
#include <Youklx/callback/mouse_move.hpp>
#include <Youklx/callback/window_resize.hpp>

#endif // YouklxMainCallbackMain