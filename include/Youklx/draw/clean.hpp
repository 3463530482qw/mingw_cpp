#ifndef YouklxMainWindowDrawClean
#define YouklxMainWindowDrawClean

namespace Youklx {
    void Draw::clean(DrawData &data) {
        data.vertice.clear();
        data.indices.clear();
        data.choose.clear();
        data.image.clear();
    }
}

#endif // YouklxMainWindowDrawClean