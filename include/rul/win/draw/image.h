#ifndef _YoukLx_window_draw_image_
#define _YoukLx_window_draw_image_

extern GLuint lx_image_shader,lx_image_vao,lx_image_vbo;
extern GLuint lx_line_shader,lx_line_vao,lx_line_vbo;

GLuint lx_draw_imagei(const char* filename); // 加载图片喵

void lx_draw_image(GLuint a, float x = 0.0f, float y = 0.0f, float sizew = lxw.zoom, float sizeh = lxw.zoom,\
float rotate = 0.0f, float rw = 0.0f, float rh = 0.0f, float alpha = 1.0f); //绘制图片喵

void lx_draw_line(float x1, float y1, float x2, float y2, float lwid = 1.0f, float alpha = 1.0f,\
float r = 255.0f, float g = 255.0f, float b = 255.0f);



GLuint lx_draw_imagei(const char* filename) {
    // 加载PNG图片
    int width, height, channels;
    unsigned char *image_data = stbi_load(filename, &width, &height, &channels, STBI_rgb_alpha);
    
    if (!image_data) {
        printf("无法加载图片\n");
        return -1;
    }
    
    // 创建OpenGL纹理
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    
    // 设置纹理参数
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    // 上传纹理数据到GPU
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
    
    // 释放图片内存
    stbi_image_free(image_data);

    return texture;
}


void lx_draw_image(GLuint a, float x, float y,float sizew, float sizeh, float rotate, float rw, float rh, float alpha) {

    // 获取纹理大小
    GLint w, h;
    glBindTexture(GL_TEXTURE_2D, a);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &w);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &h);


    //实际绘制大小
    float w1 = w * (2.0f / lxw.w);
    float h1 = h * (2.0f / lxw.h);
    x = x * (2.0f / lxw.w);
    y = y * (2.0f / lxw.h);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, a);
    
    // 设置纹理参数
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);

    float aspect_ratio = (float)lxw.w / lxw.h;
    auto ucx = -1.0f + x;
    auto ucy = 1.0f - y;
    auto chx = ((0.0f + w1) * sizew) + x - 1.0f;
    auto chy = ((0.0f - h1) * sizeh) - y + 1.0f;
    auto orgx = ucx + (rw * (2.0f / lxw.w)) * aspect_ratio;
    auto orgy = ucy - (rh * (2.0f / lxw.h)) * aspect_ratio;
    float rxq1, ryq1, rxq2, ryq2, rxq3, ryq3, rxq4, ryq4;

    if (rotate != 0.0f) {
        rotate = rotate * (M_PI / 180.0f);
        auto rx = std::cos(rotate);
        auto ry = std::sin(rotate);
    
        float dx1 = (ucx - orgx) * aspect_ratio;
        float dy1 = ucy - orgy;
        rxq1 = (rx * dx1 - ry * dy1 - dx1) / aspect_ratio;
        ryq1 = ry * dx1 + rx * dy1 - dy1;
    
        float dx2 = (chx - orgx) * aspect_ratio;
        float dy2 = ucy - orgy;
        rxq2 = (rx * dx2 - ry * dy2 - dx2) / aspect_ratio;
        ryq2 = ry * dx2 + rx * dy2 - dy2;
    
        float dx3 = (chx - orgx) * aspect_ratio;
        float dy3 = chy - orgy;
        rxq3 = (rx * dx3 - ry * dy3 - dx3) / aspect_ratio;
        ryq3 = ry * dx3 + rx * dy3 - dy3;
    
        float dx4 = (ucx - orgx) * aspect_ratio;
        float dy4 = chy - orgy;
        rxq4 = (rx * dx4 - ry * dy4 - dx4) / aspect_ratio;
        ryq4 = ry * dx4 + rx * dy4 - dy4;
    } else {
        rxq1 = ryq1 = rxq2 = ryq2 = rxq3 = ryq3 = rxq4 = ryq4 = 0.0f;
    }
    
    // 使用计算好的顶点位置和纹理坐标
    float vertices[] = {
        // 位置                           // 纹理坐标
        ucx + rxq1,  ucy + ryq1, 0.0f,   0.0f, 0.0f, // 左上
        chx + rxq2,  ucy + ryq2, 0.0f,   1.0f, 0.0f, // 右上
        chx + rxq3,  chy + ryq3, 0.0f,   1.0f, 1.0f, // 右下
        ucx + rxq1,  ucy + ryq1, 0.0f,   0.0f, 0.0f, // 左上
        chx + rxq3,  chy + ryq3, 0.0f,   1.0f, 1.0f, // 右下
        ucx + rxq4,  chy + ryq4, 0.0f,   0.0f, 1.0f  // 左下
    };
    
    glBindVertexArray(lx_image_vao);
    glBindBuffer(GL_ARRAY_BUFFER, lx_image_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    // 启用混合
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, a);

    glUseProgram(lx_image_shader);
    
    // 设置alpha值
    GLint alphaLoc = glGetUniformLocation(lx_image_shader, "alpha");
    glUniform1f(alphaLoc, alpha);

    glBindVertexArray(lx_image_vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    
    // 恢复状态
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
}


void lx_draw_line(float x1, float y1, float x2, float y2, float lwid, float alpha, float r, float g, float b)
{
    // 转换颜色到0-1范围
    r /= 255.0f;
    g /= 255.0f;
    b /= 255.0f;
    
    // 获取窗口大小
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    
    // 转换坐标到NDC空间
    float ndc_x1 = x1 * (2.0f / viewport[2]) - 1.0f;
    float ndc_y1 = 1.0f - y1 * (2.0f / viewport[3]);
    float ndc_x2 = x2 * (2.0f / viewport[2]) - 1.0f;
    float ndc_y2 = 1.0f - y2 * (2.0f / viewport[3]);
    
    
    
    // 准备顶点数据
    float vertices[] = {
        ndc_x1, ndc_y1, r, g, b, alpha,
        ndc_x2, ndc_y2, r, g, b, alpha
    };

    
    // 设置渲染状态
    glUseProgram(lx_line_shader);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glLineWidth(lwid);
    
    

    // 绑定VAO和VBO
    glBindVertexArray(lx_line_vao);
    glBindBuffer(GL_ARRAY_BUFFER, lx_line_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    
    // 设置顶点属性
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(2 * sizeof(float)));
    
    // 绘制线段
    glDrawArrays(GL_LINES, 0, 2);

    glDisable(GL_DEPTH_TEST);
}




#endif

