#pragma once

#define FCL_EXPORT
#include <fcl/fcl.h>
#include <fcl/math/bv/AABB.h>

#include "CRobotMatrix.h"

class CGeoPoint3D;

class CDelaunayMesh
{
public:
	CDelaunayMesh();
	CDelaunayMesh(std::vector<fcl::Vector3d>& vertices, std::vector<fcl::Triangle>& indices);
	~CDelaunayMesh(){}

public:
	void						 clearAll();
	void						 pushBack_point(CGeoPoint3D& point);
	void						 pushBack_point(double a, double b, double c);
	void						 pushBack_index(int a, int b, int c);
	void						 pushBack_point(std::vector<fcl::Vector3d>& _vertexes);
	void                         pushBack_index(std::vector<fcl::Triangle>& _indexes);
	void						 addMesh(CDelaunayMesh& _aNewMesh);
	int							 number_vertex();
	bool                         if_null();

	CDelaunayMesh				 transform(CRobotMatrix _m);
	CDelaunayMesh				 mirror(double A, double B, double C, double D);

	void                         reset_MinMax_points();
	void                         set_MinMax_point(double _x, double _y, double _z);
	void                         set_MinMax_points();
	CGeoPoint3D					 get_min_point() { return AABB_min_pt; }
	CGeoPoint3D					 get_max_point() { return AABB_max_pt; }

	std::vector<fcl::Vector3d>&  get_all_vertexes();
	std::vector<fcl::Triangle>&  get_all_indexes();

	void                         output_stl_file();
	void                         input_stl_file();

private:

	std::vector<fcl::Vector3d>   vertices;
	std::vector<fcl::Triangle>   indices;

	CGeoPoint3D					 AABB_min_pt;
	CGeoPoint3D					 AABB_max_pt;

};

