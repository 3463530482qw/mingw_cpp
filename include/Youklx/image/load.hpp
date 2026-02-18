#ifndef YouklxMainImageLoad
#define YouklxMainImageLoad

namespace Youklx {
    GLuint ImageLoad2(const char* filename) {
    // 加载PNG图片
    int width, height, channels;
    unsigned char *image_data = stbi_load(filename, &width, &height, &channels, STBI_rgb_alpha);
    
    if (!image_data) {
        throw std::runtime_error("Unable to load image, meow");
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

    std::vector<imaGe> ImageLoad1(const char* filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to load the file, meow");
            return std::vector<imaGe>();
        }

        int count = 0,lcount = 0;
        std::string line;
        while (std::getline(file, line)) {
            count++;
        }

        file.clear();
        file.seekg(0, std::ios::beg);

        std::vector<imaGe> textures;
        while (std::getline(file, line)) { 
            GLuint texture_id = ImageLoad2(line.c_str());

            GLint w, h;
            glBindTexture(GL_TEXTURE_2D, texture_id);
            glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &w);
            glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &h);
            glBindTexture(GL_TEXTURE_2D, 0);

            textures.push_back({ texture_id, w, h });
            lcount++;
            float progress = (static_cast<float>(lcount) / count) * 100;
            std::cout << "图片已加载" << static_cast<int>(progress) << "%喵" << std::endl;
        }
        
        file.close();
        return textures;
    }

    Image& Image::load(const std::string& path) {
        image.data.push_back(std::vector<imaGe>());
        image.data.back() = ImageLoad1(path.c_str());
        return *this;
    }
}

#endif // YouklxMainImageLoad