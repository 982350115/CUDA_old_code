#include "stdafx.h"
#include "CDelaunayTool_Average.h"

CDelaunayTool_Average::CDelaunayTool_Average()
{

}

CDelaunayTool_Average::~CDelaunayTool_Average()
{

}

void					   CDelaunayTool_Average::inputToolInfo(InfoTool& _toolSet, double _error)
{

}

CDelaunayMesh			   CDelaunayTool_Average::outputToolMesh(InfoPosMachineToolBlock& _input_path)
{
	CDelaunayMesh res_mesh;
	return res_mesh;
}

std::vector<CDelaunayMesh> CDelaunayTool_Average::outputToolMeshes(InfoPosMachineToolBlock& _input_path)
{
	std::vector<CDelaunayMesh> res_meshes;
	return res_meshes;
}