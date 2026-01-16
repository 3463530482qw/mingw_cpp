#ifndef _YoukLx_window_control_mouse_
#define _YoukLx_window_control_mouse_

struct lx_mouse{
    double x;
    double y;
    int click;
    double scroll;
}mouse = {0,0,0,0};


void lx_mouse_callback(GLFWwindow* window, double xpos, double ypos) 
{
    mouse.x = xpos;
    mouse.y = ypos;
}

void lx_mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            mouse.click = 1;
        } 
        else if (action == GLFW_RELEASE) {
            mouse.click = 0;
        }
    }
    else if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        if (action == GLFW_PRESS) {
            mouse.click = 2;
        } 
        else if (action == GLFW_RELEASE) {
            mouse.click = 0;
        }
    }
}

void lx_scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    mouse.scroll = yoffset;
}
#endif