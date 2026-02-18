#ifndef YouklxMainDrawDefinition
#define YouklxMainDrawDefinition

namespace Youklx { 
    struct DrawData {
        std::vector<std::vector<float>> vertice;         // 顶点数据喵
        std::vector<std::vector<unsigned int>> indices;  // 顶点索引喵
        std::vector<std::vector<long int>> choose;       // 绘制选择喵
        std::vector<std::vector<GLuint>> image;          // 绘制选择喵
    };
}

#endif // YouklxMainDrawDefinition