#include "stdafx.h"          // 预编译头文件，可以加快编译速度，通常在Visual Studio中使用。
#include "CTriDexel.h"       // 包含当前类 CTriDexel 的声明。
#include "CAMToolsQiPlugin.h"// 这个项目中其他自定义类的头文件。
#include <omp.h>             // 包含OpenMP的头文件，用于多线程并行计算，能让代码同时在多个CPU核心上跑。
#include "DexelCudaHelper.h" // 咱家的显卡翻译官
#include <chrono>            // C++的标准计时器库，用来卡秒表
#include <vector>            // C++的基础数组库
#include <iostream>          // 用来在控制台打印文字
#include <windows.h>         // 用来调用系统弹窗或输出调试信息的库
#include <string>            // 用来处理文字串

// 构造函数：当创建 CTriDexel 类的对象时，这段代码会自动运行。
CTriDexel::CTriDexel()
{
    // 创建一个 vtkPolyData 对象（用于存储3D顶点和面/线数据的结构），并用智能指针（vtkSmartPointer）来管理它，防止内存泄漏。
	polydata = vtkSmartPointer<vtkPolyData>::New();
}

// 析构函数：当 CTriDexel 对象被销毁时运行，系统会自动回收内存。
CTriDexel::~CTriDexel()
{
}

// =========================================================================================
// 1. 接收 CGeoMesh 类型的模型进行线素化 (完全 GPU 加速版)
// =========================================================================================
vtkActor_ptr CTriDexel::GPU_creatDexelModel(CGeoMesh& _oneMesh, double _interval)
{
    // [1. 开始计时] 掐下高精度秒表
    auto start_time = std::chrono::high_resolution_clock::now();

	m_interval_ = _interval;

    // 获取模型的角落顶点
	CGeoPoint3D min_p = _oneMesh.get_min_point();
	CGeoPoint3D max_p = _oneMesh.get_max_point();
    
    // 撑大一点包围盒，防止模型贴着墙
	bbox.lower[0] = min_p.xCoord() - extended_dis;
	bbox.lower[1] = min_p.yCoord() - extended_dis;
	bbox.lower[2] = min_p.zCoord() - extended_dis;
    
	bbox.upper[0] = max_p.xCoord() + extended_dis;
	bbox.upper[1] = max_p.yCoord() + extended_dis;
	bbox.upper[2] = max_p.zCoord() + extended_dis;

    // 算出各个长宽方向有多少个需要发起的射线间距（格子）
	for (int i : { 0, 1, 2 }) {
		bbox.lower_scale[i] = (INT)(bbox.lower[i] / _interval) - 1;
		bbox.upper_scale[i] = (INT)(bbox.upper[i] / _interval) + 1;
	}

    // [2. 提取数据给 GPU] 
    // GPU只认识一维连续内存，所以把顶点的 XYZ 和三角形的 3个顶点索引拆解合并到一维 std::vector 中。
    std::vector<CGeoPoint3D> points = _oneMesh.get_points();
    std::vector<faceIndex> triangles = _oneMesh.get_triangles();

    int numVertices = points.size();//三角形顶点坐标数量
    int numTriangles = triangles.size();//顶点坐标索引数量

    // 申请两个纯数字的一维数组“大车厢”，作为给显卡的贡品
    std::vector<float> dev_vertices(numVertices * 3); 
    std::vector<int> dev_indices(numTriangles * 3);   

    // 把大模型的每一个三维点的 XYZ 都拆开放进去
    for (int i = 0; i < numVertices; i++) {
        dev_vertices[i * 3 + 0] = (float)points[i].xCoord();
        dev_vertices[i * 3 + 1] = (float)points[i].yCoord();
        dev_vertices[i * 3 + 2] = (float)points[i].zCoord();
    }
    
    // 把记录模型面（三角形）是哪3个点连在一块的三个数字放进去
    for (int i = 0; i < numTriangles; i++) {
        dev_indices[i * 3 + 0] = triangles[i].index[0];
        dev_indices[i * 3 + 1] = triangles[i].index[1];
        dev_indices[i * 3 + 2] = triangles[i].index[2];
    }

    // [3. 呼叫显卡跑起来]
	for (int axis0 = 0; axis0 < 3; axis0++)
	{
		set_dexel(axis0, _interval); // 确保每一面都已经根据界限分配好基础表格阵列

        // 计算在这个指定方向上投射“射线阵列”的长、宽根数
        int numWidth  = bbox.upper_scale[(axis0 + 1) % 3] - bbox.lower_scale[(axis0 + 1) % 3] + 1;
        int numHeight = bbox.upper_scale[(axis0 + 2) % 3] - bbox.lower_scale[(axis0 + 2) % 3] + 1;
        /*这两个数组是 CPU 用来接收 GPU 计算结果的“容器”。
在 Dexel（线素化）算法中，系统会向 3D 模型发射一个密集的 2D 射线阵列（总数量为 numWidth * numHeight），来检测射线穿过模型的位置。
具体作用如下：
1.	res_hitCounts (命中次数统计)
•	作用：记录每一根射线究竟穿透了模型多少次（有几个交点）。
•	大小：numWidth * numHeight（每一根射线对应一个数字）。
•	类型：使用 char（1字节）是为了节省内存，因为一条射线穿透模型的次数通常很少，远低于 char 的上限（255次）。
2.	res_hits (交点深度数据)
•	作用：记录每一根射线穿透模型的具体坐标位置（深度/Z轴值）。
•	大小：numWidth * numHeight * 32。
•	细节：乘以后面的 32 意味着在设计层面，限制了每根射线最多记录 32 个交点数据。
如果一条射线穿透了模型（一进一出成对出现），GPU 就会把具体的坐标填入这个一维大数组的对应分段中。*/
        std::vector<float> res_hits(numWidth * numHeight * 32);
        std::vector<char> res_hitCounts(numWidth * numHeight);

        try {
            // 调用刚才定义的外部 CUDA 函数，真正将以上数据推去显卡做大量并行相交测试
            ExecuteGPUDexelization(
                numWidth, numHeight, axis0, _interval, 
                bbox.lower[0], bbox.lower[1], bbox.lower[2], 
                dev_vertices.data(), numVertices, dev_indices.data(), numTriangles, 
                res_hits.data(), res_hitCounts.data()
            );
        } catch (const std::exception& e) {
            std::string err_msg = "GPU Dexelization Failed: ";
            err_msg += e.what();
            err_msg += "\n";
            OutputDebugStringA(err_msg.c_str());
            std::cerr << err_msg;
            continue;
        }

        // 将 GPU 算完一维扁平数据解析并填回 CPU 的二维 Dexel 保存结构 (dexel_set) 里
		int bas_h = dexel_set[axis0].get_min_h();//获取这个方向上的绝对索引起点（左上角）的 h 和 v 值，方便下面把 GPU 给的相对坐标转换回绝对坐标
        int bas_v = dexel_set[axis0].get_min_v();

        for (int y = 0; y < numHeight; ++y) {
            for (int x = 0; x < numWidth; ++x) {
                int linearIndex = y * numWidth + x;//将二维转化为1维
                int count = res_hitCounts[linearIndex];
                if (count >= 2) { // 如果射线有效（击中了表面）
					int real_h = bas_h + x;//将GPU给的相对坐标转换回绝对坐标，因为GPU只知道它是从0开始的，而我们整个Dexel结构可能是从100开始的，所以要加上这个偏移量
                    int real_v = bas_v + y;
                    // 保存每一根击中射线段(Z-depth 入口与出口)
					CDexel theDex = dexel_set[axis0].get_dexel(real_h, real_v);//先拿到这个格子里原本的Dexel对象（可能是空的），然后把GPU给的交点加入这个Dexel对象里
                    for (int i = 0; i < count - 1; i += 2) {
					    theDex.add_dexel_value((double)res_hits[linearIndex * 32 + i], (double)res_hits[linearIndex * 32 + i + 1]);//把GPU给的交点加入这个Dexel对象里
                    }
					dexel_set[axis0].set_dexel(real_h, real_v, theDex);//再把这个Dexel对象放回这个格子里覆盖掉原来的（可能是空的）Dexel对象
                }
            }
        }
	}

    // 把刚才获得的离散射线结构转换为 VTK 可以渲染的线条对象
	actor_ = updateDexelActor();

    // [4. 结束计时并输出跑分] 打印耗时到调试窗口和控制台
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    
    // 给打出来的字带上它的类型标记，方便找
    std::string msg = "[(CGeoMesh01)] GPU Dexel Time: " + std::to_string(duration.count()) + "  (ms)!\n";
    OutputDebugStringA(msg.c_str());
    std::cout << msg;

	return actor_;
}

// =========================================================================================
// 2. 接收包含复杂碰撞树的 FCL 对象 (CFCLObject) (带有了底层的 GPU 替换)
// =========================================================================================
vtkActor_ptr CTriDexel::creatDexelModel(std::shared_ptr<CFCLObject>& _obj, double _interval)
{
    // [1. 秒表启动]
    auto start_time = std::chrono::high_resolution_clock::now();

    // 从 FCL 最外层剥离出内部网格 Mesh 体（包含全部子 mesh）
	Mesh oneMesh = _obj->get_all_mesh(); 

	CGeoPoint3D min_p = _obj->get_min_point();
	CGeoPoint3D max_p = _obj->get_max_point();
    
    // 设置物理边界框
	bbox.lower[0] = min_p.xCoord() - extended_dis;
	bbox.lower[1] = min_p.yCoord() - extended_dis;
	bbox.lower[2] = min_p.zCoord() - extended_dis;
	bbox.upper[0] = max_p.xCoord() + extended_dis;
	bbox.upper[1] = max_p.yCoord() + extended_dis;
	bbox.upper[2] = max_p.zCoord() + extended_dis;

	for (int i : { 0, 1, 2 }) {
		bbox.lower_scale[i] = (INT)(bbox.lower[i] / _interval) - 1;
		bbox.upper_scale[i] = (INT)(bbox.upper[i] / _interval) + 1;
	}

    // [2. 数据提取]：从 Mesh 类型里拿出底层 fcl 的坐标向量和三角图元
    int numVertices = oneMesh.vertices.size();
    int numTriangles = oneMesh.indices.size();

    // 造车厢
    std::vector<float> dev_vertices(numVertices * 3); 
    std::vector<int> dev_indices(numTriangles * 3);   

    for (int i = 0; i < numVertices; i++) {
        dev_vertices[i * 3 + 0] = (float)oneMesh.vertices[i][0]; // fcl::Vector3d 可以用中括号或者 [0], [1] 获取坐标
        dev_vertices[i * 3 + 1] = (float)oneMesh.vertices[i][1];
        dev_vertices[i * 3 + 2] = (float)oneMesh.vertices[i][2];
    }
    
    for (int i = 0; i < numTriangles; i++) {
        dev_indices[i * 3 + 0] = oneMesh.indices[i][0]; // fcl::Triangle 拿到顶点的图元编号
        dev_indices[i * 3 + 1] = oneMesh.indices[i][1];
        dev_indices[i * 3 + 2] = oneMesh.indices[i][2];
    }

    // [3. 呼叫显卡跑起来] 取代以前的 embree 操作
	for (int axis0 = 0; axis0 < 3; axis0++)
	{
		set_dexel(axis0, _interval); // 依旧保留原来的基本设置函数以防崩盘
        
        int numWidth  = bbox.upper_scale[(axis0 + 1) % 3] - bbox.lower_scale[(axis0 + 1) % 3] + 1;
        int numHeight = bbox.upper_scale[(axis0 + 2) % 3] - bbox.lower_scale[(axis0 + 2) % 3] + 1;

        std::vector<float> res_hits(numWidth * numHeight * 32);
        std::vector<char> res_hitCounts(numWidth * numHeight);

		try {
			ExecuteGPUDexelization(
				numWidth, numHeight, 
				axis0, _interval, 
				bbox.lower[0], bbox.lower[1], bbox.lower[2], 
				dev_vertices.data(), numVertices, dev_indices.data(), numTriangles, 
				res_hits.data(), res_hitCounts.data()
			);
		} catch (const std::exception& e) {
			std::string err_msg = "GPU Dexelization Failed: ";
			err_msg += e.what();
			err_msg += "\n";
			OutputDebugStringA(err_msg.c_str());
			std::cerr << err_msg;
			continue;
		}

        int bas_h = dexel_set[axis0].get_min_h();
        int bas_v = dexel_set[axis0].get_min_v();

        for (int y = 0; y < numHeight; ++y) {
            for (int x = 0; x < numWidth; ++x) {
                int linearIndex = y * numWidth + x;
                int count = res_hitCounts[linearIndex];
                if (count >= 2) {
                    int real_h = bas_h + x;
                    int real_v = bas_v + y;
                    
                    CDexel theDex = dexel_set[axis0].get_dexel(real_h, real_v);
                    for (int i = 0; i < count - 1; i += 2) {
                        theDex.add_dexel_value((double)res_hits[linearIndex * 32 + i], (double)res_hits[linearIndex * 32 + i + 1]);
                    }
                    dexel_set[axis0].set_dexel(real_h, real_v, theDex);
                }
            }
        }
	}

	actor_ = updateDexelActor(); 

    // [4. 秒表停止，打印时间]
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    std::string msg = "[(CFCL_Mesh02)] GPU Dexel TIME: " + std::to_string(duration.count()) + " ms\n";
    OutputDebugStringA(msg.c_str());
    std::cout << msg;

	return actor_;
}

// =========================================================================================
// 3. 接收普通的源网格实体 Mesh 
// =========================================================================================
vtkActor_ptr CTriDexel::creatDexelModel(Mesh& _oneMesh, double _interval)
{
    // [1. 秒表启动]
    auto start_time = std::chrono::high_resolution_clock::now();

	CGeoPoint3D min_p = _oneMesh.get_min_point();
	CGeoPoint3D max_p = _oneMesh.get_max_point();
	bbox.lower[0] = min_p.xCoord() - extended_dis;
	bbox.lower[1] = min_p.yCoord() - extended_dis;
	bbox.lower[2] = min_p.zCoord() - extended_dis;
	bbox.upper[0] = max_p.xCoord() + extended_dis;
	bbox.upper[1] = max_p.yCoord() + extended_dis;
	bbox.upper[2] = max_p.zCoord() + extended_dis;

	for (int i : { 0, 1, 2 }) {
		bbox.lower_scale[i] = (INT)(bbox.lower[i] / _interval) - 1;
		bbox.upper_scale[i] = (INT)(bbox.upper[i] / _interval) + 1;
	}

    // [2. 提取数据] (其实它里面存的也是 fcl库结构)
    int numVertices = _oneMesh.vertices.size();
    int numTriangles = _oneMesh.indices.size();

    std::vector<float> dev_vertices(numVertices * 3); 
    std::vector<int> dev_indices(numTriangles * 3);   

    for (int i = 0; i < numVertices; i++) {
        dev_vertices[i * 3 + 0] = (float)_oneMesh.vertices[i][0]; 
        dev_vertices[i * 3 + 1] = (float)_oneMesh.vertices[i][1];
        dev_vertices[i * 3 + 2] = (float)_oneMesh.vertices[i][2];
    }
    
    for (int i = 0; i < numTriangles; i++) {
        dev_indices[i * 3 + 0] = _oneMesh.indices[i][0]; 
        dev_indices[i * 3 + 1] = _oneMesh.indices[i][1];
        dev_indices[i * 3 + 2] = _oneMesh.indices[i][2];
    }

    // [3. 并发派往GPU]
	for (int axis0 = 0; axis0 < 3; axis0++)
	{
		set_dexel(axis0, _interval);
        int numWidth  = bbox.upper_scale[(axis0 + 1) % 3] - bbox.lower_scale[(axis0 + 1) % 3] + 1;
        int numHeight = bbox.upper_scale[(axis0 + 2) % 3] - bbox.lower_scale[(axis0 + 2) % 3] + 1;

        std::vector<float> res_hits(numWidth * numHeight * 32);
        std::vector<char> res_hitCounts(numWidth * numHeight);

        try {
		    ExecuteGPUDexelization(numWidth, numHeight, axis0, _interval, 
                bbox.lower[0], bbox.lower[1], bbox.lower[2], 
                dev_vertices.data(), numVertices, 
                dev_indices.data(), numTriangles, 
                res_hits.data(), res_hitCounts.data());
        } catch (const std::exception& e) {
            std::string err_msg = "GPU Dexelization Failed: ";
            err_msg += e.what();
            err_msg += "\n";
            OutputDebugStringA(err_msg.c_str());
            std::cerr << err_msg;
            continue; // 跳过当前轴的线素化，防止崩溃
        }

        int bas_h = dexel_set[axis0].get_min_h();
        int bas_v = dexel_set[axis0].get_min_v();

        for (int y = 0; y < numHeight; ++y) {
            for (int x = 0; x < numWidth; ++x) {
                int linearIndex = y * numWidth + x;
                int count = res_hitCounts[linearIndex];
                if (count >= 2) {
                    int real_h = bas_h + x;
                    int real_v = bas_v + y;
                    
                    CDexel theDex = dexel_set[axis0].get_dexel(real_h, real_v);
                    for (int i = 0; i < count - 1; i += 2) {
                        theDex.add_dexel_value((double)res_hits[linearIndex * 32 + i], (double)res_hits[linearIndex * 32 + i + 1]);
                    }
                    dexel_set[axis0].set_dexel(real_h, real_v, theDex);
                }
            }
        }
	}

	actor_ = updateDexelActor();

    // [4. 秒表停止，打印时间]
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    std::string msg = "[ ( Mesh03)] GPU Dexel Time: " + std::to_string(duration.count()) + " ms!\n";
    OutputDebugStringA(msg.c_str());
    std::cout << msg;

	return actor_;
}

// =========================================================================================
// 4. 接收 德劳内切割后网格 (CDelaunayMesh) 的重载
// =========================================================================================
vtkActor_ptr CTriDexel::creatDexelModel(CDelaunayMesh& _oneMesh, double _interval)
{
    // [1. 计时开启]
    auto start_time = std::chrono::high_resolution_clock::now();

	CGeoPoint3D min_p = _oneMesh.get_min_point();
	CGeoPoint3D max_p = _oneMesh.get_max_point();
	bbox.lower[0] = min_p.xCoord() - extended_dis;
	bbox.lower[1] = min_p.yCoord() - extended_dis;
	bbox.lower[2] = min_p.zCoord() - extended_dis;
	bbox.upper[0] = max_p.xCoord() + extended_dis;
	bbox.upper[1] = max_p.yCoord() + extended_dis;
	bbox.upper[2] = max_p.zCoord() + extended_dis;

	for (int i : { 0, 1, 2 }) {
		bbox.lower_scale[i] = (INT)(bbox.lower[i] / _interval) - 1;
		bbox.upper_scale[i] = (INT)(bbox.upper[i] / _interval) + 1;
	}

    // [2. 提取德劳内网格底层的原始 Fcl 阵列]
    // （在查阅 CDelaunayMesh.h 之后，得知可以用这两个获取引用）
    std::vector<fcl::Vector3d>& delau_vertices = _oneMesh.get_all_vertexes();
    std::vector<fcl::Triangle>& delau_indices  = _oneMesh.get_all_indexes();

    int numVertices = delau_vertices.size();
    int numTriangles = delau_indices.size();

    std::vector<float> dev_vertices(numVertices * 3); 
    std::vector<int> dev_indices(numTriangles * 3);   

    for (int i = 0; i < numVertices; i++) {
        dev_vertices[i * 3 + 0] = (float)delau_vertices[i][0]; 
        dev_vertices[i * 3 + 1] = (float)delau_vertices[i][1];
        dev_vertices[i * 3 + 2] = (float)delau_vertices[i][2];
    }
    
    for (int i = 0; i < numTriangles; i++) {
        dev_indices[i * 3 + 0] = delau_indices[i][0]; 
        dev_indices[i * 3 + 1] = delau_indices[i][1];
        dev_indices[i * 3 + 2] = delau_indices[i][2];
    }

    // [3. 全盘交由 GPU 执行]
	for (int axis0 = 0; axis0 < 3; axis0++)
	{
		set_dexel(axis0, _interval);
        int numWidth  = bbox.upper_scale[(axis0 + 1) % 3] - bbox.lower_scale[(axis0 + 1) % 3] + 1;
        int numHeight = bbox.upper_scale[(axis0 + 2) % 3] - bbox.lower_scale[(axis0 + 2) % 3] + 1;

        std::vector<float> res_hits(numWidth * numHeight * 32);
        std::vector<char> res_hitCounts(numWidth * numHeight);

		try {
			ExecuteGPUDexelization(numWidth, numHeight, axis0, _interval, 
				bbox.lower[0], bbox.lower[1], bbox.lower[2], 
				dev_vertices.data(), numVertices, dev_indices.data(), numTriangles, 
				res_hits.data(), res_hitCounts.data()
			);
		} catch (const std::exception& e) {
			std::string err_msg = "GPU Dexelization Failed: ";
			err_msg += e.what();
			err_msg += "\n";
			OutputDebugStringA(err_msg.c_str());
			std::cerr << err_msg;
			continue;
		}

        int bas_h = dexel_set[axis0].get_min_h();
        int bas_v = dexel_set[axis0].get_min_v();

        for (int y = 0; y < numHeight; ++y) {
            for (int x = 0; x < numWidth; ++x) {
                int linearIndex = y * numWidth + x;
                int count = res_hitCounts[linearIndex];
                if (count >= 2) {
                    int real_h = bas_h + x;
                    int real_v = bas_v + y;
                    
                    CDexel theDex = dexel_set[axis0].get_dexel(real_h, real_v);
                    for (int i = 0; i < count - 1; i += 2) {
                        theDex.add_dexel_value((double)res_hits[linearIndex * 32 + i], (double)res_hits[linearIndex * 32 + i + 1]);
                    }
                    dexel_set[axis0].set_dexel(real_h, real_v, theDex);
                }
            }
        }
	}

	actor_ = updateDexelActor();

    // [4. 拦截并打印跑分]
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    std::string msg = "[mesh04] GPU Dexel Total Time: " + std::to_string(duration.count()) + " ms!\n";
    OutputDebugStringA(msg.c_str());
    std::cout << msg;

	return actor_;
}

void CTriDexel::creatDexelModel2(CDelaunayMesh& _oneMesh, double _interval)
{
	if (!_oneMesh.if_null())
	{
		CGeoPoint3D min_p = _oneMesh.get_min_point();
		CGeoPoint3D max_p = _oneMesh.get_max_point();
		bbox.lower[0] = min_p.xCoord() - extended_dis;
		bbox.lower[1] = min_p.yCoord() - extended_dis;
		bbox.lower[2] = min_p.zCoord() - extended_dis;
		bbox.upper[0] = max_p.xCoord() + extended_dis;
		bbox.upper[1] = max_p.yCoord() + extended_dis;
		bbox.upper[2] = max_p.zCoord() + extended_dis;

		for (int i : { 0, 1, 2 }) {
			bbox.lower_scale[i] = (INT)(bbox.lower[i] / _interval) - 1;
			bbox.upper_scale[i] = (INT)(bbox.upper[i] / _interval) + 1;
		}

        // --- 对于这个纯函数版本同样用 GPU 代替原有 cpu 构建 ---
        std::vector<fcl::Vector3d>& delau_vertices = _oneMesh.get_all_vertexes();
        std::vector<fcl::Triangle>& delau_indices  = _oneMesh.get_all_indexes();
        int numVertices = delau_vertices.size();
        int numTriangles = delau_indices.size();

        std::vector<float> dev_vertices(numVertices * 3); std::vector<int> dev_indices(numTriangles * 3);   
        for (int i = 0; i < numVertices; i++) {
            dev_vertices[i*3+0] = (float)delau_vertices[i][0]; dev_vertices[i*3+1] = (float)delau_vertices[i][1]; dev_vertices[i*3+2] = (float)delau_vertices[i][2];
        }
        for (int i = 0; i < numTriangles; i++) {
            dev_indices[i*3+0] = delau_indices[i][0]; dev_indices[i*3+1] = delau_indices[i][1]; dev_indices[i*3+2] = delau_indices[i][2];
        }

		for (int axis0 = 0; axis0 < 3; axis0++)
		{
			set_dexel(axis0, _interval);
            int numW = bbox.upper_scale[(axis0+1)%3] - bbox.lower_scale[(axis0+1)%3] + 1;
            int numH = bbox.upper_scale[(axis0+2)%3] - bbox.lower_scale[(axis0+2)%3] + 1;
            
            std::vector<float> res_hits(numW * numH * 32);
            std::vector<char> res_hitCounts(numW * numH);

            try {
                ExecuteGPUDexelization(numW, numH, axis0, _interval, bbox.lower[0], bbox.lower[1], bbox.lower[2], 
                    dev_vertices.data(), numVertices, // <---- 【新增】：在这里将提取的点数乖乖送过去！
                    dev_indices.data(), numTriangles, 
                    res_hits.data(), res_hitCounts.data());
            } catch (const std::exception& e) {
                std::string err_msg = "GPU Dexelization Failed: ";
                err_msg += e.what();
                err_msg += "\n";
                OutputDebugStringA(err_msg.c_str());
                std::cerr << err_msg;
                continue;
            }

            int bas_h = dexel_set[axis0].get_min_h();
            int bas_v = dexel_set[axis0].get_min_v();

            for (int y = 0; y < numH; ++y) {
                for (int x = 0; x < numW; ++x) {
                    int linearIndex = y * numW + x;
                    int count = res_hitCounts[linearIndex];
                    if (count >= 2) {
                        int real_h = bas_h + x;
                        int real_v = bas_v + y;
                        
                        CDexel theDex = dexel_set[axis0].get_dexel(real_h, real_v);
                        theDex.init_dexel_value(real_h, real_v);
                        for (int i = 0; i < count - 1; i += 2) {
                            theDex.add_dexel_value((double)res_hits[linearIndex * 32 + i], (double)res_hits[linearIndex * 32 + i + 1]);
                        }
                        dexel_set[axis0].set_dexel(real_h, real_v, theDex);
                    }
                }
            }
		}
	}
}

// ========== 以下为维持不变的支持函数（设置/切割/出图部分不变） ==========

void CTriDexel::setInterval(double _interval)
{
	m_interval_ = _interval;
}

// 初始化特定平面上的 Dexel 结构
void CTriDexel::set_dexel(int plane_id, double _interval)
{
	int axis1 = (plane_id + 1) % 3;
	int axis2 = (plane_id + 2) % 3;

	int _min_id_h = bbox.lower_scale[axis1];
	int _max_id_h = bbox.upper_scale[axis1];
	int _min_id_v = bbox.lower_scale[axis2];
	int _max_id_v = bbox.upper_scale[axis2];

	dexel_set[plane_id].init_dexel_2d_table(plane_id, _min_id_h, _max_id_h, _min_id_v, _max_id_v, _interval);
}

// 布尔运算：用另一个 Dexel 集合来切除当前模型的某些部分，切割计算保留不变
void CTriDexel::cutByAnotherTriDexel(std::shared_ptr<CTriDexel> _anotherDexel)
{
#pragma omp parallel for 
	for (int axis0 = 0; axis0 < 3; axis0++) {
		const int axis1 = (axis0 + 1) % 3;
		const int axis2 = (axis0 + 2) % 3;

		CDexel_2D& cur_dexel = _anotherDexel->dexel_set[axis0];
		dexel_set[axis0].cutByAnotherDexel(cur_dexel);
	}
}

// 将 Dexel 模型转换为点云导出给后续界面
std::vector<CGeoPoint3D> CTriDexel::outputResult_PointCloud()
{
	std::vector<CGeoPoint3D> res_output;

	std::vector<CGeoSegment> inOutSegs;
	inOutSegs.clear();

	for (int axis0 : { 0, 1, 2 }) {
		dexel_set[axis0].get_dexel_segments(inOutSegs);

		int num_all_segs = inOutSegs.size();
		if (num_all_segs > 0)
		{
			for (int i = 0; i < num_all_segs; i++)
			{
				res_output.push_back(inOutSegs[i].getStartPt());
				res_output.push_back(inOutSegs[i].getEndPt());
			}
		}
	}

	return res_output;
}

// 把线段包还原成能在 VTK 引擎引擎里看见的长条
vtkSmartPointer<vtkActor> CTriDexel::updateDexelActor()
{
	actor_ = vtkActor::New(); 

	std::vector<CGeoSegment> inOutSegs; 
	inOutSegs.clear();                  

	for (int axis0 : { 0, 1, 2 }) {
		dexel_set[axis0].get_dexel_segments(inOutSegs);
	}

	int num_all_segs = inOutSegs.size(); 
	if (num_all_segs > 0)
	{
		vtkSmartPointer<vtkPoints> all_points = vtkSmartPointer<vtkPoints>::New();
		vtkSmartPointer<vtkCellArray> all_lines = vtkSmartPointer<vtkCellArray>::New();
		vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
		colors->SetNumberOfComponents(3); 
		unsigned char red[3] = { 255, 0, 255 }; 

		all_points->SetNumberOfPoints(num_all_segs * 2);

		int id_counter = 0;
		for (int k = 0; k < num_all_segs; k++)
		{
			CGeoPoint3D p0 = inOutSegs[k].getStartPt();
			CGeoPoint3D p1 = inOutSegs[k].getEndPt();
			all_points->SetPoint(id_counter, p0.xCoord(), p0.yCoord(), p0.zCoord()); 
			id_counter++;
			all_points->SetPoint(id_counter, p1.xCoord(), p1.yCoord(), p1.zCoord());
			id_counter++;
		}

		all_lines->SetNumberOfCells(num_all_segs);
		for (int i = 0; i < num_all_segs; i++)
		{
			vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New(); 
			line->GetPointIds()->SetId(0, 2 * i);     
			line->GetPointIds()->SetId(1, 2 * i + 1); 
			all_lines->InsertNextCell(line);          
		}

		polydata->SetPoints(all_points);
		polydata->SetLines(all_lines);

		vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
		mapper->SetInputData(polydata);

		actor_->GetProperty()->SetColor(1, 0, 1);
		actor_->GetProperty()->SetPointSize(5);
		actor_->SetMapper(mapper);
	}

	return actor_;
}

void CTriDexel::updateDexelActor_byPolydate()
{
	polydata->DeleteCells();
	std::vector<CGeoSegment> inOutSegs;
	inOutSegs.clear();

	for (int axis0 : { 0, 1, 2 }) {
		dexel_set[axis0].get_dexel_segments(inOutSegs);
	}

	int num_all_segs = inOutSegs.size();
	if (num_all_segs > 0)
	{
		vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
		vtkSmartPointer<vtkCellArray>		  all_lines = vtkSmartPointer<vtkCellArray>::New();
		vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
		colors->SetNumberOfComponents(3);
		unsigned char red[3] = { 255, 255, 255 };

		all_points->SetNumberOfPoints(num_all_segs * 2);

		int id_counter = 0;
		for (int k = 0; k < num_all_segs; k++)
		{
			CGeoPoint3D p0 = inOutSegs[k].getStartPt();
			CGeoPoint3D p1 = inOutSegs[k].getEndPt();
			all_points->SetPoint(id_counter, p0.xCoord(), p0.yCoord(), p0.zCoord()); // 将坐标存储进点类中
			id_counter++;
			all_points->SetPoint(id_counter, p1.xCoord(), p1.yCoord(), p1.zCoord());
			id_counter++;
		}

		all_lines->SetNumberOfCells(num_all_segs);
		for (int i = 0; i < num_all_segs; i++)
		{
			vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
			line->GetPointIds()->SetId(0, 2 * i);
			line->GetPointIds()->SetId(1, 2 * i + 1);
			all_lines->InsertNextCell(line);
		}

		polydata->SetPoints(all_points);
		polydata->SetLines(all_lines);
		colors->InsertNextTypedTuple(red);
		polydata->Modified();
	}
}

//void CTriDexel::set_xy_dexel(double min_x, double max_x, double min_y, double max_y, double _interval)
//{
//	int _min_id_h = (INT) (min_x / _interval);
//	int _max_id_h = (INT) (max_x / _interval);
//	int _min_id_v = (INT) (min_y / _interval);
//	int _max_id_v = (INT) (max_y / _interval);
//
//	dexel_set_xy.init_dexel_2d_table(xy_plane, _min_id_h, _max_id_h, _min_id_v, _max_id_v, _interval);
//}
//
//void CTriDexel::set_yz_dexel(double min_y, double max_y, double min_z, double max_z, double _interval)
//{
//	int _min_id_h = (INT)(min_y / _interval);
//	int _max_id_h = (INT)(max_y / _interval);
//	int _min_id_v = (INT)(min_z / _interval);
//	int _max_id_v = (INT)(max_z / _interval);
//
//	dexel_set_yz.init_dexel_2d_table(yz_plane, _min_id_h, _max_id_h, _min_id_v, _max_id_v, _interval);
//}
//
//void CTriDexel::set_zx_dexel(double min_z, double max_z, double min_x, double max_x, double _interval)
//{
//	int _min_id_h = (INT)(min_z / _interval);
//	int _max_id_h = (INT)(max_z / _interval);
//	int _min_id_v = (INT)(min_x / _interval);
//	int _max_id_v = (INT)(max_x / _interval);
//
//	dexel_set_zx.init_dexel_2d_table(zx_plane, _min_id_h, _max_id_h, _min_id_v, _max_id_v, _interval);
//}
