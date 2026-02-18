#ifndef YouklxCallbackMain
#define YouklxCallbackMain

#include <Youklx/callback/definition.hpp>

namespace Youklx {
    class Callback {
    public:
        std::map<GLFWwindow*, std::unique_ptr<WindowCallbackData>> callbacks;

        // GLFW静态回调函数喵
        static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
        static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
        static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
        static void windowSizeCallback(GLFWwindow* window, int width, int height);
        static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
        static void windowCloseCallback(GLFWwindow* window);
        static void windowFocusCallback(GLFWwindow* window, int focused);
        static void windowPosCallback(GLFWwindow* window, int xpos, int ypos);
        static void windowIconifyCallback(GLFWwindow* window, int iconified);
        static void windowRefreshCallback(GLFWwindow* window);
        static void fileDropCallback(GLFWwindow* window, int count, const char** paths);

    public:
        // 为窗口初始化回调系统喵
        void setup(GLFWwindow* window);

        // 鼠标移动喵
        void mouseMove(GLFWwindow* window, MouseMoveCallback callback);
        // 鼠标点击喵
        void mouseClick(GLFWwindow* window, MouseClickCallback callback);
        // 鼠标滚动喵
        void mouseScroll(GLFWwindow* window, MouseScrollCallback callback);
        // 窗口大小喵
        void windowResize(GLFWwindow* window, WindowResizeCallback callback);
        // 键盘按键喵
        void key(GLFWwindow* window, KeyCallback callback);
        // 窗口关闭喵
        void windowClose(GLFWwindow* window, WindowCloseCallback callback);
        // 窗口聚焦喵
        void windowFocus(GLFWwindow* window, WindowFocusCallback callback);
        // 窗口位置喵
        void windowPos(GLFWwindow* window, WindowPosCallback callback);
        // 窗口图标化喵
        void windowIconify(GLFWwindow* window, WindowIconifyCallback callback);
        // 窗口刷新喵
        void windowRefresh(GLFWwindow* window, WindowRefreshCallback callback);
        // 文件拖放喵
        void fileDrop(GLFWwindow* window, FileDropCallback callback);

        // 移除窗口的回调喵
        void remove(GLFWwindow* window);

        // 清除所有回调喵
        void clear();
    }callback;
}

#include <Youklx/callback/setup.hpp>
#include <Youklx/callback/mouse_move.hpp>
#include <Youklx/callback/mouse_click.hpp>
#include <Youklx/callback/mouse_scroll.hpp>
#include <Youklx/callback/window_resize.hpp>
#include <Youklx/callback/key.hpp>
#include <Youklx/callback/window_close.hpp>
#include <Youklx/callback/window_focus.hpp>
#include <Youklx/callback/window_pos.hpp>
#include <Youklx/callback/window_iconify.hpp>
#include <Youklx/callback/window_refresh.hpp>
#include <Youklx/callback/file_drop.hpp>

#endif // YouklxCallbackMain
