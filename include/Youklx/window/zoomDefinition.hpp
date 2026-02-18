#ifndef YouklxMainWindowZoomDefinition
#define YouklxMainWindowZoomDefinition

namespace Youklx {

    struct Zoom {
        float ratio = 1.0f;          //缩放比例
        float w = 16.0f;            //宽比例
        float h = 9.0f;             //高比例
        float aspectRatio = 16.0f / 9.0f;     //宽高比
    };

}

#endif // YouklxMainWindowZoomDefinition