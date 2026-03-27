#pragma once
#include "CDelaunayToolInterface.h"

class CDelaunayTool_Average :  public CDelaunayToolInterface
{
public:
	CDelaunayTool_Average();
	~CDelaunayTool_Average();

public:
	virtual void					   inputToolInfo(InfoTool& _toolSet, double _error);
	virtual CDelaunayMesh			   outputToolMesh(InfoPosMachineToolBlock& _input_path);
	virtual std::vector<CDelaunayMesh> outputToolMeshes(InfoPosMachineToolBlock& _input_path);
};

