#pragma once
#include "InfoTool.h"
#include "CDelaunayMesh.h"
#include "CCloud_Semicircle.h"
#include "CCloud_squareArray.h"

class CDelaunayToolInterface
{
public:
	CDelaunayToolInterface();
	~CDelaunayToolInterface();

public:
	virtual void					   inputToolInfo(InfoTool& _toolSet, double _error) = 0;
	//virtual CDelaunayMesh			   outputToolMesh(InfoPosMachineToolBlock& _input_path) = 0;
	virtual std::vector<CDelaunayMesh> outputToolMeshes(InfoPosMachineToolBlock& _input_path) = 0;



	CGeoVector3D					   getDirection(InfoPosMachineTool& _firPt, InfoPosMachineTool& _secPt);
	CRobotMatrix					   getMatrix_clp(InfoPosMachineTool& _thisPt, CGeoVector3D& _thisVt);
	CRobotMatrix					   getMatrix_clp(InfoGArc _info);

protected:
	std::vector<CDelaunayMesh>		   createArcWithLargeRadius(InfoPosMachineToolBlock& _input_path);
	std::vector<CDelaunayMesh> 		   createArcsWithSmallRadius(InfoPosMachineToolBlock& _input_path, double _error);
	virtual CDelaunayMesh			   createSubArcWithLargeRadius(InfoPosMachineToolBlock& _input_path, int start_id, int end_id) = 0;

public:
	double							   tool_radius;
	double							   tool_length;
	double							   tool_angle;
	double							   tool_angle_radius;									//刀尖处的圆角半径
	double							   m_error;

	CCloud_Semicircle				   base_circle;											// 基本形状得到位于1、4象限的半圆弧
	CGeoPoint3D						   front_up_left;
	CGeoPoint3D						   front_up_right;
	CGeoPoint3D						   front_down_left;
	CGeoPoint3D						   front_down_right;
	std::vector<CGeoPoint3D>           half_sectional_frame;                                // 半个截面形状 
	std::vector<CGeoPoint3D>           sectional_frame;										// 截面形状 
	CGeoVector3D                       dirX_lastOrder;                                      // 记录上次X方向,在垂直下刀时使用上一个X方向作为垂直下刀的X方向

	CDelaunayMesh					   init_back_mesh;                                      // 刀具的后半
	CDelaunayMesh					   init_front_mesh;										// 刀具的前半：加工与工件接触那半
	CDelaunayMesh					   init_mesh;                                           // 整个刀具
};

