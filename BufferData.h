#pragma once
#include "Subject.h"

class BufferData : public SubjectRaw
{
public:
	BufferData(){}
	~BufferData(){}

	static std::shared_ptr<BufferData> get_instance();
	static std::shared_ptr<BufferData> uniqueInstance;

/// 点线面选择数据
public:
	void		 set_selected_point(CGeoPoint3D& _selePt);
	CGeoPoint3D  get_selected_point();
private:
	CGeoPoint3D  selected_point;
};

