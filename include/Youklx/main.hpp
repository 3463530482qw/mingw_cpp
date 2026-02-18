#ifndef YouklxMain
#define YouklxMain

// 图形库，标准库引用喵
#include <glad/glad.h>
#include <glad/glad.c>
#include <glfw/glfw3.h>
#include <glfw/glfw3native.h>


#include <iostream>
#include <cstdlib>
#include <memory>
#include <any>
#include <array>
#include <iterator>
#include <cmath>
#include <vector>
#include <fstream>
#include <chrono>
#include <random> 
#include <functional>
#include <algorithm>
#include <thread>
#include <map>


// 用于图片创建喵
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define GL_CLAMP_TO_EDGE 0x812F
#include <stb_master/stb_image.h>
#include "stb_master/stb_truetype.h"

// 自定义库引用喵
#include "sharder/main.hpp"
#include "image/main.hpp"
#include "callback/main.hpp"
#include "window/main.hpp"
#include "init.hpp"
#include "close.hpp"


#endif // YouklxMain