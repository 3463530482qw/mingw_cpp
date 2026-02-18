#ifndef YouklxCallbackDefinition
#define YouklxCallbackDefinition

namespace Youklx {
    // 鼠标移动回调类型喵
    using MouseMoveCallback = std::function<void(double, double)>;

    // 鼠标点击回调类型喵
    using MouseClickCallback = std::function<void(int, int, int)>;

    // 鼠标滚动回调类型喵
    using MouseScrollCallback = std::function<void(double, double)>;

    // 窗口大小改变回调类型喵
    using WindowResizeCallback = std::function<void(int, int)>;

    // 键盘按键回调类型喵
    using KeyCallback = std::function<void(int, int, int, int)>;

    // 窗口关闭回调类型喵
    using WindowCloseCallback = std::function<void()>;

    // 窗口聚焦回调类型喵
    using WindowFocusCallback = std::function<void(bool)>;

    // 窗口位置回调类型喵
    using WindowPosCallback = std::function<void(int, int)>;

    // 窗口图标化回调类型喵
    using WindowIconifyCallback = std::function<void(bool)>;

    // 窗口刷新回调类型喵
    using WindowRefreshCallback = std::function<void()>;

    // 文件拖放回调类型喵
    using FileDropCallback = std::function<void(const char*)>;

    // 单个窗口的回调数据喵
    struct WindowCallbackData {
        std::vector<MouseMoveCallback> onMouseMove;
        std::vector<MouseClickCallback> onMouseClick;
        std::vector<MouseScrollCallback> onMouseScroll;
        std::vector<WindowResizeCallback> onWindowResize;
        std::vector<KeyCallback> onKey;
        std::vector<WindowCloseCallback> onWindowClose;
        std::vector<WindowFocusCallback> onWindowFocus;
        std::vector<WindowPosCallback> onWindowPos;
        std::vector<WindowIconifyCallback> onWindowIconify;
        std::vector<WindowRefreshCallback> onWindowRefresh;
        std::vector<FileDropCallback> onFileDrop;
    };
}

#endif // YouklxCallbackDefinition
