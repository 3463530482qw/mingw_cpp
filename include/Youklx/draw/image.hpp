#ifndef YouklxMainDrawImage
#define YouklxMainDrawImage

namespace Youklx {
    void Draw::image(
        DrawData &data, Size size, Zoom zoom,
        imaGe a, float x, float y, float sizeWidth, float sizeHeight,
        float rotate, float rw, float rh,
        float alpha, float r, float g, float b
    ) {
        // ---------- 批次管理 ----------
        if (data.choose.empty() ||
            (!data.choose.back().empty() && data.choose.back().back() != 1)) {
            data.vertice.emplace_back();
            data.indices.emplace_back();
            data.choose.emplace_back();
            data.image.emplace_back();
            // 初始预留（数值与原代码保持一致）
            data.vertice.back().reserve(3600);
            data.indices.back().reserve(600);
            data.choose.back().reserve(100);
            data.image.back().reserve(100);
        }

        // 获取当前批次容器引用
        auto& verts = data.vertice.back();
        auto& idxs  = data.indices.back();
        auto& chooses = data.choose.back();
        auto& images = data.image.back();

        // ---------- 容量预留（指数增长，减少realloc）----------
        const size_t verts_needed = verts.size() + 36; // 4顶点 * 9分量
        const size_t idxs_needed  = idxs.size() + 6;
        if (verts.capacity() < verts_needed) {
            verts.reserve(std::max(verts.capacity() * 3 / 2, verts_needed + 1024));
        }
        if (idxs.capacity() < idxs_needed) {
            idxs.reserve(std::max(idxs.capacity() * 3 / 2, idxs_needed + 256));
        }

        // 记录图像信息
        chooses.push_back(1);
        images.push_back(a.id);

        // ---------- 预计算常用缩放因子（避免重复计算）----------
        const float invW = 2.0f / size.w;
        const float invH = 2.0f / size.h;
        const float aspect = zoom.aspectRatio; // 原代码已使用

        // 尺寸缩放
        sizeWidth  *= zoom.ratio;
        sizeHeight *= zoom.ratio;

        // 坐标转换
        float nx = x * invW;
        float ny = y * invH;
        float ucx = -1.0f + nx;          // 左上角x (NDC)
        float ucy =  1.0f - ny;          // 左上角y (NDC)

        // 旋转中心计算（与原逻辑完全一致）
        float zoomFactor = zoom.h / zoom.w * zoom.ratio;
        rw = rw * zoomFactor;
        rh = rh * zoomFactor;
        float orgx = ucx + (rw * invW) * aspect;
        float orgy = ucy - (rh * invH) * aspect;

        // 图像右下角坐标
        float aw = a.w * invW;
        float ah = a.h * invH;
        float chx = ((0.0f + aw) * sizeWidth) + nx - 1.0f;
        float chy = ((0.0f - ah) * sizeHeight) - ny + 1.0f;

        // ---------- 旋转计算（复用中间变量，减少运算）----------
        float rxq1, ryq1, rxq2, ryq2, rxq3, ryq3, rxq4, ryq4;
        if (rotate != 0.0f) {
            float angle = -rotate * 0.017453292519943295f;
            float cosA = std::cos(angle);
            float sinA = std::sin(angle);

            float dx14 = (ucx - orgx) * aspect;
            float dx23 = (chx - orgx) * aspect;
            float dy12 = ucy - orgy;
            float dy34 = chy - orgy;

            float cos_dx14 = cosA * dx14;
            float cos_dx23 = cosA * dx23;
            float sin_dy12 = sinA * dy12;
            float sin_dy34 = sinA * dy34;

            rxq1 = (cos_dx14 - sin_dy12 - dx14) / aspect;
            ryq1 = sinA * dx14 + cosA * dy12 - dy12;

            rxq2 = (cos_dx23 - sin_dy12 - dx23) / aspect;
            ryq2 = sinA * dx23 + cosA * dy12 - dy12;

            rxq3 = (cos_dx23 - sin_dy34 - dx23) / aspect;
            ryq3 = sinA * dx23 + cosA * dy34 - dy34;

            rxq4 = (cos_dx14 - sin_dy34 - dx14) / aspect;
            ryq4 = sinA * dx14 + cosA * dy34 - dy34;
        } else {
            rxq1 = ryq1 = rxq2 = ryq2 = rxq3 = ryq3 = rxq4 = ryq4 = 0.0f;
        }

        // ---------- 颜色钳位（保留原逻辑）----------
        r = r < 0 ? 0 : r > 255 ? 255 : r;
        g = g < 0 ? 0 : g > 255 ? 255 : g;
        b = b < 0 ? 0 : b > 255 ? 255 : b;
        alpha = alpha < 0 ? 0 : alpha > 1 ? 1 : alpha;

        // ---------- 直接填充顶点数据（避免临时数组）----------
        size_t vert_base = verts.size();
        verts.resize(vert_base + 36); // 扩展向量
        float* vptr = verts.data() + vert_base;

        // 顶点0 (左上)
        vptr[0]  = ucx + rxq1;  vptr[1]  = ucy + ryq1;  vptr[2]  = 0.0f;
        vptr[3]  = 0.0f;         vptr[4]  = 0.0f;
        vptr[5]  = r;            vptr[6]  = g;           vptr[7]  = b;  vptr[8]  = alpha;

        // 顶点1 (右上)
        vptr[9]  = chx + rxq2;   vptr[10] = ucy + ryq2;  vptr[11] = 0.0f;
        vptr[12] = 1.0f;         vptr[13] = 0.0f;
        vptr[14] = r;            vptr[15] = g;           vptr[16] = b;  vptr[17] = alpha;

        // 顶点2 (右下)
        vptr[18] = chx + rxq3;   vptr[19] = chy + ryq3;  vptr[20] = 0.0f;
        vptr[21] = 1.0f;         vptr[22] = 1.0f;
        vptr[23] = r;            vptr[24] = g;           vptr[25] = b;  vptr[26] = alpha;

        // 顶点3 (左下)
        vptr[27] = ucx + rxq4;   vptr[28] = chy + ryq4;  vptr[29] = 0.0f;
        vptr[30] = 0.0f;         vptr[31] = 1.0f;
        vptr[32] = r;            vptr[33] = g;           vptr[34] = b;  vptr[35] = alpha;

        // ---------- 填充索引数据（直接计算起始索引）----------
        size_t idx_base = idxs.size();
        idxs.resize(idx_base + 6);
        unsigned int* iptr = idxs.data() + idx_base;
        unsigned int start_idx = static_cast<unsigned int>(vert_base / 9); // 当前图像第一个顶点索引

        iptr[0] = start_idx;
        iptr[1] = start_idx + 1;
        iptr[2] = start_idx + 3;  // 三角形1: 0-1-3
        iptr[3] = start_idx + 1;
        iptr[4] = start_idx + 2;
        iptr[5] = start_idx + 3;  // 三角形2: 1-2-3
    }
}

#endif // YouklxMainDrawImage