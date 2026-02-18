#ifndef YouklxMainDrawMain
#define YouklxMainDrawMain

#include <Youklx/draw/definition.hpp>


namespace Youklx {
    class Draw {
        public:
            void image(
                DrawData &data, Size size, Zoom zoom,\
                imaGe a, float x, float y, float sizeWidth, float sizeHeight,\
                float rotate, float rw, float rh, \
                float alpha, float r, float g, float b \
            );
            void ture(DrawData &data, Zoom &zoom);
            void clean(DrawData &data);
    }draw;
}

#include <Youklx/draw/image.hpp>
#include <Youklx/draw/ture.hpp>
#include <Youklx/draw/clean.hpp>

#endif // YouklxMainDrawMain