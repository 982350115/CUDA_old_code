#pragma once

// [重要提示] 这里不要向任何包含 C++ 对象的头文件（比如 CDexel_2D.h）打招呼
// 我们只交换最纯粹的数字数据！
extern "C" void ExecuteGPUDexelization(
    // 接收参数
    int numWidth, int numHeight, 
    int axis, double interval, 
    double min_x, double min_y, double min_z, 
    float* h_vertices, int numVertices,   // <---- 【新增】：加入这个通行证验证参数
    int* h_indices, int numTriangles, 
    // 穿出空数组
    float* out_t_starts, float* out_t_ends, char* out_isValids);
