#pragma once
#include <memory>
#include <vector>
#include "CDexel_Segment.h"
#include "CGeoSegment.h"

// 补回原本的 CDexel 类定义
class CDexel
{
public:
	CDexel();
	~CDexel();

	void init_dexel_value(int _id_horizontal, int _id_vertical);
	void init_dexel_value(int _id_horizontal, int _id_vertical, double _min_val, double _max_val);

	void copy_dexel(CDexel& _one_dexel);
	void add_dexel_value(double _min_val, double _max_val);   // 基于射线法从负向向正向射，得到交点加入

	void boolean_with_other_segment(CDexel& _otherSegment);

	int  get_number();
	CDexel_Segment get_segment(int _id);

	bool get_if_exist() { return if_exist; }
	void set_if_exist(bool _TorF) { if_exist = _TorF; }

	int get_h_coord() {	return id_horizontal; }
	int get_v_coord() { return id_vertical; }

private:
	int id_horizontal;					                     
	int id_vertical;					                     

	bool if_exist = false;

	std::vector<CDexel_Segment> segs_;
};

typedef std::shared_ptr<CDexel> PTR_Dexel;

extern "C" void ExecuteGPUDexelization(
    // 接收参数
    int numWidth, int numHeight, 
    int axis, double interval, 
    double min_x, double min_y, double min_z, 
    float* h_vertices, int numVertices,   // <---- 【新增】：加入这个通行证验证参数
    int* h_indices, int numTriangles, 
    // 穿出空数组
    float* out_t_starts, float* out_t_ends, char* out_isValids);

