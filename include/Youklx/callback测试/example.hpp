// ==================== 回调系统使用示例 ====================

/*
 * 使用示例喵
 * 编译命令：
 * g++ -m64 -g -s main.cpp -lopengl32 -lgdi32 -luser32 -o main.exe
 */

#include <Youklx/main.hpp>

// ========== 基础示例：单窗口 ==========
int basicExample() {
    Youklx::init();

    // 使用默认单例窗口
    Youklx::window.create().title("窗口喵");

    // 设置回调（只需调用一次）
    Youklx::callback.setup(Youklx::window.name.get());

    // 鼠标移动回调
    Youklx::callback.mouseMove(Youklx::window.name.get(), [](double x, double y) {
        std::cout << "鼠标位置: " << x << ", " << y << std::endl;
    });

    // 鼠标点击回调
    Youklx::callback.mouseClick(Youklx::window.name.get(), [](int button, int action, int mods) {
        if (action == GLFW_PRESS) {
            std::cout << "按下按键: " << button << std::endl;
        }
    });

    // 键盘按键回调
    Youklx::callback.key(Youklx::window.name.get(), [](int key, int scancode, int action, int mods) {
        if (action == GLFW_PRESS) {
            std::cout << "按下按键: " << key << std::endl;
        }
    });

    // 主循环
    while (Youklx::window.isOpen()) {
        Youklx::window.run();
    }

    Youklx::close();
    return 0;
}

// ========== 多窗口示例 ==========
int multiWindowExample() {
    Youklx::init();

    // 使用默认单例窗口
    Youklx::window.create().title("窗口1");
    Youklx::callback.setup(Youklx::window.name.get());

    Youklx::callback.mouseMove(Youklx::window.name.get(), [](double x, double y) {
        std::cout << "窗口1 鼠标: " << x << ", " << y << std::endl;
    });

    // 创建第二个窗口
    Youklx::Window win2;
    win2.create().title("窗口2");
    Youklx::callback.setup(win2.name.get());

    Youklx::callback.mouseMove(win2.name.get(), [](double x, double y) {
        std::cout << "窗口2 鼠标: " << x << ", " << y << std::endl;
    });

    // 主循环
    while (Youklx::window.isOpen() || win2.isOpen()) {
        if (Youklx::window.isOpen()) {
            Youklx::window.run();
        }
        if (win2.isOpen()) {
            win2.run();
        }
    }

    Youklx::close();
    return 0;
}

// ========== 完整示例 ==========
int main() {
    return basicExample();
}
