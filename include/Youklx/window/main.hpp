#ifndef YouklxMainWindowMain
#define YouklxMainWindowMain

#include <Youklx/window/definition.hpp>
#include <Youklx/window/ZoomDefinition.hpp>
#include <Youklx/window/sizeDefinition.hpp>
#include <Youklx/window/mouseDefinition.hpp>
#include <Youklx/window/timeDefinition.hpp>
#include <Youklx/draw/main.hpp>

namespace Youklx {
    class Window {
        public:
            Win name;       //窗口喵
            Zoom zoom;      //缩放喵
            Size size;      //大小喵
            Size resize;    //临时大小喵
            DrawData data;  //绘制数据喵
            Callback callback;
            Mouse mouse;    //鼠标喵
            Time time;      //时间喵

        public:
            void callbackmouseMove(Callback &callback, GLFWwindow* name, Mouse &mouse);
            void callbackwinreSize(Callback &callback, GLFWwindow* name, Size &resize);
                                        
            void drawTure2(DrawData &data, Zoom &zoom) { draw.ture(data, zoom); };   
            void drawClean2(DrawData &data) { draw.clean(data); };

            void szoom2(
                Zoom &zoom, Size &size,\
                float setzoom, float zoomW, float zoomH \
            );                                                          
            void location2(GLFWwindow* name, int x, int y, int choose); 
            void create2(Win &name, const Zoom &zoom, Size &size, Size &resize, int w, int h, int x, int y, std::string title);    
            void create3(Win &name, const Zoom &zoom, Size &size, Size &resize, GLFWwindow* context, int w, int h, int x, int y, std::string title);         
            void icon2(GLFWwindow* name, std::string path);               
            void title2(GLFWwindow* name, std::string title);
            void gtime2(Time &time);           
                                       
            void close2(Win &name);     
            void run2(GLFWwindow* name,Size &size,Zoom &zoom, Size &resize);  
            bool isOpen2(Win &name);  
        public:
            Window& scallback() { 
                callback.setup(name.get()); 
                callbackmouseMove(callback, name.get(), mouse); 
                callbackwinreSize(callback, name.get(), resize);
                return *this;};

            //加载顶点数组喵
            Window& drawImage(
                imaGe a, float x = 0, float y = 0, float sizeWidth = 1.0, float sizeHeight = 1.0, \
                float rotate = 0.0, float rw = 0, float rh = 0, \
                float alpha = 1.0, float r = 255, float g = 255, float b = 255 \
            ) { if(name.get()){ draw.image(data, size, zoom, a, x, y, sizeWidth, sizeHeight, rotate, rw, rh, alpha, r, g, b); } return *this;};
            //绘制图片喵
            void drawTure() { drawTure2(data, zoom); };
            //清理顶点数据喵
            void drawClean() { drawClean2(data); };

            //设置缩放比喵
            Window& szoom(float setzoom, float zoomW, float zoomH) { szoom2(zoom, size, setzoom, zoomW, zoomH); return *this;}; 
            //窗口位置喵
            Window& location(int x, int y, int choose) { location2(name.get(), x, y, choose); return *this;};
            //创建窗口喵
            Window& createInit(int w = 0, int h = 0, int x = 0, int y = 0, std::string title = "窗口喵") { create2(name, zoom, size,resize, w, h, x, y, title); return *this;}; 
            Window& create(int w = 0, int h = 0, int x = 0, int y = 0, std::string title = "窗口喵") { create3(name, zoom, size, resize, DefaultContext, w, h, x, y, title); return *this; };    
            //窗口图标喵     
            Window& icon(std::string path) { icon2(name.get(), path); return *this;}; 
            //窗口标题喵  
            Window& title(std::string title) { title2(name.get(), title); return *this;}; 

            //获取窗口时间喵
            Window& gtime() { gtime2(time); return *this;} ; 
            
            //关闭窗口喵               
            void close() { if(name.get()) { close2(name); } drawClean(); };
            //运行窗口喵
            Window& run() { if(name.get()) {glfwMakeContextCurrent(name.get());drawTure();run2(name.get(),size, zoom, resize);drawClean(); } return *this;};  

            //窗口是否打开喵
            bool isOpen() { run(); return isOpen2(name); };   
            
    }window;

}
#include <Youklx/window/callback/mouseMove.hpp>
#include <Youklx/window/callback/winreSize.hpp>
#include <Youklx/window/setzoom.hpp>
#include <Youklx/window/location.hpp>
#include <Youklx/window/creat.hpp>
#include <Youklx/window/icon.hpp>
#include <Youklx/window/title.hpp>
#include <Youklx/window/time.hpp>
#include <Youklx/window/close.hpp>
#include <Youklx/window/run.hpp>
#include <Youklx/window/isOpen.hpp>

#endif // YouklxMainWindowMain
