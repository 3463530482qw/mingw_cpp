#ifndef YouklxMainWindowTime
#define YouklxMainWindowTime

namespace Youklx {

    void Window::gtime2(Time &time) {

        static const auto start_time = std::chrono::high_resolution_clock::now();
    
        // 获取当前时间
        auto current_time = std::chrono::high_resolution_clock::now();
        
        // 计算时间差
        time.before = time.current;
        time.current = (std::chrono::duration_cast<std::chrono::duration<double>>(current_time - start_time)).count();
        time.difference = time.current - time.before;

    
    }

}

#endif // YouklxMainWindowTime