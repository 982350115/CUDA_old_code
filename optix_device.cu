// optix_device.cu
#include <optix.h>         // 必须先引入全局的基础 optix 结构，比如 OptixTraversableHandle
#include "DexelOptixShared.h" 
#include <optix_device.h>  // 然后再引入只有设备端认识的设备接口
#include <vector_functions.hpp> // 提供真正的 make_float3

// =========================================================
// 注意：删除了之前手写的 make_float3，因为 vector_functions 里已经有了
// =========================================================

// 整个管线的常量参数池
extern "C" { __constant__ Params params; }

// 射线负载（Payload），用来在射线穿越模型时携带记录的数据
struct RayPayload {
    float hits[16];   // 最多记录16个穿透交点
    int hitCount;
};

// 工具函数：封装与解装指针（因为OptiX Payload只支持传32位无符号整数）
static __forceinline__ __device__ void* unpackPointer(uint32_t i0, uint32_t i1) {
    const uint64_t uptr = static_cast<uint64_t>(i0) << 32 | i1;
    return reinterpret_cast<void*>(uptr);
}
static __forceinline__ __device__ void packPointer(void* ptr, uint32_t& i0, uint32_t& i1) {
    const uint64_t uptr = reinterpret_cast<uint64_t>(ptr);
    i0 = uptr >> 32;
    i1 = uptr & 0x00000000ffffffff;
}

// =====================================================================
// [1] - 射线生成程序 (替代原来的 LaunchDexelIntersectionKernel)
// =====================================================================
extern "C" __global__ void __raygen__dexel() 
{
    // 获取当前二维网格的索引 (对应原代码中的 x, y)
    const uint3 idx = optixGetLaunchIndex();
    if (idx.x >= params.gridWidth || idx.y >= params.gridHeight) return;

    int linearIndex = idx.y * params.gridWidth + idx.x;

    // 造一根穿透模型的虚拟射线
    float3 rayOrigin;
    float3 rayDir;

    // 根据外层传来的坐标系(axis)组装起点和方向
    if (params.axis == 0) {       // YZ平面，沿X发生
        rayOrigin = make_float3(params.bboxMinX - 100.0f, params.bboxMinY + idx.x * params.interval, params.bboxMinZ + idx.y * params.interval);
        rayDir = make_float3(1.0f, 0.0f, 0.0f);
    } 
    else if (params.axis == 1) {  // ZX平面，沿Y发生
        rayOrigin = make_float3(params.bboxMinX + idx.y * params.interval, params.bboxMinY - 100.0f, params.bboxMinZ + idx.x * params.interval);
        rayDir = make_float3(0.0f, 1.0f, 0.0f);
    } 
    else {                        // XY平面，沿Z发生
        rayOrigin = make_float3(params.bboxMinX + idx.x * params.interval, params.bboxMinY + idx.y * params.interval, params.bboxMinZ - 100.0f);
        rayDir = make_float3(0.0f, 0.0f, 1.0f);
    }

    // 准备行囊
    RayPayload payload;
    payload.hitCount = 0;
    uint32_t p0, p1;
    packPointer(&payload, p0, p1);

    // 【核心】呼叫 RT Core 发射射线，硬件会自动遍历相交
    optixTrace(
        params.gasHandle,
        rayOrigin, rayDir,
        0.0f, 1e16f, 0.0f,              // 射线范围：tmin, tmax, rayTime
        OptixVisibilityMask(255),
        OPTIX_RAY_FLAG_NONE,
        0, 1, 0,                        // SBT相关偏移
        p0, p1                          // 带上行囊出发
    );

    // 射线走完结束了（所有的交点都已经在AnyHit里记在payload里了）
    // 下面将命中点排个序
    for (int i = 0; i < payload.hitCount - 1; i++) {
        for (int j = 0; j < payload.hitCount - i - 1; j++) {
            if (payload.hits[j] > payload.hits[j + 1]) {
                float temp = payload.hits[j];
                payload.hits[j] = payload.hits[j + 1];
                payload.hits[j + 1] = temp;
            }
        }
    }

    // 记录数据并输出（严格遵循目前的业务逻辑：只取进出端）
    params.outSegments[linearIndex].isValid = false;
    if (payload.hitCount >= 2) {
        params.outSegments[linearIndex].t_start = payload.hits[0];
        params.outSegments[linearIndex].t_end   = payload.hits[1];
        params.outSegments[linearIndex].isValid = true;
    }
}

// =====================================================================
// [2] - 任意命中程序 (当射线撞到模型的一个面时，硬件自动触发)
// =====================================================================
extern "C" __global__ void __anyhit__dexel() 
{
    // OptiX 会直接告诉你此时射线碰到面所走的距离 T
    float hit_t = optixGetRayTmax();

    // 取出我们之前带出来的行囊
    uint32_t p0 = optixGetPayload_0();
    uint32_t p1 = optixGetPayload_1();
    RayPayload* prd = reinterpret_cast<RayPayload*>(unpackPointer(p0, p1));

    // 记录交点深度
    if (prd->hitCount < 16) {
        prd->hits[prd->hitCount++] = hit_t;
    }

    // 重点：这是一个"贯穿"检测。不能在这里结束射线。
    // 通知硬件：当成没碰到这个面，继续往后射！
    optixIgnoreIntersection(); 
}

// =====================================================================
// [3] - 未命中程序（可选，防空）
// =====================================================================
extern "C" __global__ void __miss__dexel() 
{
    // 如果啥都没撞到，自动什么都不做。
}