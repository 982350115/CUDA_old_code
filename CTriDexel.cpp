#include "stdafx.h"          // 预编译头文件，可以加快编译速度，通常在Visual Studio中使用。
#include "CTriDexel.h"       // 包含当前类 CTriDexel 的声明。
#include "CAMToolsQiPlugin.h"// 这个项目中其他自定义类的头文件。
#include <omp.h>             // 包含OpenMP的头文件，用于多线程并行计算，能让代码同时在多个CPU核心上跑。
#include "DexelCudaHelper.h"
#include <chrono>    // C++的标准计时器库，用来卡秒表
#include <vector>    // C++的基础数组库
#include <iostream>  // 用来在控制台打印文字

// 构造函数：当创建 CTriDexel 类的对象时，这段代码会自动运行。
CTriDexel::CTriDexel()
{
    // 创建一个 vtkPolyData 对象（用于存储3D顶点和面/线数据的结构），并用智能指针（vtkSmartPointer）来管理它，防止内存泄漏。
	polydata = vtkSmartPointer<vtkPolyData>::New();
}

// 析构函数：当 CTriDexel 对象被销毁时运行，这里为空因为使用了智能指针，系统会自动回收内存。
CTriDexel::~CTriDexel()
{

}

// 返回类型是一根指向 VTK 演员 (actor，可以在3D场景中渲染的物体) 的指针，传入参数为一个网格对象和一个间距值
/*vtkActor_ptr  CTriDexel::GPU_creatDexelModel(CGeoMesh& _oneMesh, double _interval)//重载函数，后面多次重定义，参数类型不同，用来网格化不同的模型
{
    // [1] 接通秒表，记录开始时间！
    auto start_time = std::chrono::high_resolution_clock::now();

	m_interval_ = _interval;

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
	*/
// ---------------- 替换后的 GPU_creatDexelModel 函数 ----------------
vtkActor_ptr CTriDexel::GPU_creatDexelModel(CGeoMesh& _oneMesh, double _interval)
{
    // [1] 接通秒表，记录开始时间！
    auto start_time = std::chrono::high_resolution_clock::now();

	m_interval_ = _interval;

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

    // ==========================================
    // [2] 准备送给显卡的数据！(真正适配 CGeoMesh 的数据转换)
    // ==========================================
    // 按照 CGeoMesh.h 提供的方法，一次性取出所有的点和面
    std::vector<CGeoPoint3D> points = _oneMesh.get_points();
    std::vector<faceIndex> triangles = _oneMesh.get_triangles();

    int numVertices = points.size();
    int numTriangles = triangles.size();

    // 申请两节长长的“连续车厢”用来装数据（因为显卡爱吃连续的数据）
    std::vector<float> dev_vertices(numVertices * 3); 
    std::vector<int> dev_indices(numTriangles * 3);   

    // 把取出来的所有点，一个个填进车厢里
    for (int i = 0; i < numVertices; i++) {
        dev_vertices[i * 3 + 0] = (float)points[i].xCoord();
        dev_vertices[i * 3 + 1] = (float)points[i].yCoord();
        dev_vertices[i * 3 + 2] = (float)points[i].zCoord();
    }
    
    // 把三角面每个顶点的索引，一个个存进去
    for (int i = 0; i < numTriangles; i++) {
        dev_indices[i * 3 + 0] = triangles[i].index[0];
        dev_indices[i * 3 + 1] = triangles[i].index[1];
        dev_indices[i * 3 + 2] = triangles[i].index[2];
    }
    // ==========================================

	for (int axis0 = 0; axis0 < 3; axis0++)
	{
        // 算出这个方向上有多少行和列的“网格发射点”
        int numWidth  = bbox.upper_scale[(axis0 + 1) % 3] - bbox.lower_scale[(axis0 + 1) % 3] + 1;
        int numHeight = bbox.upper_scale[(axis0 + 2) % 3] - bbox.lower_scale[(axis0 + 2) % 3] + 1;

        // 解除封印，正式呼叫显卡干活！(传入由数据数组车头 .data() 指向的数据)
		ExecuteGPUDexelization(
            numWidth, numHeight, 
            axis0, _interval, 
            bbox.lower[(axis0 + 1) % 3], bbox.lower[(axis0 + 2) % 3], bbox.lower[axis0], 
            dev_vertices.data(), dev_indices.data(), numTriangles, 
            &dexel_set[axis0]
        );
	}

	actor_ = updateDexelActor();

    // [3] 按下秒表结束键，统计总共花了多少毫秒！
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    
    std::cout << "[神奇加速器] GPU Dexel化总耗时: " << duration.count() << " 毫秒 (ms)!\n";

	return actor_;
}

vtkActor_ptr CTriDexel::creatDexelModel(std::shared_ptr<CFCLObject>& _obj, double _interval)
{
	Mesh oneMesh = _obj->get_mesh(0); // 从对象里提取出第0个网格

    // 获取该对象的最大和最小点
	CGeoPoint3D min_p = _obj->get_min_point();
	CGeoPoint3D max_p = _obj->get_max_point();
    
    // 和上面相同：计算边界框真正的物理范围
	bbox.lower[0] = min_p.xCoord() - extended_dis;
	bbox.lower[1] = min_p.yCoord() - extended_dis;
	bbox.lower[2] = min_p.zCoord() - extended_dis;
	bbox.upper[0] = max_p.xCoord() + extended_dis;
	bbox.upper[1] = max_p.yCoord() + extended_dis;
	bbox.upper[2] = max_p.zCoord() + extended_dis;

	for (int i : { 0, 1, 2 }) {
        // 计算缩放后的格子索引
		bbox.lower_scale[i] = (INT)(bbox.lower[i] / _interval) - 1;
		bbox.upper_scale[i] = (INT)(bbox.upper[i] / _interval) + 1;
	}

	embree_tool.set_mesh(oneMesh); // 给Embree工具设置需要处理的网格

// 提示编译器：接下来的 for 循环要在多个CPU线程中并行执行，以加快计算速度
#pragma omp parallel for
	for (int axis0 = 0; axis0 < 3; axis0++)
	{
        // 给特定方向（axis0）设置dexel参数
		set_dexel(axis0, _interval);
        // 使用Embree工具在 CPU 上构建 2D dexel 结构
		embree_tool.construct_2D_dexel(axis0, oneMesh, _obj->get_min_point(), dexel_set[axis0]);
	}

	actor_ = updateDexelActor(); // 更新用于显示的 actor

	return actor_;
}

vtkActor_ptr CTriDexel::creatDexelModel(Mesh& _oneMesh, double _interval)/*传入参数类型的区别：
•	Mesh& / CGeoMesh & ：基础的三角网格封装类，可能用于常规引入的 STL 模型。
•	CDelaunayMesh & ：德劳内网格（Delaunay Mesh），通常是通过点云或特定边界经过三角剖分算法生成的高质量网格对象。
•	std::shared_ptr<CFCLObject>&：FCL(Flexible Collision Library) 对象，带有包围盒树和碰撞检测特性的网格体，多用于在转化为 Dexel 前需要做快速干涉检查的场景*/
{
	//m_interval_ = 0.91;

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

	embree_tool.set_mesh(_oneMesh);
#pragma omp parallel for
	for (int axis0 = 0; axis0 < 3; axis0++)
	{
		set_dexel(axis0, _interval);
		embree_tool.construct_2D_dexel(axis0, _oneMesh, _oneMesh.get_min_point(), dexel_set[axis0]);
	}

	actor_ = updateDexelActor();

	return actor_;
}

vtkActor_ptr CTriDexel::creatDexelModel(CDelaunayMesh& _oneMesh, double _interval)
{
	//m_interval_ = 0.91;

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

	embree_tool.set_mesh(_oneMesh);
#pragma omp parallel for
	for (int axis0 = 0; axis0 < 3; axis0++)
	{
		set_dexel(axis0, _interval);
		embree_tool.construct_2D_dexel(axis0, _oneMesh, _oneMesh.get_min_point(), dexel_set[axis0]);
	}

	actor_ = updateDexelActor();

	return actor_;
}

void CTriDexel::creatDexelModel2(CDelaunayMesh& _oneMesh, double _interval)
{
	if (!_oneMesh.if_null())
	{
		//m_interval_ = 0.91;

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

		embree_tool.set_mesh(_oneMesh);
#pragma omp parallel for
		for (int axis0 = 0; axis0 < 3; axis0++)
		{
			set_dexel(axis0, _interval);
			embree_tool.construct_2D_dexel(axis0, _oneMesh, _oneMesh.get_min_point(), dexel_set[axis0]);
		}

		//updateDexelActor_byPolydate();
	}
}

// 用于设置网格间距
void CTriDexel::setInterval(double _interval)
{
	m_interval_ = _interval;
}

// 初始化特定平面（包含XY, YZ, ZX）上的 Dexel 结构
/*你可以把发射射线的过程想象成把大块的“针孔阵列图（Pin Art 玩具）”压在 3D 模型上。 这个函数做的事情就是：
1.	确定要把这个玩具压在哪面墙上（比如 X 轴相关的墙，那板子就是 YZ 平面）。
2.	根据模型的大小，算出这个板子需要做多宽、多高（边界网格索引提取）。
3.	按照指定的间距，把板子上的“孔位”全部打好，准备接下来插针（发射射线进行相交计算）。*/
void CTriDexel::set_dexel(int plane_id, double _interval)
{
    // 如果 plane_id 是 0（X轴），那它相关的就是Y（axis1=1）和Z（axis2=2）轴构成的平面
	int axis1 = (plane_id + 1) % 3;
	int axis2 = (plane_id + 2) % 3;

    // 提取这个平面上两个轴的最小和最大格子索引
	int _min_id_h = bbox.lower_scale[axis1];
	int _max_id_h = bbox.upper_scale[axis1];
	int _min_id_v = bbox.lower_scale[axis2];
	int _max_id_v = bbox.upper_scale[axis2];

    // 初始化 2D 网格表
	dexel_set[plane_id].init_dexel_2d_table(plane_id, _min_id_h, _max_id_h, _min_id_v, _max_id_v, _interval);
}

// 布尔运算：用另一个 Dexel 集合来切除当前模型的某些部分
void CTriDexel::cutByAnotherTriDexel(std::shared_ptr<CTriDexel> _anotherDexel)
{
#pragma omp parallel for // 让这三个方向的切割并行进行
	for (int axis0 = 0; axis0 < 3; axis0++) {
		const int axis1 = (axis0 + 1) % 3;
		const int axis2 = (axis0 + 2) % 3;

		// 拿到另外那个模型在 axis0 方向的数据
		CDexel_2D& cur_dexel = _anotherDexel->dexel_set[axis0];
        // 用上面的数据对自己执行 cut 裁剪操作
		dexel_set[axis0].cutByAnotherDexel(cur_dexel);
	}
}

/*这个函数的作用是将 Dexel 模型（一种用平行线段集合来表示三维形体的模型）转换为点云（Point Cloud）数据，并返回这些三维坐标点的集合。
核心逻辑解析
1.	准备容器：
•	res_output：用于存储最终生成的三维点云数据。
•	inOutSegs：作为临时容器，用于接收从模型中提取的直线段。
2.	提取并转换（核心循环）：
•	for (int axis0 : { 0, 1, 2 })：遍历 0、1、2 这三个方向（通常对应 X、Y、Z 轴）。
•	dexel_set[axis0].get_dexel_segments(inOutSegs)：从对应方向的 Dexel 集合中提取线段（即最初通过模型生成的“实体相交线”）。
•	取出线段后，通过一个内部循环，将每条线段的**起点（StartPt）和终点（EndPt）**分别写入到点云集合 res_output 中。因为 Dexel 线段的端点正好位于模型原本的表面上，所以用这些端点即可重构出模型的表面点云*/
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

// 将计算出的 Dexel 数据转换成可供显示的 VTK Actor
vtkSmartPointer<vtkActor> CTriDexel::updateDexelActor()
{
	actor_ = vtkActor::New(); // 创建一个新的 3D显示物体对象

	std::vector<CGeoSegment> inOutSegs; // 创建一个用来保存所有线段的列表（数组）
	inOutSegs.clear();                  // 清空列表

	// 遍历三个方向（x, y, z），从 dexel 集合中提取线段（在数学上就是穿过模型的一条条直线段）
	for (int axis0 : { 0, 1, 2 }) {
		dexel_set[axis0].get_dexel_segments(inOutSegs);
	}

	int num_all_segs = inOutSegs.size(); // 看看一共收集了多少条线段
	if (num_all_segs > 0)
	{
        // 准备 VTK 需要的数据结构：点集合、线集合、颜色集合
		vtkSmartPointer<vtkPoints> all_points = vtkSmartPointer<vtkPoints>::New();
		vtkSmartPointer<vtkCellArray> all_lines = vtkSmartPointer<vtkCellArray>::New();
		vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
		colors->SetNumberOfComponents(3); // 颜色由 RGB（红绿蓝）三种成分组成
		unsigned char red[3] = { 255, 0, 255 }; // 定义一种颜色：洋红色

		// step1: 设置点集合，由于一条线段有2个端点，所以点数是线段数的两倍
		all_points->SetNumberOfPoints(num_all_segs * 2);

		int id_counter = 0;
		for (int k = 0; k < num_all_segs; k++)
		{
            // 获取第 k 条线段的起点和终点
			CGeoPoint3D p0 = inOutSegs[k].getStartPt();
			CGeoPoint3D p1 = inOutSegs[k].getEndPt();
            // 把起点加入大集合
			all_points->SetPoint(id_counter, p0.xCoord(), p0.yCoord(), p0.zCoord()); 
			id_counter++;
            // 把终点加入大集合
			all_points->SetPoint(id_counter, p1.xCoord(), p1.yCoord(), p1.zCoord());
			id_counter++;
		}

		// step2: 将每两个点连成一条线
		all_lines->SetNumberOfCells(num_all_segs);
		for (int i = 0; i < num_all_segs; i++)
		{
			vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New(); // 创建一条线对象
			line->GetPointIds()->SetId(0, 2 * i);     // 线段的一头连着上面点集里的第 2*i 个点
			line->GetPointIds()->SetId(1, 2 * i + 1); // 另一头连着第 2*i + 1 个点
			all_lines->InsertNextCell(line);          // 保存这条线
		}

		// 把点集和线集装配到一个 3D 数据类（PolyData）里面
		polydata->SetPoints(all_points);
		polydata->SetLines(all_lines);

        // 创建 Mapper。在 VTK 里，Mapper 负责把几何数据翻译给显卡听
		vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
		mapper->SetInputData(polydata);

        // 给这个Actor设置颜色(紫红色)，点大小，并把 mapper 丢给它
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

	// 测试：祁
	for (int axis0 : { 0, 1, 2 }) {
		dexel_set[axis0].get_dexel_segments(inOutSegs);
	}
	//dexel_set[0].get_dexel_segments(inOutSegs);

	int num_all_segs = inOutSegs.size();
	if (num_all_segs > 0)
	{
		vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
		vtkSmartPointer<vtkCellArray>		  all_lines = vtkSmartPointer<vtkCellArray>::New();
		vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
		colors->SetNumberOfComponents(3);
		unsigned char red[3] = { 255, 255, 255 };

		//// step1:先把所有的放入点的集合中
		//   必须先设置集合大小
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

		//// step2:再把line作为数据单元放到cell的集合中
		all_lines->SetNumberOfCells(num_all_segs);
		for (int i = 0; i < num_all_segs; i++)
		{
			vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
			line->GetPointIds()->SetId(0, 2 * i);
			line->GetPointIds()->SetId(1, 2 * i + 1);
			all_lines->InsertNextCell(line);
		}

		//创建vtkPolyData
		polydata->SetPoints(all_points);//指定数据集的几何结构
		polydata->SetLines(all_lines);
		colors->InsertNextTypedTuple(red);
		//polydata->GetCellData()->SetScalars(colors);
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
