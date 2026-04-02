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

// 射线负载（Payload），用来在单根射线穿越模型时携带记录的数据，后续会将数据汇总传输给最后的输出数组喵
struct RayPayload {
    float hits[32];   // 最多记录32个穿透交点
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
    const uint3 idx = optixGetLaunchIndex();//获取当前线程在二维发射网格中的坐标
	if (idx.x >= params.gridWidth || idx.y >= params.gridHeight) return;//防止越界访问

	int linearIndex = idx.y * params.gridWidth + idx.x;// 计算当前线程在线性数组中的索引

    // 造一根穿透模型的虚拟射线
	float3 rayOrigin;//射线起点
    float3 rayDir;//方向

	// 根据外层传来的坐标系(axis)组装起点和方向。
	// 使用预存的绝对网格整数基准 (scale) 乘以步长进行完全对齐，避免模型漂移产生 CGAL 计算崩溃。
	if (params.axis == 0) {       // YZ平面，沿X发生
		float org_y = (params.scaleY + idx.x) * params.interval;
		float org_z = (params.scaleZ + idx.y) * params.interval;
		rayOrigin = make_float3(params.bboxMinX - params.rayStartOffset, org_y, org_z);
		rayDir = make_float3(1.0f, 0.0f, 0.0f);
	} 
	else if (params.axis == 1) {  // ZX平面，沿Y发生
		float org_z = (params.scaleZ + idx.x) * params.interval;
		float org_x = (params.scaleX + idx.y) * params.interval;
		rayOrigin = make_float3(org_x, params.bboxMinY - params.rayStartOffset, org_z);
		rayDir = make_float3(0.0f, 1.0f, 0.0f);
	} 
	else {                        // XY平面，沿Z发生
		float org_x = (params.scaleX + idx.x) * params.interval;
		float org_y = (params.scaleY + idx.y) * params.interval;
		rayOrigin = make_float3(org_x, org_y, params.bboxMinZ - params.rayStartOffset);
		rayDir = make_float3(0.0f, 0.0f, 1.0f);
	}

    // 准备行囊
    RayPayload payload;
    payload.hitCount = 0;
    uint32_t p0, p1;
    packPointer(&payload, p0, p1);

    // 【核心】呼叫 RT Core 发射射线，硬件会自动遍历相交
    optixTrace(
        params.gasHandle,               // 1. 顶层加速结构（Traversable Handle）
        rayOrigin,                      // 2. 射线起点 (float3)
        rayDir,                         // 3. 射线方向 (float3)
        0.0f,                           // 4. tmin: 射线有效范围的最近距离（通常为0）
        1e16f,                          // 5. tmax: 射线有效范围的最远距离（这里设为一个超大值表示近乎无限远）
        0.0f,                           // 6. rayTime: 射线时间（用于运动模糊，静态场景传0.0f即可）
        OptixVisibilityMask(255),       // 7. 可见性掩码（8位），255(全1)表示射线可以和场景中任何掩码的模型交互（用来按位屏蔽对象）
        OPTIX_RAY_FLAG_NONE,            // 8. 射线行为标志（如是否禁用 AnyHit 程序等，这里是NONE即正常行为）
        0,                              // 9. ray_type (SBT offset): 着色器绑定表(SBT)中射线类型的偏移量，决定调用哪一套 Hit Group (AnyHit/ClosestHit)
        1,                              // 10. ray_stride: SBT中的跨度，如果有多种类型的射线混合使用时才需要，单一类型通常给1
        0,                              // 11. miss_sbt_index: 如果这条线什么也没射到，去调用 SBT 中的第几个 Miss 程序（这里是第0个）
        p0, p1                          // 12. Payload寄存器：我们将自己的结构体指针拆成了两个32位整数，在这里传给 OptiX，后续会在相交程序中被提取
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

    // 使用基于奇偶容差的分段重置算法（Even-Odd Grouping）消除贴面或共享边产生的破坏性共点
    const float EPSILON = 1e-4f; // 判断两点重合的最小距离阈值，可根据模型单位精度调整
    float valid_hits[32];
    int validHitCount = 0;

    int i = 0;
    while (i < payload.hitCount) {
        int groupSize = 1;
        float groupT = payload.hits[i];
        int j = i + 1;
        // 扫过所有与当前点距离在 EPSILON 内的点，将它们聚为一组
        while (j < payload.hitCount && (payload.hits[j] - groupT) <= EPSILON) {
            groupSize++;
            j++;
        }

        // 奇数次重合（如1, 3次）意味着射线真正发生了对实体的穿越或进出（内外状态反转）
        // 偶数次（如2, 4次）表明射线恰好压入相邻平面的公共边、夹缝、外切，内外状态未变
        if (groupSize % 2 != 0) {
            if (validHitCount < 32) {
                // 将相对距离 T 转换为模型空间下的绝对坐标 (World Coordinate)
                float absCoord = groupT;
                if (params.axis == 0)      absCoord += (params.bboxMinX - params.rayStartOffset);
                else if (params.axis == 1) absCoord += (params.bboxMinY - params.rayStartOffset);
                else                       absCoord += (params.bboxMinZ - params.rayStartOffset);

                valid_hits[validHitCount++] = absCoord;
            }
        }
        i = j;
    }

    // 记录单一方向所有线素的数据并输出
    int finalCount = (validHitCount / 2) * 2; // 确保成对(偶数个点)
    params.outSegments[linearIndex].hitCount = finalCount;
    for (int k = 0; k < finalCount; k++) {
        params.outSegments[linearIndex].hits[k] = valid_hits[k];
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
    if (prd->hitCount < 32) {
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