#include "cuda.h"  
#include "cuda_runtime.h"  
#include "device_functions.h"
#include "device_launch_parameters.h"  

#include "CAMToolsCuda.h"

#include <algorithm>


//using namespace cudaLaunchParams;

const int BLOCK_SIZE = 16;
const int N = 128;        //数组长度

// 算力设置
const int GRID_RAW				 = 100000; // 10万×0.01mm= 1m
const int BLOCK_RAW				 = 256;    // block里最多用BLOCK_RAW个线程
const int RUNTIME_PARALLEL_LIMIT = 1024;  // 动态并行也就是核函数调用核函数的时候父核函数线程数量是有限制的，约为2048，每次运行数量不完全一致，需要分批调用父核函数处理，这个就是每批核函数数量极限

//-----------------------------------------------------------------------------------------
//										全局变量 
//-----------------------------------------------------------------------------------------
__device__ cuda::GVec*		gpu_mesh_pts = NULL;
__device__ cuda::GTri*		gpu_mesh_tri = NULL;
__device__ cuda::GTri*		gpu_mesh_tri_xz = NULL;
__device__ cuda::GTri*		gpu_mesh_tri_xy = NULL;
int							gpu_number_pts = 0;
int							gpu_number_tri = 0;
__device__ cuda::GBVHElem*  gpu_bvhTree;
__device__ cuda::GBVHElem*  gpu_bvhTree_xz;
__device__ cuda::GBVHElem*  gpu_bvhTree_xy;
__device__ cuda::GOneDexel* gpu_yzDexel;
__device__ cuda::GOneDexel* gpu_xzDexel;
__device__ cuda::GOneDexel* gpu_xyDexel;
__device__ float*			gpu_result;
__device__ float*			gpu_result_bool;

cuda::GVec* cpuMesh_pts    = NULL;
cuda::GTri* cpuMesh_tri    = NULL;
cuda::GTri* cpuMesh_tri_xz = NULL;
cuda::GTri* cpuMesh_tri_xy = NULL;

///////////////////////////////////////////////////////////////////////////////////////////
//										核函数  
///////////////////////////////////////////////////////////////////////////////////////////

__global__ void d_ParallelTest(double* Para)
{
	int tid = threadIdx.x;

	//----使用shared memory--------------------------------------------------------------

	__shared__ double s_Para[N];
	if (tid < N)
		s_Para[tid] = 1.0;
	__syncthreads();

	for (int index = 1; index < blockDim.x; index *= 2)
	{
		__syncthreads();
		if (tid % (2 * index) == 0)
		{
			s_Para[tid] += s_Para[tid + index];
		}
	}

	if (tid == 0)
		Para[tid] = s_Para[tid];
}


//CUDA核函数  
__global__ void addKernel(int* c, const int* a, const int* b)
{
	int i = threadIdx.x;
	c[i] = i;
	//int size = 20;
	//cudaMalloc((void**)&c, size * sizeof(int));
	//int i = threadIdx.x;
	//c[i] = i;
}

//矩阵乘法
__global__ void gpu_matrix_mult(int* a, int* b, int* c, int m, int n, int k)
{
	__shared__ int smem_m[BLOCK_SIZE][BLOCK_SIZE];
	__shared__ int smem_n[BLOCK_SIZE][BLOCK_SIZE];
	int row = blockDim.y * blockIdx.y + threadIdx.y;
	int col = blockDim.x * blockIdx.x + threadIdx.x;
	int tmp = 0;
	for (int stride = 0; stride <= n / BLOCK_SIZE; stride++) {
		int idm = stride * BLOCK_SIZE + row * n + threadIdx.x;
		if (row < m && BLOCK_SIZE * stride + threadIdx.x < n) {
			smem_m[threadIdx.y][threadIdx.x] = a[idm];
		}
		else {
			smem_m[threadIdx.y][threadIdx.x] = 0;
		}
		int idn = stride * BLOCK_SIZE * k + col + threadIdx.y * k;
		if (col < k && BLOCK_SIZE * stride + threadIdx.y < n) {
			smem_n[threadIdx.y][threadIdx.x] = b[idn];
		}
		else {
			smem_n[threadIdx.y][threadIdx.x] = 0;
		}
		__syncthreads();
		for (int i = 0; i < BLOCK_SIZE; i++) {
			tmp += smem_m[threadIdx.y][i] * smem_n[i][threadIdx.x];
		}
		__syncthreads();
	}
	if (row < m && col < k)
	{
		c[row * k + col] = tmp;
	}
}


// 分配4*4的线程
__global__ void gpu_matrix_mult44(int* d_a, int* d_b, int* d_result)
{
	int row = threadIdx.y;
	int col = threadIdx.x;
	__shared__ int sh_a[4][4];  // 定义共享内存
	__shared__ int sh_b[4][4];
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			sh_a[i][j] = d_a[i * 4 + j];  // 将数据放进共享内存中
			sh_b[i][j] = d_b[i * 4 + j];
			__syncthreads();
		}
	}
	for (int i = 0; i < 4; i++)
	{
		// sh_a第row行所有元素与sh_b第col列所有元素作点乘
		d_result[row * 4 + col] += sh_a[row][i] * sh_b[i][col];
	}
}


__global__ void gpu_transform_points(cuda::GVec* d_point_cloud, int number_of_points, float* d_matrix)
{
	// 放入共享内存
	__shared__ float mat[16];
	for (int i = 0; i < 16; i++) {
		mat[i] = d_matrix[i];
	}
	
	//int ind = blockIdx.x * blockDim.x + threadIdx.x; // 线程索引	
	int ind = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;
	if (ind < number_of_points) // 线程索引小于点云数
	{
		float vOut[3];																									  
		vOut[0] = mat[0] * d_point_cloud[ind].x + mat[1] * d_point_cloud[ind].y + mat[2]  * d_point_cloud[ind].z + mat[3]; // 矩阵乘法,用于计算点云数据的转换
		vOut[1] = mat[4] * d_point_cloud[ind].x + mat[5] * d_point_cloud[ind].y + mat[6]  * d_point_cloud[ind].z + mat[7];
		vOut[2] = mat[8] * d_point_cloud[ind].x + mat[9] * d_point_cloud[ind].y + mat[10] * d_point_cloud[ind].z + mat[11];

		d_point_cloud[ind].x = vOut[0]; // 将转换后的点云数据存储到原来的点云数据中
		d_point_cloud[ind].y = vOut[1];
		d_point_cloud[ind].z = vOut[2];
	 
		__syncthreads();
	}
	
	//int ind = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;
	//int gridStride = gridDim.x * gridDim.y * blockDim.x * blockDim.y;
	//for (int i = ind; i < number_of_points; i += gridStride)
	//{
	//	float vOut[3];
	//	vOut[0] = mat[0] * d_point_cloud[ind].x + mat[1] * d_point_cloud[ind].y + mat[2] * d_point_cloud[ind].z + mat[3]; // 矩阵乘法,用于计算点云数据的转换
	//	vOut[1] = mat[4] * d_point_cloud[ind].x + mat[5] * d_point_cloud[ind].y + mat[6] * d_point_cloud[ind].z + mat[7];
	//	vOut[2] = mat[8] * d_point_cloud[ind].x + mat[9] * d_point_cloud[ind].y + mat[10] * d_point_cloud[ind].z + mat[11];

	//	d_point_cloud[ind].x = vOut[0]; // 将转换后的点云数据存储到原来的点云数据中
	//	d_point_cloud[ind].y = vOut[1];
	//	d_point_cloud[ind].z = vOut[2];

	//	__syncthreads();
	//}

}

__global__  void gpu_copy_tris(cuda::GTri* mesh_tris, int number_of_points)
{
	int ind = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;
	if (ind < number_of_points) // 线程索引小于点云数
	{
		mesh_tris[ind];

		__syncthreads();
	}
}


///////////////////////////////////////////////////////////////////////////////////////////
//									非外部调用的内部函数  
///////////////////////////////////////////////////////////////////////////////////////////

// 按照三角形中心排序 -- 比较函数
bool cmpx( cuda::GTri t1, cuda::GTri t2) {
	cuda::GTriangle one_t1(cpuMesh_pts[t1.p1], cpuMesh_pts[t1.p2], cpuMesh_pts[t1.p3]);
	cuda::GVec one_c1 = one_t1.center;
	cuda::GTriangle one_t2(cpuMesh_pts[t2.p1], cpuMesh_pts[t2.p2], cpuMesh_pts[t2.p3]);
	cuda::GVec one_c2 = one_t2.center;
	return one_c1.x < one_c2.x;
}
bool cmpy( cuda::GTri t1, cuda::GTri t2) {
	cuda::GTriangle one_t1(cpuMesh_pts[t1.p1], cpuMesh_pts[t1.p2], cpuMesh_pts[t1.p3]);
	cuda::GVec one_c1 = one_t1.center;
	cuda::GTriangle one_t2(cpuMesh_pts[t2.p1], cpuMesh_pts[t2.p2], cpuMesh_pts[t2.p3]);
	cuda::GVec one_c2 = one_t2.center;
	return one_c1.y < one_c2.y;
}
bool cmpz( cuda::GTri t1, cuda::GTri t2) {
	cuda::GTriangle one_t1(cpuMesh_pts[t1.p1], cpuMesh_pts[t1.p2], cpuMesh_pts[t1.p3]);
	cuda::GVec one_c1 = one_t1.center;
	cuda::GTriangle one_t2(cpuMesh_pts[t2.p1], cpuMesh_pts[t2.p2], cpuMesh_pts[t2.p3]);
	cuda::GVec one_c2 = one_t2.center;
	return one_c1.z < one_c2.z;
}

//bool cmpx(cuda::GVec* cpuMesh_pts, cuda::GTri t1, cuda::GTri t2) {
//	cuda::GTriangle one_t1(cpuMesh_pts[t1.p1], cpuMesh_pts[t1.p2], cpuMesh_pts[t1.p3]);
//	cuda::GVec one_c1 = one_t1.center;
//	cuda::GTriangle one_t2(cpuMesh_pts[t2.p1], cpuMesh_pts[t2.p2], cpuMesh_pts[t2.p3]);
//	cuda::GVec one_c2 = one_t2.center;
//	return one_c1.x < one_c2.x;
//}
//bool cmpy(cuda::GVec* cpuMesh_pts, cuda::GTri t1, cuda::GTri t2) {
//	cuda::GTriangle one_t1(cpuMesh_pts[t1.p1], cpuMesh_pts[t1.p2], cpuMesh_pts[t1.p3]);
//	cuda::GVec one_c1 = one_t1.center;
//	cuda::GTriangle one_t2(cpuMesh_pts[t2.p1], cpuMesh_pts[t2.p2], cpuMesh_pts[t2.p3]);
//	cuda::GVec one_c2 = one_t2.center;
//	return one_c1.y < one_c2.y;
//}
//bool cmpz(cuda::GVec* cpuMesh_pts, cuda::GTri t1, cuda::GTri t2) {
//	cuda::GTriangle one_t1(cpuMesh_pts[t1.p1], cpuMesh_pts[t1.p2], cpuMesh_pts[t1.p3]);
//	cuda::GVec one_c1 = one_t1.center;
//	cuda::GTriangle one_t2(cpuMesh_pts[t2.p1], cpuMesh_pts[t2.p2], cpuMesh_pts[t2.p3]);
//	cuda::GVec one_c2 = one_t2.center;
//	return one_c1.z < one_c2.z;
//}

// 构建 BVH
cuda::GBVHNode* buildBVH(cuda::GVec* vertexes, cuda::GTri* triangles, int l, int r, int n) {
	if (l > r) return nullptr;

	cuda::GBVHNode* node = new cuda::GBVHNode();
	node->box_min.set(1145141919.0f, 1145141919.0f, 1145141919.0f);
	node->box_max.set(-1145141919.0f, -1145141919.0f, -1145141919.0f);

	// 计算 AABB
	for (int i = l; i <= r; i++) {
		// 最小点 AA
		float min0 = std::min(5, std::min(7, 6));
		float minx = std::min(vertexes[triangles[i].p1].x, std::min(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
		float miny = std::min(vertexes[triangles[i].p1].y, std::min(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
		float minz = std::min(vertexes[triangles[i].p1].z, std::min(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
		node->box_min.x = std::min(node->box_min.x, minx);
		node->box_min.y = std::min(node->box_min.y, miny);
		node->box_min.z = std::min(node->box_min.z, minz);
		// 最大点 BB
		float maxx = std::max(vertexes[triangles[i].p1].x, std::max(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
		float maxy = std::max(vertexes[triangles[i].p1].y, std::max(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
		float maxz = std::max(vertexes[triangles[i].p1].z, std::max(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
		node->box_max.x = std::max(node->box_max.x, maxx);
		node->box_max.y = std::max(node->box_max.y, maxy);
		node->box_max.z = std::max(node->box_max.z, maxz);
	}

	// 不多于 n 个三角形 返回叶子节点
	if ((r - l + 1) <= n) {
		node->number_nodes = r - l + 1;
		node->index_node   = l;
		return node;
	}

	// 否则递归建树
	float lenx = node->box_max.x - node->box_min.x;
	float leny = node->box_max.y - node->box_min.y;
	float lenz = node->box_max.z - node->box_min.z;
	// 按 x 划分
	if (lenx >= leny && lenx >= lenz)
		std::sort(triangles + l, triangles + r + 1, cmpx);
	// 按 y 划分
	if (leny >= lenx && leny >= lenz)
		std::sort(triangles + l, triangles + r + 1, cmpy);
	// 按 z 划分
	if (lenz >= lenx && lenz >= leny)
		std::sort(triangles + l, triangles + r + 1, cmpz);

	// 递归
	int mid = (l + r) / 2;
	node->left_  = buildBVH(vertexes, triangles, l, mid, n);
	node->right_ = buildBVH(vertexes, triangles, mid + 1, r, n);

	return node;
}

cuda::GBVHNode* buildBVH_SAH(cuda::GVec* vertexes, cuda::GTri*& triangles, int l, int r, int n) {
	if (l > r) return nullptr;

	cuda::GBVHNode* node = new cuda::GBVHNode();
	node->box_min.set(1145141919.0f, 1145141919.0f, 1145141919.0f);
	node->box_max.set(-1145141919.0f, -1145141919.0f, -1145141919.0f);

	// 计算 AABB
	for (int i = l; i <= r; i++) {
		// 最小点 AA
		float minx = std::min(vertexes[triangles[i].p1].x, std::min(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
		float miny = std::min(vertexes[triangles[i].p1].y, std::min(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
		float minz = std::min(vertexes[triangles[i].p1].z, std::min(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
		node->box_min.x = std::min(node->box_min.x, minx);
		node->box_min.y = std::min(node->box_min.y, miny);
		node->box_min.z = std::min(node->box_min.z, minz);
		// 最大点 BB
		float maxx = std::max(vertexes[triangles[i].p1].x, std::max(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
		float maxy = std::max(vertexes[triangles[i].p1].y, std::max(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
		float maxz = std::max(vertexes[triangles[i].p1].z, std::max(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
		node->box_max.x = std::max(node->box_max.x, maxx);
		node->box_max.y = std::max(node->box_max.y, maxy);
		node->box_max.z = std::max(node->box_max.z, maxz);
	}

	// 不多于 n 个三角形 返回叶子节点
	if ((r - l + 1) <= n) {
		node->number_nodes = r - l + 1;
		node->index_node = l;
		return node;
	}

	// 否则递归建树
	float Cost = 1145141919.0f;
	int Axis = 0;
	int Split = (l + r) / 2;
	for (int axis = 0; axis < 3; axis++) {
		// 分别按 x，y，z 轴排序
		if (axis == 0) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpx);
		if (axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpy);
		if (axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpz);

		// leftMax[i]: [l, i] 中最大的 xyz 值
		// leftMin[i]: [l, i] 中最小的 xyz 值
		cuda::GVec* leftMax = new cuda::GVec[r - l + 1];
		cuda::GVec* leftMin = new cuda::GVec[r - l + 1];
		for (int i = 0; i < r - l + 1; i++)
		{
			leftMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
			leftMin[i].set(1145141919.0f, 1145141919.0f, 1145141919.0f);
		}
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = l; i <= r; i++) {
			cuda::GTri& t = triangles[i];
			int bias = (i == l) ? 0 : 1;  // 第一个元素特殊处理

			cuda::GVec p1 = vertexes[t.p1];
			cuda::GVec p2 = vertexes[t.p2];
			cuda::GVec p3 = vertexes[t.p3];

			leftMax[i - l].x = std::max(leftMax[i - l - bias].x, std::max(p1.x, std::max(p2.x, p3.x)));
			leftMax[i - l].y = std::max(leftMax[i - l - bias].y, std::max(p1.y, std::max(p2.y, p3.y)));
			leftMax[i - l].z = std::max(leftMax[i - l - bias].z, std::max(p1.z, std::max(p2.z, p3.z)));

			leftMin[i - l].x = std::min(leftMin[i - l - bias].x, std::min(p1.x, std::min(p2.x, p3.x)));
			leftMin[i - l].y = std::min(leftMin[i - l - bias].y, std::min(p1.y, std::min(p2.y, p3.y)));
			leftMin[i - l].z = std::min(leftMin[i - l - bias].z, std::min(p1.z, std::min(p2.z, p3.z)));
		}

		// rightMax[i]: [i, r] 中最大的 xyz 值
		// rightMin[i]: [i, r] 中最小的 xyz 值
		cuda::GVec* rightMax = new cuda::GVec[r - l + 1];
		cuda::GVec* rightMin = new cuda::GVec[r - l + 1];
		for (int i = 0; i < r - l + 1; i++)
		{
			rightMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
			rightMin[i].set(1145141919.0f, 1145141919.0f, 1145141919.0f);
		}
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = r; i >= l; i--) {
			cuda::GTri& t = triangles[i];
			int bias = (i == r) ? 0 : 1;  // 第一个元素特殊处理

			cuda::GVec p1 = vertexes[t.p1];
			cuda::GVec p2 = vertexes[t.p2];
			cuda::GVec p3 = vertexes[t.p3];

			rightMax[i - l].x = std::max(rightMax[i - l + bias].x, std::max(p1.x, std::max(p2.x, p3.x)));
			rightMax[i - l].y = std::max(rightMax[i - l + bias].y, std::max(p1.y, std::max(p2.y, p3.y)));
			rightMax[i - l].z = std::max(rightMax[i - l + bias].z, std::max(p1.z, std::max(p2.z, p3.z)));

			rightMin[i - l].x = std::min(rightMin[i - l + bias].x, std::min(p1.x, std::min(p2.x, p3.x)));
			rightMin[i - l].y = std::min(rightMin[i - l + bias].y, std::min(p1.y, std::min(p2.y, p3.y)));
			rightMin[i - l].z = std::min(rightMin[i - l + bias].z, std::min(p1.z, std::min(p2.z, p3.z)));
		}

		// 遍历寻找分割
		float cost = 1145141919.0f;
		int split = l;
		for (int i = l; i <= r - 1; i++) {
			float lenx, leny, lenz;
			// 左侧 [l, i]
			cuda::GVec leftAA = leftMin[i - l];
			cuda::GVec leftBB = leftMax[i - l];
			lenx = leftBB.x - leftAA.x;
			leny = leftBB.y - leftAA.y;
			lenz = leftBB.z - leftAA.z;
			float leftS = 2.0f * ((lenx * leny) + (lenx * lenz) + (leny * lenz));
			float leftCost = leftS * (i - l + 1);

			// 右侧 [i+1, r]
			cuda::GVec rightAA = rightMin[i + 1 - l];
			cuda::GVec rightBB = rightMax[i + 1 - l];
			lenx = rightBB.x - rightAA.x;
			leny = rightBB.y - rightAA.y;
			lenz = rightBB.z - rightAA.z;
			float rightS = 2.0f * ((lenx * leny) + (lenx * lenz) + (leny * lenz));
			float rightCost = rightS * (r - i);

			// 记录每个分割的最小答案
			float totalCost = leftCost + rightCost;
			if (totalCost < cost) {
				cost = totalCost;
				split = i;
			}
		}
		// 记录每个轴的最佳答案
		if (cost < Cost) {
			Cost = cost;
			Axis = axis;
			Split = split;
		}
	}

	// 按最佳轴分割
	if (Axis == 0) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpx);
	if (Axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpy);
	if (Axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpz);

	// 递归
	node->left_  = buildBVH_SAH(vertexes, triangles, l, Split, n);
	node->right_ = buildBVH_SAH(vertexes, triangles, Split + 1, r, n);

	return node;
}

cuda::GBVHNode* buildBVH_SAH_yz(cuda::GVec* vertexes, cuda::GTri*& triangles, int l, int r, int n) {
	if (l > r) return nullptr;

	cuda::GBVHNode* node = new cuda::GBVHNode();
	node->box_min.set(0.0f, 1145141919.0f, 1145141919.0f);
	node->box_max.set(0.0f, -1145141919.0f, -1145141919.0f);

	// 计算 AABB
	for (int i = l; i <= r; i++) {
		// 最小点 AA
		float miny = std::min(vertexes[triangles[i].p1].y, std::min(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
		float minz = std::min(vertexes[triangles[i].p1].z, std::min(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
		node->box_min.y = std::min(node->box_min.y, miny);
		node->box_min.z = std::min(node->box_min.z, minz);
		// 最大点 BB
		float maxy = std::max(vertexes[triangles[i].p1].y, std::max(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
		float maxz = std::max(vertexes[triangles[i].p1].z, std::max(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
		node->box_max.y = std::max(node->box_max.y, maxy);
		node->box_max.z = std::max(node->box_max.z, maxz);
	}

	// 不多于 n 个三角形 返回叶子节点
	if ((r - l + 1) <= n) {
		node->number_nodes = r - l + 1;
		node->index_node = l;
		return node;
	}

	// 否则递归建树
	float Cost = 1145141919.0f;
	int Axis = 1;
	int Split = (l + r) / 2;
	for (int axis = 1; axis < 3; axis++) {
		// 分别按 x，y，z 轴排序
		if (axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpy);
		if (axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpz);

		// leftMax[i]: [l, i] 中最大的 xyz 值
		// leftMin[i]: [l, i] 中最小的 xyz 值
		cuda::GVec* leftMax = new cuda::GVec[r - l + 1];
		cuda::GVec* leftMin = new cuda::GVec[r - l + 1];
		for (int i = 0; i < r - l + 1; i++)
		{
			leftMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
			leftMin[i].set(1145141919.0f, 1145141919.0f, 1145141919.0f);
		}
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = l; i <= r; i++) {
			cuda::GTri& t = triangles[i];
			int bias = (i == l) ? 0 : 1;  // 第一个元素特殊处理

			cuda::GVec p1 = vertexes[t.p1];
			cuda::GVec p2 = vertexes[t.p2];
			cuda::GVec p3 = vertexes[t.p3];

			leftMax[i - l].y = std::max(leftMax[i - l - bias].y, std::max(p1.y, std::max(p2.y, p3.y)));
			leftMax[i - l].z = std::max(leftMax[i - l - bias].z, std::max(p1.z, std::max(p2.z, p3.z)));

			leftMin[i - l].y = std::min(leftMin[i - l - bias].y, std::min(p1.y, std::min(p2.y, p3.y)));
			leftMin[i - l].z = std::min(leftMin[i - l - bias].z, std::min(p1.z, std::min(p2.z, p3.z)));
		}

		// rightMax[i]: [i, r] 中最大的 xyz 值
		// rightMin[i]: [i, r] 中最小的 xyz 值
		cuda::GVec* rightMax = new cuda::GVec[r - l + 1];
		cuda::GVec* rightMin = new cuda::GVec[r - l + 1];
		for (int i = 0; i < r - l + 1; i++)
		{
			rightMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
			rightMin[i].set(1145141919.0f, 1145141919.0f, 1145141919.0f);
		}
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = r; i >= l; i--) {
			cuda::GTri& t = triangles[i];
			int bias = (i == r) ? 0 : 1;  // 第一个元素特殊处理

			cuda::GVec p1 = vertexes[t.p1];
			cuda::GVec p2 = vertexes[t.p2];
			cuda::GVec p3 = vertexes[t.p3];

			rightMax[i - l].y = std::max(rightMax[i - l + bias].y, std::max(p1.y, std::max(p2.y, p3.y)));
			rightMax[i - l].z = std::max(rightMax[i - l + bias].z, std::max(p1.z, std::max(p2.z, p3.z)));

			rightMin[i - l].y = std::min(rightMin[i - l + bias].y, std::min(p1.y, std::min(p2.y, p3.y)));
			rightMin[i - l].z = std::min(rightMin[i - l + bias].z, std::min(p1.z, std::min(p2.z, p3.z)));
		}

		// 遍历寻找分割
		float cost = 1145141919.0f;
		int split = l;
		for (int i = l; i <= r - 1; i++) {
			float lenx, leny, lenz;
			// 左侧 [l, i]
			cuda::GVec leftAA = leftMin[i - l];
			cuda::GVec leftBB = leftMax[i - l];
			lenx = leftBB.x - leftAA.x;
			leny = leftBB.y - leftAA.y;
			lenz = leftBB.z - leftAA.z;
			float leftS = 2.0f * (leny * lenz);
			float leftCost = leftS * (i - l + 1);

			// 右侧 [i+1, r]
			cuda::GVec rightAA = rightMin[i + 1 - l];
			cuda::GVec rightBB = rightMax[i + 1 - l];
			lenx = rightBB.x - rightAA.x;
			leny = rightBB.y - rightAA.y;
			lenz = rightBB.z - rightAA.z;
			float rightS = 2.0f * (leny * lenz);
			float rightCost = rightS * (r - i);

			// 记录每个分割的最小答案
			float totalCost = leftCost + rightCost;
			if (totalCost < cost) {
				cost = totalCost;
				split = i;
			}
		}
		// 记录每个轴的最佳答案
		if (cost < Cost) {
			Cost = cost;
			Axis = axis;
			Split = split;
		}
	}

	// 按最佳轴分割
	if (Axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpy);
	if (Axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpz);

	// 递归
	node->left_ = buildBVH_SAH_yz(vertexes, triangles, l, Split, n);
	node->right_ = buildBVH_SAH_yz(vertexes, triangles, Split + 1, r, n);

	return node;
}

cuda::GBVHNode* buildBVH_SAH_xz(cuda::GVec* vertexes, cuda::GTri*& triangles, int l, int r, int n) {
	if (l > r) return nullptr;

	cuda::GBVHNode* node = new cuda::GBVHNode();
	node->box_min.set( 1145141919.0f,  0.0f,  1145141919.0f);
	node->box_max.set(-1145141919.0f,  0.0f, -1145141919.0f);

	// 计算 AABB
	for (int i = l; i <= r; i++) {
		// 最小点 AA
		float minx = std::min(vertexes[triangles[i].p1].x, std::min(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
		float minz = std::min(vertexes[triangles[i].p1].z, std::min(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
		node->box_min.x = std::min(node->box_min.x, minx);
		node->box_min.z = std::min(node->box_min.z, minz);
		// 最大点 BB
		float maxx = std::max(vertexes[triangles[i].p1].x, std::max(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
		float maxz = std::max(vertexes[triangles[i].p1].z, std::max(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
		node->box_max.x = std::max(node->box_max.x, maxx);
		node->box_max.z = std::max(node->box_max.z, maxz);
	}

	// 不多于 n 个三角形 返回叶子节点
	if ((r - l + 1) <= n) {
		node->number_nodes = r - l + 1;
		node->index_node = l;
		return node;
	}

	// 否则递归建树
	float Cost = 1145141919.0f;
	int Axis = 1;
	int Split = (l + r) / 2;
	for (int axis = 1; axis < 3; axis++) {
		// 分别按 x，y，z 轴排序
		if (axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpx);
		if (axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpz);

		// leftMax[i]: [l, i] 中最大的 xyz 值
		// leftMin[i]: [l, i] 中最小的 xyz 值
		cuda::GVec* leftMax = new cuda::GVec[r - l + 1];
		cuda::GVec* leftMin = new cuda::GVec[r - l + 1];
		for (int i = 0; i < r - l + 1; i++)
		{
			leftMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
			leftMin[i].set( 1145141919.0f,  1145141919.0f,  1145141919.0f);
		}
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = l; i <= r; i++) {
			cuda::GTri& t = triangles[i];
			int bias = (i == l) ? 0 : 1;  // 第一个元素特殊处理

			cuda::GVec p1 = vertexes[t.p1];
			cuda::GVec p2 = vertexes[t.p2];
			cuda::GVec p3 = vertexes[t.p3];

			leftMax[i - l].x = std::max(leftMax[i - l - bias].x, std::max(p1.x, std::max(p2.x, p3.x)));
			leftMax[i - l].z = std::max(leftMax[i - l - bias].z, std::max(p1.z, std::max(p2.z, p3.z)));

			leftMin[i - l].x = std::min(leftMin[i - l - bias].x, std::min(p1.x, std::min(p2.x, p3.x)));
			leftMin[i - l].z = std::min(leftMin[i - l - bias].z, std::min(p1.z, std::min(p2.z, p3.z)));
		}

		// rightMax[i]: [i, r] 中最大的 xyz 值
		// rightMin[i]: [i, r] 中最小的 xyz 值
		cuda::GVec* rightMax = new cuda::GVec[r - l + 1];
		cuda::GVec* rightMin = new cuda::GVec[r - l + 1];
		for (int i = 0; i < r - l + 1; i++)
		{
			rightMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
			rightMin[i].set( 1145141919.0f,  1145141919.0f,  1145141919.0f);
		}
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = r; i >= l; i--) {
			cuda::GTri& t = triangles[i];
			int bias = (i == r) ? 0 : 1;  // 第一个元素特殊处理

			cuda::GVec p1 = vertexes[t.p1];
			cuda::GVec p2 = vertexes[t.p2];
			cuda::GVec p3 = vertexes[t.p3];

			rightMax[i - l].x = std::max(rightMax[i - l + bias].x, std::max(p1.x, std::max(p2.x, p3.x)));
			rightMax[i - l].z = std::max(rightMax[i - l + bias].z, std::max(p1.z, std::max(p2.z, p3.z)));

			rightMin[i - l].x = std::min(rightMin[i - l + bias].x, std::min(p1.x, std::min(p2.x, p3.x)));
			rightMin[i - l].z = std::min(rightMin[i - l + bias].z, std::min(p1.z, std::min(p2.z, p3.z)));
		}

		// 遍历寻找分割
		float cost = 1145141919.0f;
		int split = l;
		for (int i = l; i <= r - 1; i++) {
			float lenx, leny, lenz;
			// 左侧 [l, i]
			cuda::GVec leftAA = leftMin[i - l];
			cuda::GVec leftBB = leftMax[i - l];
			lenx = leftBB.x - leftAA.x;
			leny = leftBB.y - leftAA.y;
			lenz = leftBB.z - leftAA.z;
			float leftS    = 2.0f * (lenx * lenz);
			float leftCost = leftS * (i - l + 1);

			// 右侧 [i+1, r]
			cuda::GVec rightAA = rightMin[i + 1 - l];
			cuda::GVec rightBB = rightMax[i + 1 - l];
			lenx = rightBB.x - rightAA.x;
			leny = rightBB.y - rightAA.y;
			lenz = rightBB.z - rightAA.z;
			float rightS    = 2.0f * (lenx * lenz);
			float rightCost = rightS * (r - i);

			// 记录每个分割的最小答案
			float totalCost = leftCost + rightCost;
			if (totalCost < cost) {
				cost = totalCost;
				split = i;
			}
		}
		// 记录每个轴的最佳答案
		if (cost  < Cost) {
			Cost  = cost;
			Axis  = axis;
			Split = split;
		}
	}

	// 按最佳轴分割
	if (Axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpx);
	if (Axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpz);

	// 递归
	node->left_  = buildBVH_SAH_xz(vertexes, triangles, l,         Split, n);
	node->right_ = buildBVH_SAH_xz(vertexes, triangles, Split + 1, r,     n);

	return node;
}

cuda::GBVHNode* buildBVH_SAH_xy(cuda::GVec* vertexes, cuda::GTri*& triangles, int l, int r, int n) {
	if (l > r) return nullptr;

	cuda::GBVHNode* node = new cuda::GBVHNode();
	node->box_min.set( 1145141919.0f,  1145141919.0f, 0.0f);
	node->box_max.set(-1145141919.0f, -1145141919.0f, 0.0f);

	// 计算 AABB
	for (int i = l; i <= r; i++) {
		// 最小点 AA
		float minx = std::min(vertexes[triangles[i].p1].x, std::min(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
		float miny = std::min(vertexes[triangles[i].p1].y, std::min(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
		node->box_min.x = std::min(node->box_min.x, minx);
		node->box_min.y = std::min(node->box_min.y, miny);
		// 最大点 BB
		float maxx = std::max(vertexes[triangles[i].p1].x, std::max(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
		float maxy = std::max(vertexes[triangles[i].p1].y, std::max(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
		node->box_max.x = std::max(node->box_max.x, maxx);
		node->box_max.y = std::max(node->box_max.y, maxy);
	}

	// 不多于 n 个三角形 返回叶子节点
	if ((r - l + 1) <= n) {
		node->number_nodes = r - l + 1;
		node->index_node = l;
		return node;
	}

	// 否则递归建树
	float Cost = 1145141919.0f;
	int Axis = 1;
	int Split = (l + r) / 2;
	for (int axis = 1; axis < 3; axis++) {
		// 分别按 x，y，z 轴排序
		if (axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpx);
		if (axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpy);

		// leftMax[i]: [l, i] 中最大的 xyz 值
		// leftMin[i]: [l, i] 中最小的 xyz 值
		cuda::GVec* leftMax = new cuda::GVec[r - l + 1];
		cuda::GVec* leftMin = new cuda::GVec[r - l + 1];
		for (int i = 0; i < r - l + 1; i++)
		{
			leftMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
			leftMin[i].set( 1145141919.0f,  1145141919.0f,  1145141919.0f);
		}
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = l; i <= r; i++) {
			cuda::GTri& t = triangles[i];
			int bias = (i == l) ? 0 : 1;  // 第一个元素特殊处理

			cuda::GVec p1 = vertexes[t.p1];
			cuda::GVec p2 = vertexes[t.p2];
			cuda::GVec p3 = vertexes[t.p3];

			leftMax[i - l].x = std::max(leftMax[i - l - bias].x, std::max(p1.x, std::max(p2.x, p3.x)));
			leftMax[i - l].y = std::max(leftMax[i - l - bias].y, std::max(p1.y, std::max(p2.y, p3.y)));

			leftMin[i - l].x = std::min(leftMin[i - l - bias].x, std::min(p1.x, std::min(p2.x, p3.x)));
			leftMin[i - l].y = std::min(leftMin[i - l - bias].y, std::min(p1.y, std::min(p2.y, p3.y)));
		}

		// rightMax[i]: [i, r] 中最大的 xyz 值
		// rightMin[i]: [i, r] 中最小的 xyz 值
		cuda::GVec* rightMax = new cuda::GVec[r - l + 1];
		cuda::GVec* rightMin = new cuda::GVec[r - l + 1];
		for (int i = 0; i < r - l + 1; i++)
		{
			rightMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
			rightMin[i].set( 1145141919.0f,  1145141919.0f,  1145141919.0f);
		}
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = r; i >= l; i--) {
			cuda::GTri& t = triangles[i];
			int bias = (i == r) ? 0 : 1;  // 第一个元素特殊处理

			cuda::GVec p1 = vertexes[t.p1];
			cuda::GVec p2 = vertexes[t.p2];
			cuda::GVec p3 = vertexes[t.p3];

			rightMax[i - l].x = std::max(rightMax[i - l + bias].x, std::max(p1.x, std::max(p2.x, p3.x)));
			rightMax[i - l].y = std::max(rightMax[i - l + bias].y, std::max(p1.y, std::max(p2.y, p3.y)));

			rightMin[i - l].x = std::min(rightMin[i - l + bias].x, std::min(p1.x, std::min(p2.x, p3.x)));
			rightMin[i - l].y = std::min(rightMin[i - l + bias].y, std::min(p1.y, std::min(p2.y, p3.y)));
		}

		// 遍历寻找分割
		float cost = 1145141919.0f;
		int split = l;
		for (int i = l; i <= r - 1; i++) {
			float lenx, leny, lenz;
			// 左侧 [l, i]
			cuda::GVec leftAA = leftMin[i - l];
			cuda::GVec leftBB = leftMax[i - l];
			lenx = leftBB.x - leftAA.x;
			leny = leftBB.y - leftAA.y;
			lenz = leftBB.z - leftAA.z;
			float leftS = 2.0f * (lenx * leny);
			float leftCost = leftS * (i - l + 1);

			// 右侧 [i+1, r]
			cuda::GVec rightAA = rightMin[i + 1 - l];
			cuda::GVec rightBB = rightMax[i + 1 - l];
			lenx = rightBB.x - rightAA.x;
			leny = rightBB.y - rightAA.y;
			lenz = rightBB.z - rightAA.z;
			float rightS = 2.0f * (lenx * leny);
			float rightCost = rightS * (r - i);

			// 记录每个分割的最小答案
			float totalCost = leftCost + rightCost;
			if (totalCost < cost) {
				cost = totalCost;
				split = i;
			}
		}
		// 记录每个轴的最佳答案
		if (cost < Cost) {
			Cost = cost;
			Axis = axis;
			Split = split;
		}
	}

	// 按最佳轴分割
	if (Axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpx);
	if (Axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpy);

	// 递归
	node->left_  = buildBVH_SAH_xy(vertexes, triangles, l,         Split, n);
	node->right_ = buildBVH_SAH_xy(vertexes, triangles, Split + 1, r,     n);

	return node;
}


//cuda::GBVHNode* buildBVH_SAH(cuda::GVec* vertexes, cuda::GTri* triangles, int l, int r, int n) {
//	if (l > r) return nullptr;
//
//	cpuMesh_pts = vertexes;
//	cpuMesh_tri = triangles;
//
//	cuda::GBVHNode* node = new cuda::GBVHNode();
//	node->box_min.set(1145141919.0f, 1145141919.0f, 1145141919.0f);
//	node->box_max.set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
//
//	// 计算 AABB
//	for (int i = l; i <= r; i++) {
//		// 最小点 AA
//		float minx = std::min(vertexes[triangles[i].p1].x, std::min(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
//		float miny = std::min(vertexes[triangles[i].p1].y, std::min(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
//		float minz = std::min(vertexes[triangles[i].p1].z, std::min(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
//		node->box_min.x = std::min(node->box_min.x, minx);
//		node->box_min.y = std::min(node->box_min.y, miny);
//		node->box_min.z = std::min(node->box_min.z, minz);
//		// 最大点 BB
//		float maxx = std::max(vertexes[triangles[i].p1].x, std::max(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
//		float maxy = std::max(vertexes[triangles[i].p1].y, std::max(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
//		float maxz = std::max(vertexes[triangles[i].p1].z, std::max(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
//		node->box_max.x = std::max(node->box_max.x, maxx);
//		node->box_max.y = std::max(node->box_max.y, maxy);
//		node->box_max.z = std::max(node->box_max.z, maxz);
//	}
//
//	// 不多于 n 个三角形 返回叶子节点
//	if ((r - l + 1) <= n) {
//		node->number_nodes = r - l + 1;
//		node->index_node = l;
//		return node;
//	}
//
//	// 否则递归建树
//	float Cost = 1145141919.0f;
//	int Axis = 0;
//	int Split = (l + r) / 2;
//	for (int axis = 0; axis < 3; axis++) {
//		// 分别按 x，y，z 轴排序
//		if (axis == 0) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpx);
//		if (axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpy);
//		if (axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpz);
//
//		// leftMax[i]: [l, i] 中最大的 xyz 值
//		// leftMin[i]: [l, i] 中最小的 xyz 值
//		cuda::GVec* leftMax = new cuda::GVec[r - l + 1]; 
//		cuda::GVec* leftMin = new cuda::GVec[r - l + 1];
//		for (int i = 0; i < r - l + 1; i++)
//		{
//			leftMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
//			leftMin[i].set(1145141919.0f, 1145141919.0f, 1145141919.0f);
//		}
//		// 计算前缀 注意 i-l 以对齐到下标 0
//		for (int i = l; i <= r; i++) {
//			cuda::GTri& t = triangles[i];
//			int bias = (i == l) ? 0 : 1;  // 第一个元素特殊处理
//
//			cuda::GVec p1 = vertexes[t.p1];
//			cuda::GVec p2 = vertexes[t.p2];
//			cuda::GVec p3 = vertexes[t.p3];
//
//			leftMax[i - l].x = std::max(leftMax[i - l - bias].x, std::max(p1.x, std::max(p2.x, p3.x)));
//			leftMax[i - l].y = std::max(leftMax[i - l - bias].y, std::max(p1.y, std::max(p2.y, p3.y)));
//			leftMax[i - l].z = std::max(leftMax[i - l - bias].z, std::max(p1.z, std::max(p2.z, p3.z)));
//
//			leftMin[i - l].x = std::min(leftMin[i - l - bias].x, std::min(p1.x, std::min(p2.x, p3.x)));
//			leftMin[i - l].y = std::min(leftMin[i - l - bias].y, std::min(p1.y, std::min(p2.y, p3.y)));
//			leftMin[i - l].z = std::min(leftMin[i - l - bias].z, std::min(p1.z, std::min(p2.z, p3.z)));
//		}
//
//		// rightMax[i]: [i, r] 中最大的 xyz 值
//		// rightMin[i]: [i, r] 中最小的 xyz 值
//		cuda::GVec* rightMax = new cuda::GVec[r - l + 1];
//		cuda::GVec* rightMin = new cuda::GVec[r - l + 1];
//		for (int i = 0; i < r - l + 1; i++)
//		{
//			rightMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
//			rightMin[i].set(1145141919.0f, 1145141919.0f, 1145141919.0f);
//		}
//		// 计算前缀 注意 i-l 以对齐到下标 0
//		for (int i = r; i >= l; i--) {
//			cuda::GTri& t = triangles[i];
//			int bias = (i == r) ? 0 : 1;  // 第一个元素特殊处理
//
//			cuda::GVec p1 = vertexes[t.p1];
//			cuda::GVec p2 = vertexes[t.p2];
//			cuda::GVec p3 = vertexes[t.p3];
//
//			rightMax[i - l].x = std::max(rightMax[i - l + bias].x, std::max(p1.x, std::max(p2.x, p3.x)));
//			rightMax[i - l].y = std::max(rightMax[i - l + bias].y, std::max(p1.y, std::max(p2.y, p3.y)));
//			rightMax[i - l].z = std::max(rightMax[i - l + bias].z, std::max(p1.z, std::max(p2.z, p3.z)));
//
//			rightMin[i - l].x = std::min(rightMin[i - l + bias].x, std::min(p1.x, std::min(p2.x, p3.x)));
//			rightMin[i - l].y = std::min(rightMin[i - l + bias].y, std::min(p1.y, std::min(p2.y, p3.y)));
//			rightMin[i - l].z = std::min(rightMin[i - l + bias].z, std::min(p1.z, std::min(p2.z, p3.z)));
//		}
//
//		// 遍历寻找分割
//		float cost = 1145141919.0f;
//		int split = l;
//		for (int i = l; i <= r - 1; i++) {
//			float lenx, leny, lenz;
//			// 左侧 [l, i]
//			cuda::GVec leftAA = leftMin[i - l];
//			cuda::GVec leftBB = leftMax[i - l];
//			lenx = leftBB.x - leftAA.x;
//			leny = leftBB.y - leftAA.y;
//			lenz = leftBB.z - leftAA.z;
//			float leftS = 2.0f * ((lenx * leny) + (lenx * lenz) + (leny * lenz));
//			float leftCost = leftS * (i - l + 1);
//
//			// 右侧 [i+1, r]
//			cuda::GVec rightAA = rightMin[i + 1 - l];
//			cuda::GVec rightBB = rightMax[i + 1 - l];
//			lenx = rightBB.x - rightAA.x;
//			leny = rightBB.y - rightAA.y;
//			lenz = rightBB.z - rightAA.z;
//			float rightS = 2.0f * ((lenx * leny) + (lenx * lenz) + (leny * lenz));
//			float rightCost = rightS * (r - i);
//
//			// 记录每个分割的最小答案
//			float totalCost = leftCost + rightCost;
//			if (totalCost < cost) {
//				cost = totalCost;
//				split = i;
//			}
//		}
//		// 记录每个轴的最佳答案
//		if (cost < Cost) {
//			Cost = cost;
//			Axis = axis;
//			Split = split;
//		}
//	}
//
//	// 按最佳轴分割
//	if (Axis == 0) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpx);
//	if (Axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpy);
//	if (Axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpz);
//
//	// 递归
//	node->left_  = buildBVH_SAH(vertexes, triangles, l, Split, n);
//	node->right_ = buildBVH_SAH(vertexes, triangles, Split + 1, r, n);
//
//	return node;
//}

///////////////////////////////////////////////////////////////////////////////////////////
//										接口函数  
///////////////////////////////////////////////////////////////////////////////////////////

namespace cuda
{
	extern "C"
	{

		//__device__ GVec* entireMesh_pts = NULL;
		//__device__ GTri* entireMesh_tri = NULL;




		//-----------------------------------------------------------------------------------------
		//								   测试函数，向量相加  
		//-----------------------------------------------------------------------------------------

		int vectorAdd(int c[], int a[], int b[], int size)
		{
			int result = -1;
			int* dev_a = 0;
			int* dev_b = 0;
			int* dev_c = 0;
			cudaError_t cudaStatus;

			// 选择用于运行的GPU  
			cudaStatus = cudaSetDevice(0);
			if (cudaStatus != cudaSuccess) {
				result = 1;
				goto Error;
			}

			// 在GPU中为变量dev_a、dev_b、dev_c分配内存空间.  
			cudaStatus = cudaMalloc((void**)&dev_c, size * sizeof(int));
			if (cudaStatus != cudaSuccess) {
				result = 2;
				goto Error;
			}
			cudaStatus = cudaMalloc((void**)&dev_a, size * sizeof(int));
			if (cudaStatus != cudaSuccess) {
				result = 3;
				goto Error;
			}
			cudaStatus = cudaMalloc((void**)&dev_b, size * sizeof(int));
			if (cudaStatus != cudaSuccess) {
				result = 4;
				goto Error;
			}

			// 从主机内存复制数据到GPU内存中.  
			cudaStatus = cudaMemcpy(dev_a, a, size * sizeof(int), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 5;
				goto Error;
			}
			cudaStatus = cudaMemcpy(dev_b, b, size * sizeof(int), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 6;
				goto Error;
			}

			// 启动GPU内核函数  
			addKernel << <1, size >> > (dev_c, dev_a, dev_b);

			// 采用cudaDeviceSynchronize等待GPU内核函数执行完成并且返回遇到的任何错误信息  
			cudaStatus = cudaDeviceSynchronize();
			if (cudaStatus != cudaSuccess) {
				result = 7;
				goto Error;
			}

			// 从GPU内存中复制数据到主机内存中  
			cudaStatus = cudaMemcpy(c, dev_c, size * sizeof(int), cudaMemcpyDeviceToHost);
			if (cudaStatus != cudaSuccess) {
				result = 8;
				goto Error;
			}

			result = 0;

			// 重置CUDA设备，在退出之前必须调用cudaDeviceReset  
			cudaStatus = cudaDeviceReset();
			if (cudaStatus != cudaSuccess) {
				return 9;
			}
		Error:
			//释放设备中变量所占内存  
			cudaFree(dev_c);
			cudaFree(dev_a);
			cudaFree(dev_b);

			return result;
		}


		//-----------------------------------------------------------------------------------------
		//										输入  
		//-----------------------------------------------------------------------------------------
		int importMesh(GVec* p, int p_size, GTri* t, int t_size/*, GVec out[]*/)
		{
			int result = -1;
			cudaError_t cudaStatus;

			cpuMesh_pts = new cuda::GVec[p_size];
			cpuMesh_tri = new cuda::GTri[t_size];

			// 选择用于运行的GPU  
			cudaStatus = cudaSetDevice(0);
			if (cudaStatus != cudaSuccess) {
				result = 1;
				goto Error;
			}

			// 在GPU中为变量dev_a、dev_b、dev_c分配内存空间.
			cudaStatus = cudaMalloc((void**)&gpu_mesh_pts, p_size * sizeof(cuda::GVec));
			if (cudaStatus != cudaSuccess) {
				result = 2;
				goto Error;
			}
			cudaStatus = cudaMalloc((void**)&gpu_mesh_tri, t_size * sizeof(cuda::GTri));
			if (cudaStatus != cudaSuccess) {
				result = 3;
				goto Error;
			}

			// 从主机内存复制数据到GPU内存中.  
			cudaStatus = cudaMemcpy(gpu_mesh_pts, p, p_size * sizeof(cuda::GVec), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 4;
				goto Error;
			}
			cudaStatus = cudaMemcpy(gpu_mesh_tri, t, t_size * sizeof(cuda::GTri), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 5;
				goto Error;
			}

			gpu_number_pts = p_size;
			gpu_number_tri = t_size;

			//bvhTree_root = buildBVH(p, t, 0, t_size - 1, 128);
			//bvhTree_root = buildBVH_SAH(p, t, 0, t_size - 1, 128);

			// 采用cudaDeviceSynchronize等待GPU内核函数执行完成并且返回遇到的任何错误信息  
			cudaStatus = cudaDeviceSynchronize();
			if (cudaStatus != cudaSuccess) {
				result = 6;
				goto Error;
			}

			result = 0;

			//// 重置CUDA设备，在退出之前必须调用cudaDeviceReset  
			//cudaStatus = cudaDeviceReset();
			//if (cudaStatus != cudaSuccess) {
			//	return 7;
			//}

		Error:
			return result;
		}

		int  importPts(GVec* p, int p_size)
		{
			int result = -1;
			cudaError_t cudaStatus;

			gpu_number_pts = p_size;

			// 选择用于运行的GPU  
			cudaStatus = cudaSetDevice(0);
			if (cudaStatus != cudaSuccess) {
				result = 1;
				goto Error;
			}

			// 在GPU中为变量dev_a、dev_b、dev_c分配内存空间.
			cudaStatus = cudaMalloc((void**)&gpu_mesh_pts, p_size * sizeof(cuda::GVec));
			if (cudaStatus != cudaSuccess) {
				result = 2;
				goto Error;
			}

			// 从主机内存复制数据到GPU内存中.  
			cudaStatus = cudaMemcpy(gpu_mesh_pts, p, p_size * sizeof(cuda::GVec), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 4;
				goto Error;
			}

			// 采用cudaDeviceSynchronize等待GPU内核函数执行完成并且返回遇到的任何错误信息  
			cudaStatus = cudaDeviceSynchronize();
			if (cudaStatus != cudaSuccess) {
				result = 6;
				goto Error;
			}

			result = 0;

			//// 重置CUDA设备，在退出之前必须调用cudaDeviceReset  
			//cudaStatus = cudaDeviceReset();
			//if (cudaStatus != cudaSuccess) {
			//	return 7;
			//}
		Error:
			return result;
		}

		int  copyTrisIn(cuda::GTri* t, int t_size)
		{
			//// 启动GPU内核函数
			//dim3 block(BLOCK_SIZE, BLOCK_SIZE, 1);

			//int GRID_SIZE = ceil(sqrt(ceil(t_size / (BLOCK_SIZE * BLOCK_SIZE))));
			//dim3 grid(GRID_SIZE, GRID_SIZE, 1);

			//gpu_copy_tris << <grid, block >> > (cuda::GTri * t, int t_size);

			int result = -1;

			cudaError_t cudaStatus = cudaMemcpy(gpu_mesh_pts, t, t_size * sizeof(cuda::GTri), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 4;
			}

			return result;
		}

		//-----------------------------------------------------------------------------------------
		//										输出  
		//-----------------------------------------------------------------------------------------
		int  emportMesh(GVec* p, int& p_size, GTri* t, int& t_size)
		{
			int result = -1;
			cudaError_t cudaStatus;

			// 选择用于运行的GPU  
			cudaStatus = cudaSetDevice(0);
			if (cudaStatus != cudaSuccess) {
				result = 1;
				goto Error;
			}

			p_size = gpu_number_pts;
			t_size = gpu_number_tri;

			// 从GPU内存中复制数据到主机内存中  
			cudaStatus = cudaMemcpy(p, gpu_mesh_pts, gpu_number_pts * sizeof(cuda::GVec), cudaMemcpyDeviceToHost);
			if (cudaStatus != cudaSuccess) {
				result = 4;
				goto Error;
			}

			cudaStatus = cudaMemcpy(t, gpu_mesh_tri, gpu_number_tri * sizeof(cuda::GTri), cudaMemcpyDeviceToHost);
			if (cudaStatus != cudaSuccess) {
				result = 5;
				goto Error;
			}

			// 采用cudaDeviceSynchronize等待GPU内核函数执行完成并且返回遇到的任何错误信息  
			//cudaStatus = cudaDeviceSynchronize();
			//if (cudaStatus != cudaSuccess) {
			//	result = 6;
			//	goto Error;
			//}

			//cudaFree(entireMesh_pts);
			//cudaFree(entireMesh_tri);
			result = 0;

			//// 重置CUDA设备，在退出之前必须调用cudaDeviceReset  
			//cudaStatus = cudaDeviceReset();
			//if (cudaStatus != cudaSuccess) {
			//	return 7;
			//}

		Error:
			//释放设备中变量所占内存  
			//cudaFree(entireMesh_pts);
			//cudaFree(entireMesh_tri);

			return result;
		}

		//-------------------------------------------------------------------------------------
		//                                  释放计算显存
		//-------------------------------------------------------------------------------------

		int freeGPU()
		{
			// 重置CUDA设备，在退出之前必须调用cudaDeviceReset  
			cudaError_t cudaStatus = cudaDeviceReset();
			if (cudaStatus != cudaSuccess) {
				return 7;
			}

			cudaFree(gpu_mesh_pts);
			cudaFree(gpu_mesh_tri);

			delete cpuMesh_pts;
			delete cpuMesh_tri;
		}

		//-------------------------------------------------------------------------------------
		//                                  变换网格点位置
		//-------------------------------------------------------------------------------------
		int transMesh(float* trans, int n, float& timeEllp)
		{
			float a[16] = {0};
			for (int i = 0; i < 16; i++)
			{
				a[i] = trans[i];
				float b = trans[i];
			}

			// cuda计时初始化
			cudaEvent_t start, stop;
			cudaEventCreate(&start);
			cudaEventCreate(&stop);
			cudaEventRecord(start);  // 记录起始时间戳

			int result = -1;
			cudaError_t cudaStatus;
			float* dev_m = 0;

			// 选择用于运行的GPU  
			cudaStatus = cudaSetDevice(0);
			if (cudaStatus != cudaSuccess) {
				result = 1;
				goto Error;
			}

			// 在GPU中为变量dev_a、dev_b、dev_c分配内存空间.
			cudaStatus = cudaMalloc((void**)&dev_m, n * sizeof(float));
			if (cudaStatus != cudaSuccess) {
				result = 2;
				goto Error;
			}
			cudaStatus = cudaMemcpy(dev_m, trans, n * sizeof(float), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 3;
				goto Error;
			}

			// 启动GPU内核函数
			dim3 block(BLOCK_SIZE, BLOCK_SIZE, 1);

			int GRID_SIZE = ceil(sqrt(ceil(gpu_number_pts / (BLOCK_SIZE*BLOCK_SIZE) )));
			dim3 grid(GRID_SIZE, GRID_SIZE, 1);
			
			gpu_transform_points << <grid, block >> >  (gpu_mesh_pts, gpu_number_pts, dev_m);

			cudaEventRecord(stop);   // 记录结束时间戳
			cudaEventSynchronize(stop);  // 等待核函数执行完成
			// 计算时间差
			cudaEventElapsedTime(&timeEllp, start, stop);

		Error:
			//释放设备中变量所占内存  
			//cudaFree(entireMesh_pts);

			return result;
		}

		//-------------------------------------------------------------------------------------
		//                                  射线法
		//-------------------------------------------------------------------------------------

		void testBVHNode(GMesh& _meshIn, cuda::GBVHNode*& outBox)
		{
			outBox = buildBVH_SAH(_meshIn.p, _meshIn.t, 0, _meshIn.t_size - 1, 256);
		}

		// 和 aabb 盒子求交，没有交点则返回 -1
		float hitAABB(cuda::GRay r, cuda::GVec AA, cuda::GVec BB)
		{
			float t0 = -INFINITY;
			float t1 = INFINITY;

			float startP[3] = { r.startPoint.x, r.startPoint.y, r.startPoint.z };
			float dir[3] = { r.direction.x , r.direction.y , r.direction.z };
			float min[3] = { AA.x, AA.y, AA.z };
			float max[3] = { BB.x, BB.y, BB.z };

			for (int i = 0; i < 3; i++)
			{
				if (fabs(dir[i]) < 0.001)                         // 方向向量在某个平面内
				{
					if (startP[i] < min[i] || startP[i] > max[i]) // 如果平面不在包围盒范围内，不可能相交
					{
						return -1;
					}
				}
				else
				{
					float t00 = (min[i] - startP[i]) / dir[i];
					float t11 = (max[i] - startP[i]) / dir[i];

					t0 = std::max(t00, t0);
					t1 = std::min(t11, t1);
				}
			}

			return (t1 >= t0) ? ((t0 > 0.0) ? (t0) : (t1)) : (-1);
		}

		// 光线和三角形求交 
		float hitTriangle(cuda::GTriangle triangle, cuda::GRay ray)
		{
			//cuda::GVec p1 = triangle.p1, p2 = triangle.p2, p3 = triangle.p3;
			//cuda::GVec S = ray.startPoint;						// 射线起点
			//cuda::GVec d = ray.direction;						// 射线方向
			//cuda::GVec N = (p2.minus(p1)).cross(p3.minus(p1));  // 法向量
			//N.normalize();										// 单位法向量
			//if (N.dot(d) > 0.0f) N = N.inverse();				// 获取正确的法向量

			//// 如果视线和三角形平行
			//if (fabs(N.dot(d)) < 0.0001f) return INFINITY;

			//// 距离
			//float t = (N.dot(p1) - S.dot(N)) / d.dot(N);
			//if (t < 0.0005f) return INFINITY;					// 如果三角形在光线背面

			//// 交点计算
			//cuda::GVec P = S.add(d.multi(t));

			//// 判断交点是否在三角形中
			//cuda::GVec c1 = (p2.minus(p1)).cross(P.minus(p1));
			//cuda::GVec c2 = (p3.minus(p2)).cross(P.minus(p2));
			//cuda::GVec c3 = (p1.minus(p3)).cross(P.minus(p3));
			//if (c1.dot(N) >= 0 && c2.dot(N) >= 0 && c3.dot(N) >= 0) return t;
			//if (c1.dot(N) < 0 && c2.dot(N) < 0 && c3.dot(N) < 0) return t;

			//return INFINITY;

			/////////////////////////////////////////////////////////////////////////////////////////

			float shot_dis = INFINITY;
			// 获得这个三角形三个点
			float p1[3] = { triangle.p1.x, triangle.p1.y, triangle.p1.z };
			float p2[3] = { triangle.p2.x, triangle.p2.y, triangle.p2.z };
			float p3[3] = { triangle.p3.x, triangle.p3.y, triangle.p3.z };
			// 获得射线起始点和方向
			float S[3] = { ray.startPoint.x, ray.startPoint.y, ray.startPoint.z};		// 射线起点
			float d[3] = { 1.0f, 0.0f, 0.0f };											// 射线方向
			// 计算三角形法向量
			float p3_p1[3] = { 0.0f, 0.0f, 0.0f };
			float p2_p1[3] = { 0.0f, 0.0f, 0.0f };
			for (int i = 0; i < 3; i++)
			{
				p3_p1[i] = p3[i] - p1[i];
				p2_p1[i] = p2[i] - p1[i];
			}
			float N[3] = { p3_p1[1] * p2_p1[2] - p3_p1[2] * p2_p1[1], p3_p1[2] * p2_p1[0] - p3_p1[0] * p2_p1[2], p3_p1[0] * p2_p1[1] - p3_p1[1] * p2_p1[0] }; // 法向量

			float dist = sqrt(N[0] * N[0] + N[1] * N[1] + N[2] * N[2]);// 单位法向量
			N[0] *= 1.0f / dist;
			N[1] *= 1.0f / dist;
			N[2] *= 1.0f / dist;

			if (N[0] * d[0] + N[1] * d[1] + N[2] * d[2] > 0.0f)   // 获取正确的法向量
			{
				N[0] = -1 * N[0];
				N[1] = -1 * N[1];
				N[2] = -1 * N[2];
			}

			// 如果视线和三角形平行
			if (fabs(N[0] * d[0] + N[1] * d[1] + N[2] * d[2]) < 0.0005f)
				shot_dis = INFINITY;

			// 距离
			float t = ((N[0] * p1[0] + N[1] * p1[1] + N[2] * p1[2]) - (N[0] * S[0] + N[1] * S[1] + N[2] * S[2])) / (N[0] * d[0] + N[1] * d[1] + N[2] * d[2]);
			if (t < 0.0005f)
				shot_dis = INFINITY;							// 如果三角形在光线背面

			// 交点计算
			float P[3] = { 0.0f, 0.0f, 0.0f };
			for (int i = 0; i < 3; i++)
			{
				P[i] = S[i] + d[i] * t;
			}

			// 判断交点是否在三角形中
			float c_p2_p1[3] = { 0.0f, 0.0f, 0.0f };
			float c_p3_p2[3] = { 0.0f, 0.0f, 0.0f };
			float c_p1_p3[3] = { 0.0f, 0.0f, 0.0f };
			float c_P_p1[3] = { 0.0f, 0.0f, 0.0f };
			float c_P_p2[3] = { 0.0f, 0.0f, 0.0f };
			float c_P_p3[3] = { 0.0f, 0.0f, 0.0f };
			for (int i = 0; i < 3; i++)
			{
				c_p2_p1[i] = p2[i] - p1[i];
				c_p3_p2[i] = p3[i] - p2[i];
				c_p1_p3[i] = p1[i] - p3[i];
				c_P_p1[i] = P[i] - p1[i];
				c_P_p2[i] = P[i] - p2[i];
				c_P_p3[i] = P[i] - p3[i];
			}

			float c1[3] = { c_p2_p1[1] * c_P_p1[2] - c_p2_p1[2] * c_P_p1[1], c_p2_p1[2] * c_P_p1[0] - c_p2_p1[0] * c_P_p1[2], c_p2_p1[0] * c_P_p1[1] - c_p2_p1[1] * c_P_p1[0] }; // 法向量
			float c2[3] = { c_p3_p2[1] * c_P_p2[2] - c_p3_p2[2] * c_P_p2[1], c_p3_p2[2] * c_P_p2[0] - c_p3_p2[0] * c_P_p2[2], c_p3_p2[0] * c_P_p2[1] - c_p3_p2[1] * c_P_p2[0] };
			float c3[3] = { c_p1_p3[1] * c_P_p3[2] - c_p1_p3[2] * c_P_p3[1], c_p1_p3[2] * c_P_p3[0] - c_p1_p3[0] * c_P_p3[2], c_p1_p3[0] * c_P_p3[1] - c_p1_p3[1] * c_P_p3[0] };

			if ((N[0] * c1[0] + N[1] * c1[1] + N[2] * c1[2]) >= 0 && (N[0] * c2[0] + N[1] * c2[1] + N[2] * c2[2]) >= 0 && (N[0] * c3[0] + N[1] * c3[1] + N[2] * c3[2]) >= 0)
				shot_dis = t;
			if ((N[0] * c1[0] + N[1] * c1[1] + N[2] * c1[2]) < 0 && (N[0] * c2[0] + N[1] * c2[1] + N[2] * c2[2]) < 0 && (N[0] * c3[0] + N[1] * c3[1] + N[2] * c3[2]) < 0)
				shot_dis = t;

			return shot_dis;
		}

		// 暴力查数组
		GHitResult hitTriangleArray(cuda::GRay ray, GMesh& _meshIn, int l, int r)
		{
			GHitResult res;
			for (int i = l; i <= r; i++) {
				int tx = _meshIn.t[i].p1; int ty = _meshIn.t[i].p2; int tz = _meshIn.t[i].p3;
				cuda::GTriangle tri(_meshIn.p[tx], _meshIn.p[ty], _meshIn.p[tz]);
				float d = hitTriangle(tri, ray);

				if (d < INFINITY && d < res.distance) {
					res.distance = d;
					res.triangle = &_meshIn.t[i];
				}
			}
			return res;
		}

		// 在 BVH 上遍历求交
		GHitResult hitBVH(cuda::GRay ray, GMesh& _meshIn, cuda::GBVHNode* root)
		{
			if (root == NULL) return GHitResult();

			// 是叶子 暴力查
			if (root->number_nodes > 0) {
				return hitTriangleArray(ray, _meshIn, root->index_node, root->number_nodes + root->index_node - 1);
			}

			// 和左右子树 AABB 求交
			float d1 = INFINITY, d2 = INFINITY;
			if (root->left_)  d1 = hitAABB(ray, root->left_->box_min , root->left_->box_max);
			if (root->right_) d2 = hitAABB(ray, root->right_->box_min, root->right_->box_max);

			// 递归结果
			GHitResult r1, r2;
			if (d1 > 0) r1 = hitBVH(ray, _meshIn, root->left_);
			if (d2 > 0) r2 = hitBVH(ray, _meshIn, root->right_);

			return r1.distance < r2.distance ? r1 : r2;
		}

		// 对临时输入的Mesh进行光线跟踪
		GHitResult shotMeshTemp(GMesh& _meshIn, cuda::GRay ray/*, cuda::GBVHNode* &outBox*/)
		{
			//将三角网格取出
			int p_size = _meshIn.p_size;
			int t_size = _meshIn.t_size;
			//int res = emportMesh(cpuMesh_pts, p_size, cpuMesh_tri, t_size);
			cuda::GBVHNode* outBox = buildBVH_SAH(_meshIn.p, _meshIn.t, 0, t_size-1, 64);

			//outBox = buildBVH_SAH(_meshIn.p, _meshIn.t, 0, _meshIn.t_size - 1, 256);

			GHitResult res = hitBVH(ray, _meshIn, outBox);

			return res;
		}

		///////////////////////////////////////////////////////////////////////////////////////////////////////////
		//                                        直接相关函数
		///////////////////////////////////////////////////////////////////////////////////////////////////////////


		//__device__ cuda::GBVHElem* gpu_bvhTree;
		//__device__ cuda::GOneDexel* gpu_yzDexel;

		__global__  void gpu_shoot_YZ(cuda::GVec* _mesh_pts, int _num_pts, cuda::GTri* _mesh_tri, int _num_tri, cuda::GBVHElem* _bvhTree, cuda::GOneDexel* gpu_yzDexel, int _num_yzDexel)
		{
			int ind = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			if (ind < _num_pts) // 线程索引小于点云数
			{
				//mesh_tris[ind];

				__syncthreads();
			}
		}

		__global__  void gpu_shoot_leafsAABB(cuda::GOneDexel* gpu_yzDexel, int _ray_id, cuda::GBVHElem* _bvhTree, int _num_treeNode)
		{
			// 放入共享内存
			extern __shared__ float s[];
			float* thread_val  = (float*)s;
			bool*  thread_bool = (bool*)&thread_val[_num_treeNode];

			__shared__ bool res_bool;
			__shared__ float res_val;
			__shared__ int   box_idx;

			int ind = threadIdx.x;
			if (ind < _num_treeNode)
			{
				thread_bool[ind] = true;
				thread_val[ind]  = 0.0;
			}

			if (ind == 0) { // 通常由第一个线程进行初始化
				res_bool = false;
				res_val  = INFINITY;
				box_idx  = -1;
			}

			__syncthreads();

			float t0 = -INFINITY;
			float t1 = INFINITY;

			float min[3] = { _bvhTree[ind].box_min.x, _bvhTree[ind].box_min.y, _bvhTree[ind].box_min.z };
			float max[3] = { _bvhTree[ind].box_max.x, _bvhTree[ind].box_max.y, _bvhTree[ind].box_max.z };
			float dir[3] = { 1.0f, 0.0f, 0.0f };

			for (int i = 0; i < 3; i++)
			{
				if (fabs(dir[i]) < 0.001)                         // 方向向量在某个平面内
				{
					if (gpu_yzDexel[_ray_id].startPt[i] < min[i] || gpu_yzDexel[_ray_id].startPt[i] > max[i]) // 如果平面不在包围盒范围内，不可能相交
					{
						thread_bool[ind] = thread_bool[ind] && false; // false表示没发生相交
					}
				}
			}

			__syncthreads();

			if (thread_bool[ind] == true)
			{
				for (int i = 0; i < 3; i++)
				{
					if (fabs(dir[i]) > 0.001)
					{
						float t00 = (min[i] - gpu_yzDexel[_ray_id].startPt[i]) / dir[i];
						float t11 = (max[i] - gpu_yzDexel[_ray_id].startPt[i]) / dir[i];

						t0 = fmaxf(t00, t0);
						t1 = fminf(t11, t1);
					}
				}
				thread_val[ind] = (t1 >= t0) ? ((t0 > 0.0) ? (t0) : (t1)) : (-1);
			}

			__syncthreads();

			for (int index = 0; index < _num_treeNode; index++)
			{
				__syncthreads();
				if (ind == index)
				{
					res_bool = res_bool || thread_bool[ind];
				}
			}

			__syncthreads();
			
			if (res_bool)
			{
				for (int index = 0; index < _num_treeNode; index++)
				{
					__syncthreads();
					if (ind == index)
					{
						if (thread_bool[ind] == true && thread_val[ind] < res_val && thread_val[ind] > 0)
						{
							res_val = thread_val[ind];
							box_idx = ind;
						}
					}
				}
			}

			__syncthreads();

			if (ind == 0)
			{
				gpu_yzDexel[_ray_id].if_intersect = res_bool;
				if (res_bool)
				{
					gpu_yzDexel[_ray_id].interPt[0] = res_val;
					gpu_yzDexel[_ray_id].box_idx[0] = 5;
				}
			}
				
			////----使用shared memory--------------------------------------------------------------
			//int tid = threadIdx.x;
			////int tid = (blockIdx.y* gridDim.x + blockIdx.x)* (blockDim.x* blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			//__shared__ double aaa;
			//extern __shared__ double s[];
			//double* s_Para = (double*)s;

			//if (tid < _num_treeNode)
			//	s_Para[tid] = 1.0;

			//if (tid == 0) { // 通常由第一个线程进行初始化
			//	aaa = 0.0;
			//}
			//__syncthreads();

			//for (int index = 0; index < _num_treeNode; index++)
			//{
			//	__syncthreads();
			//	if (tid == index)
			//	{
			//		aaa += s_Para[tid];
			//	}
			//}

			//if (tid == 0)
			//{
			//	gpu_yzDexel[_ray_id].interPt = (float)aaa;
			//	gpu_yzDexel[_ray_id].box_idx = _ray_id;
			//}
				

		}

		__global__  void gpu_shoot_Box(cuda::GOneDexel* gpu_yzDexel, int offset, cuda::GBVHElem* _bvhTree, int _num_treeNode)
		{
			// 放入共享内存
			extern __shared__ cuda::GBVHElem tree[];

			int ind_block = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			if (ind_block == 0) // 通常由第一个线程进行初始化
			{
				for (int i = 0; i < _num_treeNode; i++) {
					tree[i] = _bvhTree[i];
				}
			}

			if (ind_block < RUNTIME_PARALLEL_LIMIT) // 线程索引小于点云数
			{
				gpu_shoot_leafsAABB << <1, _num_treeNode, _num_treeNode * sizeof(double)>> > (gpu_yzDexel+ offset, ind_block, _bvhTree, _num_treeNode);

				__syncthreads();
			}
		}

		__global__  void gpu_shoot_Box2(cuda::GOneDexel* gpu_yzDexel, int _num_allDexels, cuda::GBVHElem* _bvhTree, int _num_treeNode)
		{
			// 放入共享内存
			extern __shared__ cuda::GBVHElem tree[];

			int ind_block = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			if (ind_block % BLOCK_RAW == 0) // 通常由第一个线程进行初始化
			{
				for (int i = 0; i < _num_treeNode; i++) {
					tree[i] = _bvhTree[i];
				}
			}

			float dir[3] = { 1.0f, 0.0f, 0.0f };

			if (ind_block < _num_allDexels) // 线程索引小于点云数
			{
				bool   res_bool = false;
				float  res_val = INFINITY;
				int    box_idx = -1;
				float  t0 = -INFINITY;
				float  t1 = INFINITY;

				for (int ind = 0; ind < _num_treeNode; ind++)
				{
					///////////////////////////////////////////////////////////////////////////////
					float  thread_val_this  = 0.0f;
					bool   thread_bool_this = true;
					//float  t0				= -INFINITY;
					//float  t1				= INFINITY;

					float min[3] = { tree[ind].box_min.x, tree[ind].box_min.y, tree[ind].box_min.z };
					float max[3] = { tree[ind].box_max.x, tree[ind].box_max.y, tree[ind].box_max.z };

					for (int i = 0; i < 3; i++)
					{
						if (fabs(dir[i]) < 0.001)							  // 方向向量在某个平面内
						{
							if (gpu_yzDexel[ind_block].startPt[i] < min[i] || gpu_yzDexel[ind_block].startPt[i] > max[i]) // 如果平面不在包围盒范围内，不可能相交
							{
								thread_bool_this = false; // false表示没发生相交,3个方向有一个放向认定无交集thread_bool_this就是false
								break;
							}
						}
					}

					res_bool = res_bool || thread_bool_this;				  // 或，表示只要与一个包围盒相交就认定不算空

					if (thread_bool_this == true)							  // 如果确实相交
					{
						for (int i = 0; i < 3; i++)
						{
							if (fabs(dir[i]) > 0.001)
							{
								float t00 = (min[i] - gpu_yzDexel[ind_block].startPt[i]) / dir[i];
								float t11 = (max[i] - gpu_yzDexel[ind_block].startPt[i]) / dir[i];

								t0 = fmaxf(t00, t0);
								t1 = fminf(t11, t1);
							}
						}
						thread_val_this = (t1 >= t0) ? ((t0 > 0.0) ? (t0) : (t1)) : (-1);

						if (thread_val_this < res_val)
						{
							res_val = thread_val_this;
							box_idx = ind;
						}	
					}
				}

				gpu_yzDexel[ind_block].if_intersect = res_bool;
				gpu_yzDexel[ind_block].interPt[0] = res_val;
				gpu_yzDexel[ind_block].box_idx[0] = box_idx;

				__syncthreads();
			}
		}

		__global__  void gpu_shoot_Box_yz(cuda::GOneDexel* gpu_yzDexel, int _num_allDexels, cuda::GBVHElem* _bvhTree, int _num_treeNode)
		{
			// 放入共享内存
			extern __shared__ cuda::GBVHElem tree[];

			int ind_block = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			if (ind_block % BLOCK_RAW == 0) // 通常由第一个线程进行初始化
			{
				for (int i = 0; i < _num_treeNode; i++) {
					tree[i] = _bvhTree[i];
				}
			}

			__syncthreads();

			float dir[3] = { 1.0f, 0.0f, 0.0f };

			if (ind_block < _num_allDexels) // 线程索引小于点云数
			{
				bool   res_bool = false;
				float  res_val = INFINITY;
				int    box_id  = 0;
				float  t0 = -INFINITY;
				float  t1 = INFINITY;

				for (int ind = 0; ind < _num_treeNode; ind++)
				{
					///////////////////////////////////////////////////////////////////////////////
					bool   thread_bool_this = true;

					float min[3] = { tree[ind].box_min.x, tree[ind].box_min.y, tree[ind].box_min.z };
					float max[3] = { tree[ind].box_max.x, tree[ind].box_max.y, tree[ind].box_max.z };

					if (gpu_yzDexel[ind_block].startPt[1] >= min[1] && gpu_yzDexel[ind_block].startPt[1] <= max[1] && gpu_yzDexel[ind_block].startPt[2] >= min[2] && gpu_yzDexel[ind_block].startPt[2] <= max[2]) // 如果平面不在包围盒范围内，不可能相交
					{
						thread_bool_this = true;		// false表示没发生相交,3个方向有一个放向认定无交集thread_bool_this就是false
						
						if (box_id < 4)				    // 如果确实相交
						{
							gpu_yzDexel[ind_block].box_idx[box_id] = ind;
							box_id++;
						}
					}

					res_bool = res_bool || thread_bool_this;				  // 或，表示只要与一个包围盒相交就认定不算空

					
				}

				gpu_yzDexel[ind_block].if_intersect = res_bool;
				gpu_yzDexel[ind_block].interPt[0] = res_val;
				

				__syncthreads();
			}
		}

		__global__  void gpu_shoot_Box3D(cuda::GOneDexel* gpu_yzDexel, int _num_yz, cuda::GBVHElem* _bvhTree_yz, int _num_treeNode_yz, cuda::GOneDexel* gpu_xzDexel, int _num_xz, cuda::GBVHElem* _bvhTree_xz, int _num_treeNode_xz, cuda::GOneDexel* gpu_xyDexel, int _num_xy, cuda::GBVHElem* _bvhTree_xy, int _num_treeNode_xy)
		{
			// 放入共享内存
			extern __shared__ cuda::GBVHElem tree[];

			//cuda::GBVHElem* tree_yz = tree;
			//cuda::GBVHElem* tree_xz = (cuda::GBVHElem*)&tree_yz[_num_treeNode_yz];
			//cuda::GBVHElem* tree_xy = (cuda::GBVHElem*)&tree_xz[_num_treeNode_xz];

			int ind_block = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			//if (ind_block % BLOCK_RAW == 0) // 通常由第一个线程进行初始化
			//{
			//	for (int i = 0; i < _num_treeNode_yz; i++) {
			//		tree_yz[i] = _bvhTree_yz[i];
			//	}

			//	for (int j = 0; j < _num_treeNode_xz; j++) {
			//		tree_xz[j] = _bvhTree_xz[j];
			//	}

			//	for (int k = 0; k < _num_treeNode_xy; k++) {
			//		tree_xy[k] = _bvhTree_xy[k];
			//	}
			//}

			//__syncthreads();

			if (ind_block < _num_yz) // 线程索引小于点云数
			{
				bool   res_bool_yz = false;
				float  res_val_yz = INFINITY;
				int    box_id_yz = 0;

				for (int ind_yz = 0; ind_yz < _num_treeNode_yz; ind_yz++)
				{
					bool   thread_bool_this_yz = false;

					float min_yz[3] = { _bvhTree_yz[ind_yz].box_min.x, _bvhTree_yz[ind_yz].box_min.y, _bvhTree_yz[ind_yz].box_min.z };
					float max_yz[3] = { _bvhTree_yz[ind_yz].box_max.x, _bvhTree_yz[ind_yz].box_max.y, _bvhTree_yz[ind_yz].box_max.z };

					if (gpu_yzDexel[ind_block].startPt[1] >= min_yz[1] && gpu_yzDexel[ind_block].startPt[1] <= max_yz[1] && gpu_yzDexel[ind_block].startPt[2] >= min_yz[2] && gpu_yzDexel[ind_block].startPt[2] <= max_yz[2]) // 如果平面不在包围盒范围内，不可能相交
					{
						thread_bool_this_yz = true;		// false表示没发生相交,3个方向有一个放向认定无交集thread_bool_this就是false

						if (box_id_yz < 4)				    // 如果确实相交
						{
							gpu_yzDexel[ind_block].box_idx[box_id_yz] = ind_yz;
							box_id_yz++;
						}
					}

					res_bool_yz = res_bool_yz || thread_bool_this_yz;				  // 或，表示只要与一个包围盒相交就认定不算空
				}

				gpu_yzDexel[ind_block].if_intersect = res_bool_yz;
				gpu_yzDexel[ind_block].interPt[0] = res_val_yz;
				//__syncthreads();
			}

			if (ind_block >= _num_yz && ind_block < _num_yz + _num_xz) // 线程索引小于点云数
			{
				bool   res_bool_xz = false;
				float  res_val_xz = INFINITY;
				int    box_id_xz = 0;

				for (int ind_xz = 0; ind_xz < _num_treeNode_xz; ind_xz++)
				{
					bool   thread_bool_this_xz = false;

					float min_xz[3] = { _bvhTree_xz[ind_xz].box_min.x, _bvhTree_xz[ind_xz].box_min.y, _bvhTree_xz[ind_xz].box_min.z };
					float max_xz[3] = { _bvhTree_xz[ind_xz].box_max.x, _bvhTree_xz[ind_xz].box_max.y, _bvhTree_xz[ind_xz].box_max.z };

					if (gpu_xzDexel[ind_block-_num_yz].startPt[0] >= min_xz[0] && gpu_xzDexel[ind_block-_num_yz].startPt[0] <= max_xz[0] && gpu_xzDexel[ind_block - _num_yz].startPt[2] >= min_xz[2] && gpu_xzDexel[ind_block - _num_yz].startPt[2] <= max_xz[2]) // 如果平面不在包围盒范围内，不可能相交
					{
						thread_bool_this_xz = true;		// false表示没发生相交,3个方向有一个放向认定无交集thread_bool_this就是false

						if (box_id_xz < 4)				    // 如果确实相交
						{
							gpu_xzDexel[ind_block- _num_yz].box_idx[box_id_xz] = ind_xz;
							box_id_xz++;
						}
					}

					res_bool_xz = res_bool_xz || thread_bool_this_xz;				  // 或，表示只要与一个包围盒相交就认定不算空
				}

				gpu_xzDexel[ind_block- _num_yz].if_intersect = res_bool_xz;
				gpu_xzDexel[ind_block- _num_yz].interPt[0]   = res_val_xz;
			}

			if (ind_block >= _num_yz + _num_xz && ind_block < _num_yz + _num_xz + _num_xy) // 线程索引小于点云数
			{
				bool   res_bool_xy = false;
				float  res_val_xy = INFINITY;
				int    box_id_xy = 0;
				float  t0_xy = -INFINITY;
				float  t1_xy = INFINITY;

				int ind = ind_block - _num_yz - _num_xz;
				for (int ind_xy = 0; ind_xy < _num_treeNode_xy; ind_xy++)
				{
					bool   thread_bool_this_xy = false;

					float min_xy[3] = { _bvhTree_xy[ind_xy].box_min.x, _bvhTree_xy[ind_xy].box_min.y, _bvhTree_xy[ind_xy].box_min.z };
					float max_xy[3] = { _bvhTree_xy[ind_xy].box_max.x, _bvhTree_xy[ind_xy].box_max.y, _bvhTree_xy[ind_xy].box_max.z };

					if (gpu_xyDexel[ind].startPt[0] >= min_xy[0] && gpu_xyDexel[ind].startPt[0] <= max_xy[0] && gpu_xyDexel[ind].startPt[1] >= min_xy[1] && gpu_xzDexel[ind].startPt[1] <= max_xy[1]) // 如果平面不在包围盒范围内，不可能相交
					{
						thread_bool_this_xy = true;		// false表示没发生相交,3个方向有一个放向认定无交集thread_bool_this就是false

						if (box_id_xy < 4)				    // 如果确实相交
						{
							gpu_xzDexel[ind].box_idx[box_id_xy] = ind_xy;
							box_id_xy++;
						}
					}

					res_bool_xy = res_bool_xy || thread_bool_this_xy;				  // 或，表示只要与一个包围盒相交就认定不算空
				}

				gpu_xyDexel[ind].if_intersect = res_bool_xy;
				gpu_xyDexel[ind].interPt[0] = res_val_xy;
			}

			__syncthreads();

		}

		__global__  void gpu_shoot_mesh(cuda::GOneDexel* _gpu_yzDexel, int _num_allDexels, cuda::GVec* _vertexes, cuda::GTri* _triangles, cuda::GBVHElem* _bvhTree, int _num_treeNode)
		{
			// 放入共享内存
			extern __shared__ cuda::GBVHElem tree[];

			int ind_block = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			if (ind_block % BLOCK_RAW == 0) // 通常由第一个线程进行初始化
			{
				for (int i = 0; i < _num_treeNode; i++) {
					tree[i] = _bvhTree[i];
				}
			}

			if (ind_block < _num_allDexels && _gpu_yzDexel[ind_block].if_intersect == true)
			{
				_gpu_yzDexel[ind_block].if_intersect = false;
				_gpu_yzDexel[ind_block].interPt[0] = -1.0f;

				int which_box   = _gpu_yzDexel[ind_block].box_idx[0];
				int left_index  = tree[which_box].index_node;
				int right_index = left_index + tree[which_box].number_nodes - 1;

				float min_shot_dis = INFINITY;
				for (int i = left_index; i <= right_index; i++) {
					float shot_dis = INFINITY;
					int tx = _triangles[i].p1; int ty = _triangles[i].p2; int tz = _triangles[i].p3;

					// 获得这个三角形三个点
					float p1[3] = { _vertexes[tx].x, _vertexes[tx].y, _vertexes[tx].z };
					float p2[3] = { _vertexes[ty].x, _vertexes[ty].y, _vertexes[ty].z };
					float p3[3] = { _vertexes[tz].x, _vertexes[tz].y, _vertexes[tz].z };
					// 获得射线起始点和方向
					float S[3]  = { _gpu_yzDexel[ind_block].startPt[0], _gpu_yzDexel[ind_block].startPt[1], _gpu_yzDexel[ind_block].startPt[2] };					// 射线起点
					float d[3]  = {1.0f, 0.0f, 0.0f};						// 射线方向
					// 计算三角形法向量
					float p3_p1[3] = { 0.0f, 0.0f, 0.0f };
					float p2_p1[3] = { 0.0f, 0.0f, 0.0f };
					for (int i = 0; i < 3; i++)
					{
						p3_p1[i] = p3[i] - p1[i];
						p2_p1[i] = p2[i] - p1[i];
					}
					float N[3] = {p3_p1[1] * p2_p1[2] - p3_p1[2] * p2_p1[1], p3_p1[2] * p2_p1[0] - p3_p1[0] * p2_p1[2], p3_p1[0] * p2_p1[1] - p3_p1[1] * p2_p1[0]}; // 法向量

					float dist = sqrtf(N[0] * N[0] + N[1] * N[1] + N[2] * N[2]);// 单位法向量
					N[0] *= 1.0f / dist;
					N[1] *= 1.0f / dist;
					N[2] *= 1.0f / dist;
									
					if (N[0] * d[0] + N[1] * d[1] + N[2] * d[2] > 0.0f)   // 获取正确的法向量
					{
						N[0] = -1 * N[0];
						N[1] = -1 * N[1];
						N[2] = -1 * N[2];
					}

					// 如果视线和三角形平行
					if (fabs(N[0] * d[0] + N[1] * d[1] + N[2] * d[2]) < 0.0005f)
						shot_dis = INFINITY;

					// 距离
					float t = ((N[0] * p1[0] + N[1] * p1[1] + N[2] * p1[2]) - (N[0] * S[0] + N[1] * S[1] + N[2] * S[2])) / (N[0] * d[0] + N[1] * d[1] + N[2] * d[2]);
					if (t < 0.0f) 
						shot_dis = INFINITY;							// 如果三角形在光线背面

					// 交点计算
					float P[3] = { 0.0f, 0.0f, 0.0f };
					for (int i = 0; i < 3; i++)
					{
						P[i] = S[i] + d[i] * t;
					}

					// 判断交点是否在三角形中
					float c_p2_p1[3] = { 0.0f, 0.0f, 0.0f };
					float c_p3_p2[3] = { 0.0f, 0.0f, 0.0f };
					float c_p1_p3[3] = { 0.0f, 0.0f, 0.0f };
					float c_P_p1[3]  = { 0.0f, 0.0f, 0.0f };
					float c_P_p2[3]  = { 0.0f, 0.0f, 0.0f };
					float c_P_p3[3]  = { 0.0f, 0.0f, 0.0f };
					for (int i = 0; i < 3; i++)
					{
						c_p2_p1[i] = p2[i] - p1[i];
						c_p3_p2[i] = p3[i] - p2[i];
						c_p1_p3[i] = p1[i] - p3[i];
						c_P_p1[i]  = P[i]  - p1[i];
						c_P_p2[i]  = P[i]  - p2[i];
						c_P_p3[i]  = P[i]  - p3[i];
					}

					float c1[3] = { c_p2_p1[1] * c_P_p1[2] - c_p2_p1[2] * c_P_p1[1], c_p2_p1[2] * c_P_p1[0] - c_p2_p1[0] * c_P_p1[2], c_p2_p1[0] * c_P_p1[1] - c_p2_p1[1] * c_P_p1[0] }; // 法向量
					float c2[3] = { c_p3_p2[1] * c_P_p2[2] - c_p3_p2[2] * c_P_p2[1], c_p3_p2[2] * c_P_p2[0] - c_p3_p2[0] * c_P_p2[2], c_p3_p2[0] * c_P_p2[1] - c_p3_p2[1] * c_P_p2[0] };
					float c3[3] = { c_p1_p3[1] * c_P_p3[2] - c_p1_p3[2] * c_P_p3[1], c_p1_p3[2] * c_P_p3[0] - c_p1_p3[0] * c_P_p3[2], c_p1_p3[0] * c_P_p3[1] - c_p1_p3[1] * c_P_p3[0] };

					if ((N[0] * c1[0] + N[1] * c1[1] + N[2] * c1[2]) >= 0 && (N[0] * c2[0] + N[1] * c2[1] + N[2] * c2[2]) >= 0 && (N[0] * c3[0] + N[1] * c3[1] + N[2] * c3[2]) >= 0)
						shot_dis = t;
					if ((N[0] * c1[0] + N[1] * c1[1] + N[2] * c1[2]) < 0  && (N[0] * c2[0] + N[1] * c2[1] + N[2] * c2[2]) <  0 && (N[0] * c3[0] + N[1] * c3[1] + N[2] * c3[2]) <  0)
						shot_dis = t;

					if (shot_dis < INFINITY && shot_dis < min_shot_dis) {
						min_shot_dis = shot_dis;
						_gpu_yzDexel[ind_block].interPt[0] = min_shot_dis;
						_gpu_yzDexel[ind_block].if_intersect = true;
					}
				}
			}

			__syncthreads();
		}

		__global__  void gpu_shoot_mesh_yz(cuda::GOneDexel* _gpu_yzDexel, int _num_allDexels, cuda::GVec* _vertexes, cuda::GTri* _triangles, cuda::GBVHElem* _bvhTree, int _num_treeNode)
		{
			// 放入共享内存
			extern __shared__ cuda::GBVHElem tree[];

			int ind_block = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			if (ind_block % BLOCK_RAW == 0) // 通常由第一个线程进行初始化
			{
				for (int i = 0; i < _num_treeNode; i++) {
					tree[i] = _bvhTree[i];
				}
			}

			__syncthreads();

			if (ind_block < _num_allDexels && _gpu_yzDexel[ind_block].if_intersect == true)
			{
				_gpu_yzDexel[ind_block].if_intersect = false;
				//_gpu_yzDexel[ind_block].interPt[0] = -1.0f;
				//_gpu_yzDexel[ind_block].interPt[1] = -1.0f;
				bool if_intersect = false;
				int alive_box = 0;
				float min_shot_dis = INFINITY;
				float max_shot_dis = -INFINITY;
				while(_gpu_yzDexel[ind_block].box_idx[alive_box] != -1 && alive_box < 4)
				{
					int which_box = _gpu_yzDexel[ind_block].box_idx[alive_box];
					int left_index = tree[which_box].index_node;
					int right_index = left_index + tree[which_box].number_nodes - 1;

					for (int i = left_index; i <= right_index; i++) {
						float shot_dis = INFINITY;
						int tx = _triangles[i].p1; int ty = _triangles[i].p2; int tz = _triangles[i].p3;

						// 获得这个三角形三个点
						float p1[3] = { _vertexes[tx].x, _vertexes[tx].y, _vertexes[tx].z };
						float p2[3] = { _vertexes[ty].x, _vertexes[ty].y, _vertexes[ty].z };
						float p3[3] = { _vertexes[tz].x, _vertexes[tz].y, _vertexes[tz].z };
						// 获得射线起始点和方向
						float S[3] = { _gpu_yzDexel[ind_block].startPt[0], _gpu_yzDexel[ind_block].startPt[1], _gpu_yzDexel[ind_block].startPt[2] };					// 射线起点
						float d[3] = { 1.0f, 0.0f, 0.0f };						// 射线方向
						// 计算三角形法向量
						float p3_p1[3] = { 0.0f, 0.0f, 0.0f };
						float p2_p1[3] = { 0.0f, 0.0f, 0.0f };
						for (int i = 0; i < 3; i++)
						{
							p3_p1[i] = p3[i] - p1[i];
							p2_p1[i] = p2[i] - p1[i];
						}
						float N[3] = { p3_p1[1] * p2_p1[2] - p3_p1[2] * p2_p1[1], p3_p1[2] * p2_p1[0] - p3_p1[0] * p2_p1[2], p3_p1[0] * p2_p1[1] - p3_p1[1] * p2_p1[0] }; // 法向量

						float dist = sqrtf(N[0] * N[0] + N[1] * N[1] + N[2] * N[2]);// 单位法向量
						N[0] *= 1.0f / dist;
						N[1] *= 1.0f / dist;
						N[2] *= 1.0f / dist;

						if (N[0] * d[0] + N[1] * d[1] + N[2] * d[2] > 0.0f)   // 获取正确的法向量
						{
							N[0] = -1 * N[0];
							N[1] = -1 * N[1];
							N[2] = -1 * N[2];
						}

						// 如果视线和三角形平行
						if (fabs(N[0] * d[0] + N[1] * d[1] + N[2] * d[2]) < 0.0005f)
							shot_dis = INFINITY;

						// 距离
						float t = ((N[0] * p1[0] + N[1] * p1[1] + N[2] * p1[2]) - (N[0] * S[0] + N[1] * S[1] + N[2] * S[2])) / (N[0] * d[0] + N[1] * d[1] + N[2] * d[2]);
						if (t < 0.0005f)
							shot_dis = INFINITY;							// 如果三角形在光线背面

						// 交点计算
						float P[3] = { 0.0f, 0.0f, 0.0f };
						for (int i = 0; i < 3; i++)
						{
							P[i] = S[i] + d[i] * t;
						}

						// 判断交点是否在三角形中
						float c_p2_p1[3] = { 0.0f, 0.0f, 0.0f };
						float c_p3_p2[3] = { 0.0f, 0.0f, 0.0f };
						float c_p1_p3[3] = { 0.0f, 0.0f, 0.0f };
						float c_P_p1[3] = { 0.0f, 0.0f, 0.0f };
						float c_P_p2[3] = { 0.0f, 0.0f, 0.0f };
						float c_P_p3[3] = { 0.0f, 0.0f, 0.0f };
						for (int i = 0; i < 3; i++)
						{
							c_p2_p1[i] = p2[i] - p1[i];
							c_p3_p2[i] = p3[i] - p2[i];
							c_p1_p3[i] = p1[i] - p3[i];
							c_P_p1[i] = P[i] - p1[i];
							c_P_p2[i] = P[i] - p2[i];
							c_P_p3[i] = P[i] - p3[i];
						}

						float c1[3] = { c_p2_p1[1] * c_P_p1[2] - c_p2_p1[2] * c_P_p1[1], c_p2_p1[2] * c_P_p1[0] - c_p2_p1[0] * c_P_p1[2], c_p2_p1[0] * c_P_p1[1] - c_p2_p1[1] * c_P_p1[0] }; // 法向量
						float c2[3] = { c_p3_p2[1] * c_P_p2[2] - c_p3_p2[2] * c_P_p2[1], c_p3_p2[2] * c_P_p2[0] - c_p3_p2[0] * c_P_p2[2], c_p3_p2[0] * c_P_p2[1] - c_p3_p2[1] * c_P_p2[0] };
						float c3[3] = { c_p1_p3[1] * c_P_p3[2] - c_p1_p3[2] * c_P_p3[1], c_p1_p3[2] * c_P_p3[0] - c_p1_p3[0] * c_P_p3[2], c_p1_p3[0] * c_P_p3[1] - c_p1_p3[1] * c_P_p3[0] };

						if ((N[0] * c1[0] + N[1] * c1[1] + N[2] * c1[2]) >= -0.0005f && (N[0] * c2[0] + N[1] * c2[1] + N[2] * c2[2]) >= -0.0005f && (N[0] * c3[0] + N[1] * c3[1] + N[2] * c3[2]) >= -0.0005f)
							shot_dis = t;
						if ((N[0] * c1[0] + N[1] * c1[1] + N[2] * c1[2]) < 0.0005f && (N[0] * c2[0] + N[1] * c2[1] + N[2] * c2[2]) < 0.0005f && (N[0] * c3[0] + N[1] * c3[1] + N[2] * c3[2]) < 0.0005f)
							shot_dis = t;

						if (shot_dis < INFINITY){
							if(shot_dis < min_shot_dis) {
								min_shot_dis = shot_dis;
								if_intersect = true;
								//_gpu_yzDexel[ind_block].interPt[0] = min_shot_dis;
								//_gpu_yzDexel[ind_block].if_intersect = true;
							}

							if (shot_dis > max_shot_dis) {
								max_shot_dis = shot_dis;
								//_gpu_yzDexel[ind_block].interPt[1] = max_shot_dis;
								//_gpu_yzDexel[ind_block].if_intersect = true;
							}
						}
					}

					alive_box++;
				}

				if (if_intersect == true && max_shot_dis - min_shot_dis > 0.0005 )
				{
					_gpu_yzDexel[ind_block].interPt[0] = min_shot_dis;
					_gpu_yzDexel[ind_block].interPt[1] = max_shot_dis;
					_gpu_yzDexel[ind_block].if_intersect = true;
				}

			}

			__syncthreads();
		}

		__global__  void gpu_shoot_mesh3D(cuda::GVec* _vertexes, cuda::GTri* _triangles_yz, cuda::GTri* _triangles_xz, cuda::GTri* _triangles_xy, cuda::GOneDexel* _gpu_yzDexel, int _num_yz, cuda::GBVHElem* _bvhTree_yz, int _num_treeNode_yz, cuda::GOneDexel* _gpu_xzDexel, int _num_xz, cuda::GBVHElem* _bvhTree_xz, int _num_treeNode_xz, cuda::GOneDexel* _gpu_xyDexel, int _num_xy, cuda::GBVHElem* _bvhTree_xy, int _num_treeNode_xy)
		{
			// 放入共享内存
			// 放入共享内存
			//extern __shared__ cuda::GBVHElem tree[];

			//cuda::GBVHElem* tree_yz = tree;
			//cuda::GBVHElem* tree_xz = (cuda::GBVHElem*)&tree_yz[_num_treeNode_yz];
			//cuda::GBVHElem* tree_xy = (cuda::GBVHElem*)&tree_xz[_num_treeNode_xz];

			int ind_block = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			//if (ind_block % BLOCK_RAW == 0) // 通常由第一个线程进行初始化
			//{
			//	for (int i = 0; i < _num_treeNode_yz; i++) {
			//		tree_yz[i] = _bvhTree_yz[i];
			//	}

			//	for (int j = 0; j < _num_treeNode_xz; j++) {
			//		tree_xz[j] = _bvhTree_xz[j];
			//	}

			//	for (int k = 0; k < _num_treeNode_xy; k++) {
			//		tree_xy[k] = _bvhTree_xy[k];
			//	}
			//}

			//__syncthreads();

			int planeID = -1;
			int dexelID = 0;
			cuda::GTri* TRI[3] = { _triangles_yz , _triangles_xz, _triangles_xy };
			cuda::GOneDexel* DEX[3] = { _gpu_yzDexel , _gpu_xzDexel, _gpu_xyDexel };
			cuda::GBVHElem* TREE[3] = { _bvhTree_yz , _bvhTree_xz, _bvhTree_xy };
			int DEXNUM[3] = { _num_yz , _num_xz , _num_xy };
			int TREENUM[3] = { _num_treeNode_yz , _num_treeNode_xz , _num_treeNode_xy };

			if (ind_block < _num_yz && _gpu_yzDexel[ind_block].if_intersect == true)
			{
				dexelID = ind_block;
				planeID = 0;
			}

			if (ind_block >= _num_yz && ind_block < _num_yz + _num_xz && _gpu_xzDexel[ind_block - _num_yz].if_intersect == true)
			{
				dexelID = ind_block - _num_yz;
				planeID = 1;
			}

			if (ind_block >= _num_yz + _num_xz && ind_block < _num_yz + _num_xz + _num_xy && _gpu_xyDexel[ind_block - _num_yz - _num_xz].if_intersect == true)
			{
				dexelID = ind_block - _num_yz - _num_xz;
				planeID = 2;
			}

			__syncthreads();

			if (planeID != -1)
			{
				DEX[planeID][dexelID].if_intersect = false;
				bool if_intersect = false;
				int alive_box = 0;
				float min_shot_dis = INFINITY;
				float max_shot_dis = -INFINITY;
				while (DEX[planeID][dexelID].box_idx[alive_box] != -1 && alive_box < 4)
				{
					int which_box = DEX[planeID][dexelID].box_idx[alive_box];
					int left_index = TREE[planeID][which_box].index_node;
					int right_index = left_index + TREE[planeID][which_box].number_nodes - 1;

					for (int i = left_index; i <= right_index; i++) {
						float shot_dis = INFINITY;
						int tx = TRI[planeID][i].p1; int ty = TRI[planeID][i].p2; int tz = TRI[planeID][i].p3;

						// 获得这个三角形三个点
						float p1[3] = { _vertexes[tx].x, _vertexes[tx].y, _vertexes[tx].z };
						float p2[3] = { _vertexes[ty].x, _vertexes[ty].y, _vertexes[ty].z };
						float p3[3] = { _vertexes[tz].x, _vertexes[tz].y, _vertexes[tz].z };
						// 获得射线起始点和方向
						float S[3] = { DEX[planeID][dexelID].startPt[0], DEX[planeID][dexelID].startPt[1], DEX[planeID][dexelID].startPt[2] };					// 射线起点
						float d[3] = { 1.0f, 0.0f, 0.0f };						// 射线方向
						// 计算三角形法向量
						float p3_p1[3] = { 0.0f, 0.0f, 0.0f };
						float p2_p1[3] = { 0.0f, 0.0f, 0.0f };
						for (int i = 0; i < 3; i++)
						{
							p3_p1[i] = p3[i] - p1[i];
							p2_p1[i] = p2[i] - p1[i];
						}
						float N[3] = { p3_p1[1] * p2_p1[2] - p3_p1[2] * p2_p1[1], p3_p1[2] * p2_p1[0] - p3_p1[0] * p2_p1[2], p3_p1[0] * p2_p1[1] - p3_p1[1] * p2_p1[0] }; // 法向量

						float dist = sqrtf(N[0] * N[0] + N[1] * N[1] + N[2] * N[2]);// 单位法向量
						N[0] *= 1.0f / dist;
						N[1] *= 1.0f / dist;
						N[2] *= 1.0f / dist;

						if (N[0] * d[0] + N[1] * d[1] + N[2] * d[2] > 0.0f)   // 获取正确的法向量
						{
							N[0] = -1 * N[0];
							N[1] = -1 * N[1];
							N[2] = -1 * N[2];
						}

						// 如果视线和三角形平行
						if (fabs(N[0] * d[0] + N[1] * d[1] + N[2] * d[2]) < 0.0005f)
							shot_dis = INFINITY;

						// 距离
						float t = ((N[0] * p1[0] + N[1] * p1[1] + N[2] * p1[2]) - (N[0] * S[0] + N[1] * S[1] + N[2] * S[2])) / (N[0] * d[0] + N[1] * d[1] + N[2] * d[2]);
						if (t < 0.0005f)
							shot_dis = INFINITY;							// 如果三角形在光线背面

						// 交点计算
						float P[3] = { 0.0f, 0.0f, 0.0f };
						for (int i = 0; i < 3; i++)
						{
							P[i] = S[i] + d[i] * t;
						}

						// 判断交点是否在三角形中
						float c_p2_p1[3] = { 0.0f, 0.0f, 0.0f };
						float c_p3_p2[3] = { 0.0f, 0.0f, 0.0f };
						float c_p1_p3[3] = { 0.0f, 0.0f, 0.0f };
						float c_P_p1[3] = { 0.0f, 0.0f, 0.0f };
						float c_P_p2[3] = { 0.0f, 0.0f, 0.0f };
						float c_P_p3[3] = { 0.0f, 0.0f, 0.0f };
						for (int i = 0; i < 3; i++)
						{
							c_p2_p1[i] = p2[i] - p1[i];
							c_p3_p2[i] = p3[i] - p2[i];
							c_p1_p3[i] = p1[i] - p3[i];
							c_P_p1[i] = P[i] - p1[i];
							c_P_p2[i] = P[i] - p2[i];
							c_P_p3[i] = P[i] - p3[i];
						}

						float c1[3] = { c_p2_p1[1] * c_P_p1[2] - c_p2_p1[2] * c_P_p1[1], c_p2_p1[2] * c_P_p1[0] - c_p2_p1[0] * c_P_p1[2], c_p2_p1[0] * c_P_p1[1] - c_p2_p1[1] * c_P_p1[0] }; // 法向量
						float c2[3] = { c_p3_p2[1] * c_P_p2[2] - c_p3_p2[2] * c_P_p2[1], c_p3_p2[2] * c_P_p2[0] - c_p3_p2[0] * c_P_p2[2], c_p3_p2[0] * c_P_p2[1] - c_p3_p2[1] * c_P_p2[0] };
						float c3[3] = { c_p1_p3[1] * c_P_p3[2] - c_p1_p3[2] * c_P_p3[1], c_p1_p3[2] * c_P_p3[0] - c_p1_p3[0] * c_P_p3[2], c_p1_p3[0] * c_P_p3[1] - c_p1_p3[1] * c_P_p3[0] };

						if ((N[0] * c1[0] + N[1] * c1[1] + N[2] * c1[2]) >= -0.0005f && (N[0] * c2[0] + N[1] * c2[1] + N[2] * c2[2]) >= -0.0005f && (N[0] * c3[0] + N[1] * c3[1] + N[2] * c3[2]) >= -0.0005f)
							shot_dis = t;
						if ((N[0] * c1[0] + N[1] * c1[1] + N[2] * c1[2]) < 0.0005f && (N[0] * c2[0] + N[1] * c2[1] + N[2] * c2[2]) < 0.0005f && (N[0] * c3[0] + N[1] * c3[1] + N[2] * c3[2]) < 0.0005f)
							shot_dis = t;

						if (shot_dis < INFINITY) {
							if (shot_dis < min_shot_dis) {
								min_shot_dis = shot_dis;
								if_intersect = true;
								//_gpu_yzDexel[ind_block].interPt[0] = min_shot_dis;
								//_gpu_yzDexel[ind_block].if_intersect = true;
							}

							if (shot_dis > max_shot_dis) {
								max_shot_dis = shot_dis;
								if_intersect = true;
								//_gpu_yzDexel[ind_block].interPt[1] = max_shot_dis;
								//_gpu_yzDexel[ind_block].if_intersect = true;
							}
						}
					}

					alive_box++;
				}

				if (if_intersect == true && max_shot_dis - min_shot_dis > 0.0005)
				{
					DEX[planeID][dexelID].interPt[0] = min_shot_dis;
					DEX[planeID][dexelID].interPt[1] = max_shot_dis;
					DEX[planeID][dexelID].if_intersect = true;
				}

			}

			__syncthreads();
		}

		__global__  void gpu_initial_Dexel_yz(cuda::GOneDexel* gpu_yzDexel, int _pixel_y, int _pixel_z, float _err, cuda::GABBox _minBox)
		{
			int ind_block = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			// 放入共享内存
			__shared__ cuda::GABBox s_minBox;
			__shared__ int          s_pixel_y;
			__shared__ int          s_pixel_z;

			if (ind_block % BLOCK_RAW == 0)  // 重要说明，由于共享内存只在块里共享，在这里每BLOCK_RAW个线程为1个块，那么%BLOCK_RAW的意思就是每个块都服给共享内存赋值
			{
				s_minBox     = _minBox;
				s_pixel_y	 = _pixel_y;
				s_pixel_z	 = _pixel_z;
			}

			__syncthreads();

			if (ind_block < s_pixel_y * s_pixel_z) // 线程索引小于点云数
			{
				// 初始化：用每个block的第一个thread初始化
				// 求出对应的行列
				int raw = ind_block / s_pixel_y;
				int col = (ind_block - raw * s_pixel_y) % s_pixel_z;
				gpu_yzDexel[ind_block].raw_id = raw;
				gpu_yzDexel[ind_block].col_id = col;
				gpu_yzDexel[ind_block].if_intersect = true;
				gpu_yzDexel[ind_block].box_idx[0] = -1;
				gpu_yzDexel[ind_block].box_idx[1] = -1;
				gpu_yzDexel[ind_block].box_idx[2] = -1;
				gpu_yzDexel[ind_block].box_idx[3] = -1;

				gpu_yzDexel[ind_block].startPt[0] = s_minBox.AA.x - 0.01f;
				gpu_yzDexel[ind_block].startPt[1] = s_minBox.AA.y + (float)col * _err;
				gpu_yzDexel[ind_block].startPt[2] = s_minBox.AA.z + (float)raw * _err;

				__syncthreads();
			}
		}

		__global__  void gpu_initial_Dexel(cuda::GOneDexel* gpu_yzDexel, cuda::GOneDexel* gpu_xzDexel, cuda::GOneDexel* gpu_xyDexel, int _pixel_x, int _pixel_y, int _pixel_z, float _err, cuda::GABBox _minBox)
		{
			int ind_block = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			// 放入共享内存
			__shared__ cuda::GABBox s_minBox;
			__shared__ int          s_pixel_x;
			__shared__ int          s_pixel_y;
			__shared__ int          s_pixel_z;

			if (ind_block % BLOCK_RAW == 0)  // 重要说明，由于共享内存只在块里共享，在这里每BLOCK_RAW个线程为1个块，那么%BLOCK_RAW的意思就是每个块都服给共享内存赋值
			{
				s_minBox = _minBox;
				s_pixel_x = _pixel_x;
				s_pixel_y = _pixel_y;
				s_pixel_z = _pixel_z;
			}

			__syncthreads();

			if (ind_block < s_pixel_y * s_pixel_z) // 线程索引小于点云数
			{
				// 初始化：用每个block的第一个thread初始化
				// 求出对应的行列
				int raw_yz = ind_block / s_pixel_y;
				int col_yz = (ind_block - raw_yz * s_pixel_y) % s_pixel_z;
				gpu_yzDexel[ind_block].raw_id = raw_yz;
				gpu_yzDexel[ind_block].col_id = col_yz;
				gpu_yzDexel[ind_block].if_intersect = true;
				gpu_yzDexel[ind_block].box_idx[0] = -1;
				gpu_yzDexel[ind_block].box_idx[1] = -1;
				gpu_yzDexel[ind_block].box_idx[2] = -1;
				gpu_yzDexel[ind_block].box_idx[3] = -1;

				gpu_yzDexel[ind_block].startPt[0] = s_minBox.AA.x - 0.01f;
				gpu_yzDexel[ind_block].startPt[1] = s_minBox.AA.y + (float)col_yz * _err;
				gpu_yzDexel[ind_block].startPt[2] = s_minBox.AA.z + (float)raw_yz * _err;

				//__syncthreads();
			}

			if (ind_block >= s_pixel_y * s_pixel_z && ind_block < s_pixel_y * s_pixel_z + s_pixel_x * s_pixel_z) // 线程索引小于点云数
			{
				// 初始化：用每个block的第一个thread初始化
				// 求出对应的行列
				int ind_xz = ind_block - s_pixel_y * s_pixel_z;
				int raw_xz = ind_xz / s_pixel_x;
				int col_xz = (ind_xz - raw_xz * s_pixel_x) % s_pixel_z;
				gpu_xzDexel[ind_xz].raw_id = raw_xz;
				gpu_xzDexel[ind_xz].col_id = col_xz;
				gpu_xzDexel[ind_xz].if_intersect = true;
				gpu_xzDexel[ind_xz].box_idx[0] = -1;
				gpu_xzDexel[ind_xz].box_idx[1] = -1;
				gpu_xzDexel[ind_xz].box_idx[2] = -1;
				gpu_xzDexel[ind_xz].box_idx[3] = -1;

				gpu_xzDexel[ind_xz].startPt[0] = s_minBox.AA.x + (float)col_xz * _err;
				gpu_xzDexel[ind_xz].startPt[1] = s_minBox.AA.y - 0.01f;
				gpu_xzDexel[ind_xz].startPt[2] = s_minBox.AA.z + (float)raw_xz * _err;

				//__syncthreads();
			}

			if (ind_block >= s_pixel_y * s_pixel_z + s_pixel_x * s_pixel_z && ind_block < s_pixel_y * s_pixel_z + s_pixel_x * s_pixel_z + s_pixel_x * s_pixel_y) // 线程索引小于点云数
			{
				// 初始化：用每个block的第一个thread初始化
				// 求出对应的行列
				int ind_xy = ind_block - s_pixel_y * s_pixel_z - s_pixel_x * s_pixel_z;
				int raw_xy = ind_xy / s_pixel_x;
				int col_xy = (ind_xy - raw_xy * s_pixel_x) % s_pixel_y;
				gpu_xyDexel[ind_xy].raw_id = raw_xy;
				gpu_xyDexel[ind_xy].col_id = col_xy;
				gpu_xyDexel[ind_xy].if_intersect = true;
				gpu_xyDexel[ind_xy].box_idx[0] = -1;
				gpu_xyDexel[ind_xy].box_idx[1] = -1;
				gpu_xyDexel[ind_xy].box_idx[2] = -1;
				gpu_xyDexel[ind_xy].box_idx[3] = -1;

				gpu_xyDexel[ind_xy].startPt[0] = s_minBox.AA.x + (float)col_xy * _err;
				gpu_xyDexel[ind_xy].startPt[1] = s_minBox.AA.y + (float)raw_xy * _err;
				gpu_xyDexel[ind_xy].startPt[2] = s_minBox.AA.z - 0.01f;

				//__syncthreads();
			}

			__syncthreads();
		}

		int openGPU()
		{
			int result = -1;
			cudaError_t cudaStatus;

			// 选择用于运行的GPU  
			cudaStatus = cudaSetDevice(0);
			if (cudaStatus != cudaSuccess) {
				result = 1;
				return result;
			}

			return result;
		}

		int closeGPU()
		{
			int result = -1;

			cudaError_t cudaStatus = cudaDeviceReset();
			if (cudaStatus != cudaSuccess) {
				return 1;
			}

			return result;
		}

		void freeTreeFromGPU()
		{
			cudaFree(gpu_bvhTree);
		}

		void freeDexelyzFromGPU()
		{
			cudaFree(gpu_yzDexel);
		}

		void freeDexelzxFromGPU()
		{
			cudaFree(gpu_xzDexel);
		}

		void freeDexelxyFromGPU()
		{
			cudaFree(gpu_xyDexel);
		}

		void freeMeshFromGPU()
		{
			cudaFree(gpu_xyDexel);
		}

		void freeMeshFromCPU()
		{
			delete cpuMesh_pts;
			delete cpuMesh_tri;
		}

		void freeAll()
		{
			cudaError_t cudaStatus = cudaDeviceReset();

			cudaFree(gpu_mesh_pts);
			cudaFree(gpu_mesh_tri);
			cudaFree(gpu_mesh_tri_xz);
			cudaFree(gpu_mesh_tri_xy);
			cudaFree(gpu_bvhTree);
			cudaFree(gpu_bvhTree_xz);
			cudaFree(gpu_bvhTree_xy);
			cudaFree(gpu_yzDexel);
			cudaFree(gpu_xzDexel);
			cudaFree(gpu_xyDexel);

			//delete cpuMesh_pts;
			//delete cpuMesh_tri;
		}

		void initial_CPU(GMesh& _inMesh, int _num_pt, int _num_tri)
		{
			cpuMesh_pts    = new cuda::GVec[_num_pt];
			cpuMesh_tri    = new cuda::GTri[_num_tri];
			cpuMesh_tri_xz = new cuda::GTri[_num_tri];
			cpuMesh_tri_xy = new cuda::GTri[_num_tri];
			cpuMesh_pts = _inMesh.p;
			//cpuMesh_tri = _inMesh.t;
			std::copy(_inMesh.t, _inMesh.t + _num_tri, cpuMesh_tri);
			std::copy(_inMesh.t, _inMesh.t + _num_tri, cpuMesh_tri_xz);
			std::copy(_inMesh.t, _inMesh.t + _num_tri, cpuMesh_tri_xy);
		}

		int importMeshFromCPUToGPU()
		{
			int result = -1;
			cudaError_t cudaStatus;

			//// 选择用于运行的GPU  
			//cudaStatus = cudaSetDevice(0);
			//if (cudaStatus != cudaSuccess) {
			//	result = 1;
			//	goto Error;
			//}

			// 在GPU中为变量dev_a、dev_b、dev_c分配内存空间.
			cudaStatus = cudaMalloc((void**)&gpu_mesh_pts, gpu_number_pts * sizeof(cuda::GVec));
			if (cudaStatus != cudaSuccess) {
				result = 2;
				goto Error;
			}
			cudaStatus = cudaMalloc((void**)&gpu_mesh_tri, gpu_number_tri * sizeof(cuda::GTri));
			if (cudaStatus != cudaSuccess) {
				result = 3;
				goto Error;
			}
			cudaStatus = cudaMalloc((void**)&gpu_mesh_tri_xz, gpu_number_tri * sizeof(cuda::GTri));
			if (cudaStatus != cudaSuccess) {
				result = 3;
				goto Error;
			}
			cudaStatus = cudaMalloc((void**)&gpu_mesh_tri_xy, gpu_number_tri * sizeof(cuda::GTri));
			if (cudaStatus != cudaSuccess) {
				result = 3;
				goto Error;
			}

			// 从主机内存复制数据到GPU内存中.  
			cudaStatus = cudaMemcpy(gpu_mesh_pts, cpuMesh_pts, gpu_number_pts * sizeof(cuda::GVec), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 4;
				goto Error;
			}
			cudaStatus = cudaMemcpy(gpu_mesh_tri, cpuMesh_tri, gpu_number_tri * sizeof(cuda::GTri), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 5;
				goto Error;
			}
			cudaStatus = cudaMemcpy(gpu_mesh_tri_xz, cpuMesh_tri_xz, gpu_number_tri * sizeof(cuda::GTri), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 5;
				goto Error;
			}
			cudaStatus = cudaMemcpy(gpu_mesh_tri_xy, cpuMesh_tri_xy, gpu_number_tri * sizeof(cuda::GTri), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 5;
				goto Error;
			}

			// 采用cudaDeviceSynchronize等待GPU内核函数执行完成并且返回遇到的任何错误信息  
			//cudaStatus = cudaDeviceSynchronize();
			//if (cudaStatus != cudaSuccess) {
			//	result = 6;
			//	goto Error;
			//}

		Error:
			return result;
		}

		int copyTreeToGPU(cuda::GBVHElem* _boxArray_yz, int _num_boxArray_yz, cuda::GBVHElem* _boxArray_xz, int _num_boxArray_xz, cuda::GBVHElem* _boxArray_xy, int _num_boxArray_xy)
		{
			int result = -1;
			cudaError_t cudaStatus;

			// 在GPU中为变量gpu_bvhTree分配内存空间.  
			cudaStatus = cudaMalloc((void**)&gpu_bvhTree, _num_boxArray_yz * sizeof(cuda::GBVHElem));
			if (cudaStatus != cudaSuccess) {
				result = 2;
				return result;
			}

			cudaStatus = cudaMalloc((void**)&gpu_bvhTree_xz, _num_boxArray_xz * sizeof(cuda::GBVHElem));
			if (cudaStatus != cudaSuccess) {
				result = 2;
				return result;
			}

			cudaStatus = cudaMalloc((void**)&gpu_bvhTree_xy, _num_boxArray_xy * sizeof(cuda::GBVHElem));
			if (cudaStatus != cudaSuccess) {
				result = 2;
				return result;
			}

			cudaStatus = cudaMemcpy(gpu_bvhTree, _boxArray_yz, _num_boxArray_yz * sizeof(cuda::GBVHElem), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 3;
				return result;
			}

			cudaStatus = cudaMemcpy(gpu_bvhTree_xz, _boxArray_xz, _num_boxArray_xz * sizeof(cuda::GBVHElem), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 3;
				return result;
			}

			cudaStatus = cudaMemcpy(gpu_bvhTree_xy, _boxArray_xy, _num_boxArray_xy * sizeof(cuda::GBVHElem), cudaMemcpyHostToDevice);
			if (cudaStatus != cudaSuccess) {
				result = 3;
				return result;
			}

			//// 采用cudaDeviceSynchronize等待GPU内核函数执行完成并且返回遇到的任何错误信息  
			//cudaStatus = cudaDeviceSynchronize();
			//if (cudaStatus != cudaSuccess) {
			//	result = 0;
			//	return result;
			//}

			return result;
		}

		int copyDexelyzOutofGPU(cuda::GOneDexel* yzDexel_, int numOutput_)
		{
			int result = -1;
			cudaError_t cudaStatus;

			cudaStatus = cudaMemcpy(yzDexel_, gpu_xyDexel, numOutput_ * sizeof(cuda::GOneDexel), cudaMemcpyDeviceToHost);
			if (cudaStatus != cudaSuccess) {
				result = 3;
				return result;
			}

			// 采用cudaDeviceSynchronize等待GPU内核函数执行完成并且返回遇到的任何错误信息  
			cudaStatus = cudaDeviceSynchronize();
			if (cudaStatus != cudaSuccess) {
				result = 0;
				return result;
			}

			return result;
		}

		int copyDexelOutofGPU(cuda::GDexel3D* Dexel_)
		{
			int result = -1;
			cudaError_t cudaStatus;

			cudaStatus = cudaMemcpy(Dexel_->yz_dexels, gpu_yzDexel, Dexel_->yz_num * sizeof(cuda::GOneDexel), cudaMemcpyDeviceToHost);
			if (cudaStatus != cudaSuccess) {
				result = 3;
				return result;
			}

			cudaStatus = cudaMemcpy(Dexel_->zx_dexels, gpu_xzDexel, Dexel_->zx_num * sizeof(cuda::GOneDexel), cudaMemcpyDeviceToHost);
			if (cudaStatus != cudaSuccess) {
				result = 3;
				return result;
			}

			cudaStatus = cudaMemcpy(Dexel_->xy_dexels, gpu_xyDexel, Dexel_->xy_num * sizeof(cuda::GOneDexel), cudaMemcpyDeviceToHost);
			if (cudaStatus != cudaSuccess) {
				result = 3;
				return result;
			}

			// 采用cudaDeviceSynchronize等待GPU内核函数执行完成并且返回遇到的任何错误信息  
			cudaStatus = cudaDeviceSynchronize();
			if (cudaStatus != cudaSuccess) {
				result = 0;
				return result;
			}

			return result;
		}

		int initDexel2DInGPU(GDexel3D*& _outDexel_, int _plane_id)
		{
			int result = -1;
			cudaError_t cudaStatus;

			if (_plane_id == 0)
			{
				cudaStatus = cudaMalloc((void**)&gpu_yzDexel, _outDexel_->yz_num * sizeof(cuda::GOneDexel));
				if (cudaStatus != cudaSuccess) {
					result = 0;
				}
			}
			else if (_plane_id == 1)
			{
				cudaStatus = cudaMalloc((void**)&gpu_xzDexel, _outDexel_->yz_num * sizeof(cuda::GOneDexel));
				if (cudaStatus != cudaSuccess) {
					result = 1;
				}
			}
			else if (_plane_id == 2)
			{
				cudaStatus = cudaMalloc((void**)&gpu_xyDexel, _outDexel_->yz_num * sizeof(cuda::GOneDexel));
				if (cudaStatus != cudaSuccess) {
					result = 2;
				}
			}

			cudaStatus = cudaDeviceSynchronize();
			if (cudaStatus != cudaSuccess) {
				result = 2;
			}

			return result;
		}

		int initDexel3DInGPU(GDexel3D*& _outDexel_)
		{
			int result = -1;
			cudaError_t cudaStatus;

			cudaStatus = cudaMalloc((void**)&gpu_yzDexel, _outDexel_->yz_num * sizeof(cuda::GOneDexel));
			if (cudaStatus != cudaSuccess) {
				result = 0;
			}

			cudaStatus = cudaMalloc((void**)&gpu_xzDexel, _outDexel_->zx_num * sizeof(cuda::GOneDexel));
			if (cudaStatus != cudaSuccess) {
				result = 1;
			}

			cudaStatus = cudaMalloc((void**)&gpu_xyDexel, _outDexel_->xy_num * sizeof(cuda::GOneDexel));
			if (cudaStatus != cudaSuccess) {
				result = 2;
			}

			cudaStatus = cudaDeviceSynchronize();
			if (cudaStatus != cudaSuccess) {
				result = 2;
			}

			return result;
		}

		__global__ void preheat() {}

		int rayTraceTemp(GDexel3D* outDexel_, GMesh& _inMesh, float& timeEllp, float _inErr)
		{
			int res_status = 0;

			int res_open = openGPU();                                  // 打开GPU
			preheat << <1, 1 >> > ();                                   // GPU预热，因为首次使用GPU准备实践会较长（7ms），所以调用空核函数预热

			// cuda计时初始化
			cudaEvent_t start, stop;
			cudaEventCreate(&start);
			cudaEventCreate(&stop);
			//cudaEventRecord(start);  // 记录起始时间戳

			gpu_number_pts = _inMesh.p_size;                           // 初始化CPU数据
			gpu_number_tri = _inMesh.t_size;
			initial_CPU(_inMesh, gpu_number_pts, gpu_number_tri);

			// 将输入的Mesh进行BVH划分，并存储成以为扁平数组(耗时0.01ms)
			//int bestNum = ceil(sqrtf((float)gpu_number_tri));
			int bestNum = 20;
			cuda::GBVHNode* outBox_yz = buildBVH_SAH_yz(cpuMesh_pts, cpuMesh_tri, 0, _inMesh.t_size - 1, bestNum);
			cuda::GBVHNode* outBox_xz = buildBVH_SAH_xz(cpuMesh_pts, cpuMesh_tri_xz, 0, _inMesh.t_size - 1, bestNum);
			cuda::GBVHNode* outBox_xy = buildBVH_SAH_xy(cpuMesh_pts, cpuMesh_tri_xy, 0, _inMesh.t_size - 1, bestNum);
			cuda::GBVHElem* outBoxarray_yz;
			cuda::GBVHElem* outBoxarray_xz;
			cuda::GBVHElem* outBoxarray_xy;
			int outBoxnum = 0;
			int outBoxnum_xz = 0;
			int outBoxnum_xy = 0;
			outBox_yz->outputLeafs(outBoxarray_yz, outBoxnum);
			outBox_xz->outputLeafs(outBoxarray_xz, outBoxnum_xz);
			outBox_xy->outputLeafs(outBoxarray_xy, outBoxnum_xy);

			// 将计算四要素传给GPU：点、三角索引、BVH二叉树、Dexel，Dexel还需要用Box初始化，可以从BVH中取
			if (outBoxnum > 0)
			{
				// 拷贝四要素进GPU，需要注意，Mesh中的点和三角索引已经在调用buildBVH_SAH函数时导入全局变量中（cpuMesh_pts，cpuMesh_tri），且重新排过序，所以导入时从全局变量复制进GPU
				if (res_open == -1)
				{
					// 将CPU中的数据拷贝到GPU中(耗时2.0ms)
					int res_imp  = importMeshFromCPUToGPU();
					int res_copy = copyTreeToGPU(outBoxarray_yz, outBoxnum, outBoxarray_xz, outBoxnum_xz, outBoxarray_xy, outBoxnum_xy);

					// 处理yz方向（耗时0.1408ms）
					//int res_init_yz = initDexel2DInGPU(outDexel_, 0);	  // 0:表示初始化yz面的dexel
					// 处理yz、xz、xy方向（耗时0.24ms）
					int res_init = initDexel3DInGPU(outDexel_);

					if (res_copy == -1)									  // 如果成功拷贝进去
					{
						// 配置yz面线程
						dim3 block(sqrt(BLOCK_RAW), sqrt(BLOCK_RAW), 1);//BLOCK_RAW
						//dim3 block(BLOCK_RAW, 1, 1);//BLOCK_RAW
						int num_all_pixels = outDexel_->pixel_y* outDexel_->pixel_z + outDexel_->pixel_x * outDexel_->pixel_z + outDexel_->pixel_x * outDexel_->pixel_y;
						int  GRID_COL = ceil(sqrtf((float)num_all_pixels / BLOCK_RAW));
						//int  GRID_COL = ceil(sqrtf((float)(outDexel_->pixel_y * outDexel_->pixel_z) / BLOCK_RAW));
						dim3 grid(GRID_COL, GRID_COL);

						// 启动GPU内核函数 对yzDexel进行批量初始化(耗时1.09142ms)
						//gpu_initial_Dexel_yz << <grid, block >> > (gpu_yzDexel, outDexel_->pixel_y, outDexel_->pixel_z, outDexel_->interval, outDexel_->box_ab);
						
						// 启动GPU内核函数 对yzDexel进行批量初始化(80万个线速，耗时2.75ms)
						cudaEventRecord(start);  // 记录起始时间戳
						gpu_initial_Dexel << <grid, block >> > (gpu_yzDexel, gpu_xzDexel, gpu_xyDexel, outDexel_->pixel_x, outDexel_->pixel_y, outDexel_->pixel_z, outDexel_->interval, outDexel_->box_ab);
						cudaDeviceSynchronize();// 采用cudaDeviceSynchronize等待GPU内核函数执行完成并且返回遇到的任何错误信息  
						//cudaEventRecord(stop);   // 记录结束时间戳

						// 循环启动：以yz面dexel为例，需要处理pixel_y*pixel_z个线素，但每次只能处理RUNTIME_PARALLEL_LIMIT
						//int circle_times = ceil((float)(outDexel_->pixel_y * outDexel_->pixel_z) / RUNTIME_PARALLEL_LIMIT);
						//for (int circle_id = 0; circle_id < circle_times; circle_id++)
						//{
						//	gpu_shoot_Box << <RUNTIME_PARALLEL_LIMIT, 1, outBoxnum * sizeof(cuda::GBVHElem) >> > (gpu_yzDexel, circle_id * RUNTIME_PARALLEL_LIMIT, gpu_bvhTree, outBoxnum);
						//}

						//copyDexelyzOutofGPU(outDexel_->yz_dexels, outDexel_->pixel_y * outDexel_->pixel_z);
						//gpu_shoot_Box3(outDexel_->yz_dexels, outDexel_->pixel_y * outDexel_->pixel_z, outBoxarray, outBoxnum);

						// 计算（耗时2.0ms）
						//gpu_shoot_Box_yz << <grid, block, outBoxnum * sizeof(cuda::GBVHElem) >> > (gpu_yzDexel, outDexel_->pixel_y * outDexel_->pixel_z, gpu_bvhTree, outBoxnum);
						// 计算（耗时4.0ms）
						//cudaEventRecord(start);  // 记录起始时间戳
						gpu_shoot_Box3D << <grid, block/*, (outBoxnum + outBoxnum_xz + outBoxnum_xy) * sizeof(cuda::GBVHElem)*/ >> > (gpu_yzDexel, outDexel_->pixel_y * outDexel_->pixel_z, gpu_bvhTree, outBoxnum, gpu_xzDexel, outDexel_->pixel_x * outDexel_->pixel_z, gpu_bvhTree_xz, outBoxnum_xz, gpu_xyDexel, outDexel_->pixel_x * outDexel_->pixel_y, gpu_bvhTree_xy, outBoxnum_xy);
						cudaDeviceSynchronize();
						//cudaEventRecord(stop);   // 记录结束时间戳

						//cudaEventRecord(start);  // 记录起始时间戳
						//// 计算（耗时3.4ms）
						//gpu_shoot_mesh_yz << <grid, block, outBoxnum * sizeof(cuda::GBVHElem) >> > (gpu_yzDexel, outDexel_->pixel_y * outDexel_->pixel_z, gpu_mesh_pts, gpu_mesh_tri, gpu_bvhTree, outBoxnum);
						gpu_shoot_mesh3D << <grid, block/*, (outBoxnum + outBoxnum_xz + outBoxnum_xy) * sizeof(cuda::GBVHElem)*/ >> > (gpu_mesh_pts, gpu_mesh_tri, gpu_mesh_tri_xz, gpu_mesh_tri_xy, gpu_yzDexel, outDexel_->pixel_y * outDexel_->pixel_z, gpu_bvhTree, outBoxnum, gpu_xzDexel, outDexel_->pixel_x * outDexel_->pixel_z, gpu_bvhTree_xz, outBoxnum_xz, gpu_xyDexel, outDexel_->pixel_x * outDexel_->pixel_y, gpu_bvhTree_xy, outBoxnum_xy);
						cudaDeviceSynchronize();
						cudaEventRecord(stop);   // 记录结束时间戳

						//// 结果输出（耗时3.4ms）
						//copyDexelyzOutofGPU(outDexel_->xy_dexels, outDexel_->pixel_x * outDexel_->pixel_y);
						copyDexelOutofGPU(outDexel_);
					}

					// cuda计时结束
					//cudaEventRecord(stop);   // 记录结束时间戳
					cudaEventSynchronize(stop);  // 等待核函数执行完成
					// 计算时间差
					cudaEventElapsedTime(&timeEllp, start, stop);
				}
				freeAll();
			}

			return res_status;
		}

		/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//                                                并行测试
		/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		void ParallelTest()
		{
			double* Para;
			cudaMallocManaged((void**)&Para, sizeof(double) * N); //统一内存寻址，CPU和GPU都可以使用 

			double ParaSum = 0;

			for (int i = 0; i < N; i++)
			{
				Para[i] = (i + 1) * 0.1;
				ParaSum += Para[i];
			}

			double d_ParaSum;
			d_ParallelTest << < 1, N >> > (Para);

			cudaDeviceSynchronize();
			d_ParaSum = Para[0];
		}

		__global__ void child_launch(int ind, int* data) {
			//data[ind] = data[ind] + 1;

			__shared__ int aaa;
			int tid = (blockIdx.y * gridDim.x + blockIdx.x) * (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;
			//int tid = (blockIdx.y* gridDim.x + blockIdx.x)* (blockDim.x* blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;

			//extern __shared__ double s[];
			//double* s_Para = (double*)s;
			__shared__ int s_Para[256];

			if (tid < 256)
				s_Para[tid] = 1.0;
			__syncthreads();

			if (tid == 0)
				aaa = 0.0;
			__syncthreads();

			for (int index = 0; index < 256; index++)
			{
				if (tid == index)
				{
					aaa += s_Para[tid];
				}
				__syncthreads();
			}

			if (tid == 0)
			{
				data[ind] += aaa;
			}
			__syncthreads();
		}

		__global__ void parent_launch(int* data, int offset) {
			//data[threadIdx.x] = threadIdx.x;
			int ind = (blockIdx.y * gridDim.x + blockIdx.x)* (blockDim.x * blockDim.y) + threadIdx.y * blockDim.x + threadIdx.x;
			//int ind = threadIdx.x + blockIdx.x * blockDim.x;
			data[ind] = ind + offset;
			
			__syncthreads();

			if (ind < 1024)
				child_launch << < 1, 256/*, 35 * sizeof(double)*/ >> > (ind, data);

			__syncthreads();

			//for (int i = 0; i < 2560; i += 1024)
			//{
			//	if(ind >= 1024*i && ind < 1024 * (i+1) && ind < 2560)
			//		child_launch << < 1, 10 >> > (ind, data);
			//}
			
			//if (threadIdx.x == 0) {
			//	child_launch << < 1, 256 >> > (data);
			//	//cudaDeviceSynchronize();
			//}

			//__syncthreads();
		}

		void host_launch(int data[]) {

			int* dev_a = 0;
			cudaError_t cudaStatus;

			// 选择用于运行的GPU  
			cudaStatus = cudaSetDevice(0);

			// 在GPU中为变量dev_a分配内存空间.  
			cudaStatus = cudaMalloc((void**)&dev_a, 2560 * sizeof(int));

			// 从主机内存复制数据到GPU内存中.  
			cudaStatus = cudaMemcpy(dev_a, data, 2560 * sizeof(int), cudaMemcpyHostToDevice);

			// 启动GPU内核函数  
			//parent_launch << < 2560, 1 >> > (dev_a);
			for (int i = 0; i < 2560; i += 1024)
			{
				parent_launch << < 1024, 1 >> > (dev_a + i, i);

				cudaDeviceSynchronize();
			}

			// 采用cudaDeviceSynchronize等待GPU内核函数执行完成并且返回遇到的任何错误信息  
			cudaStatus = cudaDeviceSynchronize();

			// 从GPU内存中复制数据到主机内存中  
			cudaStatus = cudaMemcpy(data, dev_a, 2560 * sizeof(int), cudaMemcpyDeviceToHost);


		}

		void gpu_shoot_Box3(cuda::GOneDexel* gpu_yzDexel, int _num_allDexels, cuda::GBVHElem* _bvhTree, int _num_treeNode)
		{
			// 放入共享内存
			float dir[3] = { 1.0f, 0.0f, 0.0f };

			for (int ind_block = 0; ind_block < _num_allDexels; ind_block++)
			{
				bool   res_bool = false;
				float  res_val = INFINITY;
				int    box_idx = -1;
				float  t0 = -INFINITY;
				float  t1 = INFINITY;

				for (int ind = 0; ind < _num_treeNode; ind++)
				{
					///////////////////////////////////////////////////////////////////////////////
					float  thread_val_this = 0.0f;
					bool   thread_bool_this = true;
					//float  t0				= -INFINITY;
					//float  t1				= INFINITY;

					float min[3] = { _bvhTree[ind].box_min.x, _bvhTree[ind].box_min.y, _bvhTree[ind].box_min.z };
					float max[3] = { _bvhTree[ind].box_max.x, _bvhTree[ind].box_max.y, _bvhTree[ind].box_max.z };

					for (int i = 0; i < 3; i++)
					{
						if (fabs(dir[i]) < 0.001)							  // 方向向量在某个平面内
						{
							if (gpu_yzDexel[ind_block].startPt[i] < min[i] || gpu_yzDexel[ind_block].startPt[i] > max[i]) // 如果平面不在包围盒范围内，不可能相交
							{
								thread_bool_this = false; // false表示没发生相交,3个方向有一个放向认定无交集thread_bool_this就是false
								break;
							}
						}
					}

					res_bool = res_bool || thread_bool_this;				  // 或，表示只要与一个包围盒相交就认定不算空

					if (thread_bool_this == true)							  // 如果确实相交
					{
						for (int i = 0; i < 3; i++)
						{
							if (fabs(dir[i]) > 0.001)
							{
								float t00 = (min[i] - gpu_yzDexel[ind_block].startPt[i]) / dir[i];
								float t11 = (max[i] - gpu_yzDexel[ind_block].startPt[i]) / dir[i];

								t0 = fmaxf(t00, t0);
								t1 = fminf(t11, t1);
							}
						}
						thread_val_this = (t1 >= t0) ? ((t0 > 0.0) ? (t0) : (t1)) : (-1);

						if (thread_val_this < res_val)
						{
							res_val = thread_val_this;
							box_idx = ind;
						}
					}
				}

				gpu_yzDexel[ind_block].if_intersect = res_bool;
				gpu_yzDexel[ind_block].interPt[0] = res_val;
				//gpu_yzDexel[ind_block].box_idx[0] = box_idx;
			}
		}
	}
}



