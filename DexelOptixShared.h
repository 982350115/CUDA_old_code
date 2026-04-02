#pragma once

#include <optix.h>
#include <cuda_runtime.h>
#include <cstdint>

// 存储在显存中，用于传回给 CPU 的相交线段数据结构
struct CudaDexelSegment {
    float hits[32]; // 射线进入与穿出模型的深度数组（最多16组，32个点）
    std::uint8_t hitCount;  // 这根射线碰到的有效点数量
};

// 整个光追管线的常量参数池（Params），通过 optixLaunch 绑定并传给显卡的各个线程
struct Params {
    int gridWidth;      // X方向的射线数量
    int gridHeight;     // Y方向的射线数量
    int axis;           // 投射轴向 (0: 沿X轴, 1: 沿Y轴, 2: 沿Z轴)
    float interval;     // 每次跨越的网格步长
    
    // 包围盒起点，用于推算每一根射线的真实 3D 坐标
    float bboxMinX;     
    float bboxMinY;     
    float bboxMinZ;
    float rayStartOffset; // 射线起点沿投射方向回退距离，避免从模型内部发射

    // 从宿主机传过来的绝对网格偏移基准 (避免GPU浮点精度差导致对不齐)
    int scaleX;
    int scaleY;
    int scaleZ;

    // 硬件加速结构 (GAS / BVH树) 的游标句柄，显卡利用这个树极速检测交点
    OptixTraversableHandle gasHandle; 
    
    // 指向显存中用于输出结果的数组首地址
    CudaDexelSegment* outSegments;    
};
