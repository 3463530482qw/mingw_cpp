#ifndef YouklxMainImageClear
#define YouklxMainImageClear

namespace Youklx {
    void Image::clear2(std::vector<std::vector<imaGe>> &data)
    {
        for (auto &vec : data) {
            for (auto tex : vec) {
                glDeleteTextures(1, &tex.id);
            }
        }
        data.clear();
    }
}

#endif // YouklxMainImageClear