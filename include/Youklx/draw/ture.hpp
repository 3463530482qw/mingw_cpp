#ifndef YouklxMainDrawTure
#define YouklxMainDrawTure

namespace Youklx {
    void Draw::ture(DrawData &data, Zoom &zoom) {
        int fowhile = 0, whilfo = 0;
        for(auto &ae : data.choose) {
            if(ae[0] == 1) {
                glBindVertexArray(shader.data[0].vao);
                // 绑定并填充 VBO
                glBindBuffer(GL_ARRAY_BUFFER, shader.data[0].vbo);
                glBufferData(GL_ARRAY_BUFFER, data.vertice[fowhile].size() * sizeof(float), data.vertice[fowhile].data(),GL_STATIC_DRAW);

                glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)0);
                glEnableVertexAttribArray(0);
                // 纹理坐标属性 (location = 1)
                glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(3 * sizeof(float)));
                glEnableVertexAttribArray(1);
                // 颜色属性 (location = 2)
                glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(5 * sizeof(float)));
                glEnableVertexAttribArray(2);

                // 创建并绑定 EBO
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, shader.data[0].ebo);
                glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.indices[fowhile].size() * sizeof(unsigned int), data.indices[fowhile].data(), GL_STATIC_DRAW);
                
                glUseProgram(shader.data[0].shader);
                for(auto &group : ae) {
                    glActiveTexture(GL_TEXTURE0 + whilfo);
                    glBindTexture(GL_TEXTURE_2D,data.image[fowhile][whilfo]);
                    glUniform1i(glGetUniformLocation(Youklx::shader.data[0].shader, "ourTexture"), whilfo);
                    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)(0 + (whilfo * 6) * sizeof(unsigned int)));
                    whilfo += 1;
                }
            }
            whilfo = 0;
            fowhile += 1;
        }
    }
}

#endif // YouklxMainDrawTure