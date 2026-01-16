#ifndef _YoukLx_window_draw_shader_image_
#define _YoukLx_window_draw_shader_image_

GLuint lx_image_shader,lx_image_vao,lx_image_vbo;




void lxw_draw_image_shaderi()
{

    const char* lx_mdraw_image_shader = R"(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec2 aTexCoord;
    out vec2 TexCoord;
    void main()
    {
        gl_Position = vec4(aPos, 1.0);
        TexCoord = aTexCoord;
    }
    )";


const char* lx_xdraw_image_shader = R"(
    #version 330 core
    out vec4 FragColor;
    in vec2 TexCoord;
    uniform sampler2D ourTexture;
    uniform float alpha; // 新增：接收透明度
    void main()
    {
        // 获取纹理颜色
        vec4 texColor = texture(ourTexture, TexCoord);
        // 将纹理颜色的 Alpha 分量与传入的 alpha 相乘
        FragColor = vec4(texColor.rgb, texColor.a * alpha);
    }
    )";
    
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &lx_mdraw_image_shader, NULL);
    glCompileShader(vertexShader);


    // 片段着色器
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &lx_xdraw_image_shader, NULL);
    glCompileShader(fragmentShader);

    lx_image_shader = glCreateProgram();
    glAttachShader(lx_image_shader, vertexShader);
    glAttachShader(lx_image_shader, fragmentShader);
    glLinkProgram(lx_image_shader);


    glGenVertexArrays(1, &lx_image_vao);
    glGenBuffers(1, &lx_image_vbo);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

}

#endif