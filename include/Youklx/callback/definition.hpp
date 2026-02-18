#ifndef YouklxMainCallbackDefinition
#define YouklxMainCallbackDefinition

namespace Youklx {
    // 鼠标移动回调类型喵
    using MouseMoveCallback = std::function<void(double, double)>;
    // 窗口大小改变回调类型喵
    using WindowResizeCallback = std::function<void(int, int)>;


    // 单个窗口的回调数据喵
    struct WindowCallbackData {
        std::vector<MouseMoveCallback> onMouseMove;
        std::vector<WindowResizeCallback> onWindowResize;
    };
}

#endif // YouklxMainCallbackDefinition