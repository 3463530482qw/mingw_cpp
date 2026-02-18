#ifndef YouklxMainShaderImage
#define YouklxMainShaderImage

namespace Youklx {
    void sharder_image_init()
    {

        const char* sharder_image_init_vertex = R"(
            #version 330 core
            layout (location = 0) in vec3 aPos;         
            layout (location = 1) in vec2 aTexCoord;
            layout (location = 2) in vec4 aTexColor;
            out vec2 TexCoord;
            out vec4 TexColor;
            void main()
            {
                gl_Position = vec4(aPos, 1.0);
                TexCoord = aTexCoord;
                TexColor = aTexColor;
            }
        )";


        const char* sharder_image_init_fragment = R"(
            #version 330 core
            in vec2 TexCoord;
            in vec4 TexColor;
            uniform sampler2D ourTexture; // 声明纹理采样器

            out vec4 FragColor; 

            void main()
            {
                vec4 textureColor = texture(ourTexture, TexCoord);

                textureColor.r = 0.00392 * (textureColor.r + 0.00001);
                textureColor.g = 0.00392 * (textureColor.g + 0.00001);
                textureColor.b = 0.00392 * (textureColor.b + 0.00001);

                FragColor = textureColor * TexColor; 
            }
        )";
        
        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, &sharder_image_init_vertex, NULL);
        glCompileShader(vertexShader);


        // 片段着色器
        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, &sharder_image_init_fragment, NULL);
        glCompileShader(fragmentShader);

        shader.data[0].shader = glCreateProgram();
        glAttachShader(shader.data[0].shader, vertexShader);
        glAttachShader(shader.data[0].shader, fragmentShader);
        glLinkProgram(shader.data[0].shader);


        glGenVertexArrays(1, &shader.data[0].vao);
        glGenBuffers(1, &shader.data[0].vbo);
        glGenBuffers(1, &shader.data[0].ebo);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

    }
}

#endif // YouklxMainShaderImage