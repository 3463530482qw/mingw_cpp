#ifndef _YoukLx_window_draw_shader_line_
#define _YoukLx_window_draw_shader_line_
GLuint lx_line_shader,lx_line_vao,lx_line_vbo;

void lxw_draw_line_shaderi() { 
    // 顶点着色器
    const char* vsSource = R"(
        #version 330 core
        layout (location = 0) in vec2 aPos;
        layout (location = 1) in vec4 aColor;
        out vec4 vertexColor;
        void main() {
            gl_Position = vec4(aPos, 0.0, 1.0);
            vertexColor = aColor;
        }
    )";
    
    // 片段着色器
    const char* fsSource = R"(
        #version 330 core
        in vec4 vertexColor;
        out vec4 FragColor;
        void main() {
            FragColor = vertexColor;
        }
    )";
    
    // 创建并编译顶点着色器
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vsSource, NULL);
    glCompileShader(vertexShader);
    

    
    // 创建并编译片段着色器
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fsSource, NULL);
    glCompileShader(fragmentShader);

    
    // 创建着色器程序
    lx_line_shader = glCreateProgram();
    glAttachShader(lx_line_shader, vertexShader);
    glAttachShader(lx_line_shader, fragmentShader);
    glLinkProgram(lx_line_shader);

    glGenVertexArrays(1, &lx_line_vao);
    glGenBuffers(1, &lx_line_vbo);
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

#endif