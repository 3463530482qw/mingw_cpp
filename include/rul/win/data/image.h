#ifndef _YoukLx_window_data_image_
#define _YoukLx_window_data_image_

//存放图片数据喵
class lx_image{
    public:
        std::vector<GLuint> images;

        void load(const std::string& path) {
            for (GLuint tex : images) {
                glDeleteTextures(1, &tex);
            }
            images.clear();

            images = lx_load_image(path.c_str());
        }

        ~lx_image() {
            for (GLuint tex : images) {
                glDeleteTextures(1, &tex);
            }
            images.clear();
        }
};

//存放绘制数据喵

#endif