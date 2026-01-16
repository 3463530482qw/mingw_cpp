#ifndef _YoukLx_window_adjust
#define _YoukLx_window_dajust

//固定窗口喵
GLFWwindow* lxw_fixe(GLFWwindow* win)
{
    int w, h;
    glfwGetWindowSize(win, &w, &h);
    glfwSetWindowSizeLimits(win, w, h, w, h);
    printf("窗口已经固定喵\n");
    return win;
}

//解锁窗口喵
GLFWwindow* lxw_unfix(GLFWwindow* win)
{
    glfwSetWindowSizeLimits(win, GLFW_DONT_CARE, GLFW_DONT_CARE, GLFW_DONT_CARE, GLFW_DONT_CARE);
    
    printf("窗口已经解锁喵\n");
    return win;
}

//修改窗口大小喵
GLFWwindow* lxw_size(GLFWwindow* win, int w, int h)
{
    lxw_unfix(win);
    glfwSetWindowSize(win, w, h);

    glfwGetFramebufferSize(win, &w, &h);
    glViewport(0, 0, w, h);
    return win;
}

#endif