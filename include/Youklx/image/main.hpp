#ifndef YouklxMainImageMain
#define YouklxMainImageMain

#include <Youklx/image/definition.hpp>

namespace Youklx {
    class Image {
        private:
            void clear2(std::vector<std::vector<imaGe>> &data);
        public:
            std::vector<std::vector<imaGe>> data;

            Image& load(const std::string& path);
            Image& clear() { clear2(data); return *this; };

            ~Image() { clear2(data); }
    }image;
}

#include <Youklx/image/load.hpp>
#include <Youklx/image/clear.hpp>

#endif // YouklxMainImageMain