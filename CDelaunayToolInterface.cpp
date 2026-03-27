#include "stdafx.h"
#include "CDelaunayToolInterface.h"

CDelaunayToolInterface::CDelaunayToolInterface()
{
	dirX_lastOrder.SetVector3D(1.0, 0.0, 0.0);
}

CDelaunayToolInterface::~CDelaunayToolInterface()
{

}

CGeoVector3D CDelaunayToolInterface::getDirection(InfoPosMachineTool& _firPt, InfoPosMachineTool& _secPt)
{
	CGeoPoint3D p_first(_firPt.info[0], _firPt.info[1], _firPt.info[2]);
	CGeoPoint3D p_second(_secPt.info[0], _secPt.info[1], _secPt.info[2]);
	CGeoVector3D res_x = p_second - p_first;
	res_x.Normalize();

	return res_x;
}

CRobotMatrix CDelaunayToolInterface::getMatrix_clp(InfoPosMachineTool& _thisPt, CGeoVector3D& _thisVt)
{
	CGeoVector3D v_z(_thisPt.info[3], _thisPt.info[4], _thisPt.info[5]);
	CGeoVector3D v_x = _thisVt;
	CGeoVector3D v_y = v_z.Cross(v_x);
	v_y.Normalize();
	v_x = v_y.Cross(v_z);
	CRobotMatrix _M;
	_M.SetRobotMatrixPos(_thisPt.info[0], _thisPt.info[1], _thisPt.info[2]);
	_M.SetRobotMatrixVecX(v_x.x(), v_x.y(), v_x.z());
	_M.SetRobotMatrixVecY(v_y.x(), v_y.y(), v_y.z());
	_M.SetRobotMatrixVecZ(v_z.x(), v_z.y(), v_z.z());

	return _M;
}

CRobotMatrix CDelaunayToolInterface::getMatrix_clp(InfoGArc _info)
{
	CRobotMatrix res;

	res.SetRobotMatrixPos(_info.p_center.p[0], _info.p_center.p[1], _info.p_center.p[2]);
	CGeoVector3D v_x(1, 0, 0);
	CGeoVector3D v_z(_info.p_end.v[0], _info.p_end.v[1], _info.p_end.v[2]);
	CGeoVector3D v_y = v_z.Cross(v_x);
	v_x = v_y.Cross(v_z);
	v_x.Normalize();

	res.SetRobotMatrixVecX(v_x.x(), v_x.y(), v_x.z());
	res.SetRobotMatrixVecY(v_y.x(), v_y.y(), v_y.z());
	res.SetRobotMatrixVecZ(v_z.x(), v_z.y(), v_z.z());

	return res;
}

std::vector<CDelaunayMesh> CDelaunayToolInterface::createArcWithLargeRadius(InfoPosMachineToolBlock& _input_path)
{
	std::vector<CDelaunayMesh> res_all;

	int path_num = _input_path.number();
	int mid_num = INT(path_num / 2);

	CDelaunayMesh first_mesh  = createSubArcWithLargeRadius(_input_path, 0, mid_num);
	CDelaunayMesh second_mesh = createSubArcWithLargeRadius(_input_path, mid_num, path_num - 1);
	res_all.push_back(first_mesh);
	res_all.push_back(second_mesh);

	return res_all;
}

std::vector<CDelaunayMesh> CDelaunayToolInterface::createArcsWithSmallRadius(InfoPosMachineToolBlock& _input_path, double _error)
{
	std::vector<CDelaunayMesh> res_meshes;

	int num = _input_path.one_block.size();
	for (int i = 0; i < num; i++)
	{
		// 五轴此处修改补充
		InfoPosMachineTool one_order = _input_path.one_block.at(i);
		CGeoVector3D thisV(one_order.info[0], one_order.info[1], one_order.info[2]);
		CRobotMatrix thisM;
		thisM.SetRobotMatrixPos(thisV.x(), thisV.y(), thisV.z());
		CDelaunayMesh thismesh = init_mesh;
		CDelaunayMesh thatmesh = thismesh.transform(thisM);
		res_meshes.push_back(thatmesh);
		//thatmesh.output_stl_file();
		dirX_lastOrder = thisM.GetRobotMatrixVecX(); // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
	}

	return res_meshes;
}