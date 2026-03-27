#include "stdafx.h"
#include "defines_icon.h"
#include "command_concrete.h"
#include "repository_path_tool.h"
#include "CGCompensation.h"
#include "CStringTranslator.h"
#include "BufferSetting.h"

repository_path_tool::repository_path_tool()
{
	icon_string_ = TOOL_PATH_ICON;
	std::shared_ptr<command_path_tool> c = std::make_shared<command_path_tool>();
	set_command(c);
}

repository_path_tool::~repository_path_tool()
{

}

void repository_path_tool::setToolPath(const std::vector<PTR_GElement>& _pathElements)
{
	path_of_one_tool.clear();

	int num = _pathElements.size();
	for (int i = 0; i < num; i++)
	{
		path_of_one_tool.push_back(_pathElements.at(i));
	}
}

int  repository_path_tool::num()
{
	return path_of_one_tool.size();
}

PTR_GElement repository_path_tool::getElement(int _id)
{
	return path_of_one_tool.at(_id);
}

std::vector<PTR_GElement> repository_path_tool::getAllElement()
{
	
	return path_of_one_tool;
}

double repository_path_tool::getToolRadius()
{
	return radius_;
}

void repository_path_tool::compensateRadius()
{
	CGCompensation compensate_tool;

	compensate_tool.setVector(path_of_one_tool);
	path_after_radius_compensation = compensate_tool.calulate(radius_);
}

std::vector<GElement_Block> repository_path_tool::getAllElement_afterRadiusCompensation()
{
	compensateRadius();

	return path_after_radius_compensation;
}

void repository_path_tool::compensateLength()
{
	CGCompensation compensate_tool;

	compensate_tool.compensate_length(path_after_radius_compensation);
}

std::vector<GElement_Block> repository_path_tool::getAllElement_afterLengthCompensation()
{
	compensateLength();
	return path_after_radius_compensation;
}

void repository_path_tool::extract_path(std::vector<InfoPosMachineToolBlock>& _path_)
{
	CStringTranslator trans_tool;

	// 刀具半径补偿
	getAllElement_afterRadiusCompensation();

	// 刀具长度补偿不在这里做了，但在下面读取设置刀具长度补偿的值，刀具补偿
	//getAllElement_afterLengthCompensation();

	int num_all = path_after_radius_compensation.size();

	for (int i = 0; i < num_all; i++)
	{
		GElement_Block one_element_block = path_after_radius_compensation.at(i);

		int num = one_element_block.size();
		if (num != 0)
		{
			// 每个轨迹block也就是原来的一段G代码，由一个Element分解成有四个特性
			InfoPosMachineToolBlock one_path_block;
			// 特性1：G代码行号
			one_path_block.Gcode_id     = one_element_block.at(0)->LineId();
			// 特性2：G代码文本内容
			one_path_block.Gcode_line   = trans_tool.QString_To_stdString(one_element_block.at(0)->Sentence());
			// 特性3：刀具长度补偿的值
			int h_address = one_element_block.at(0)->Status().addressH;
			one_path_block.LenComp_val = BufferSetting::get_instance()->H_get(h_address);
			// 特性4：被离散插补出来的离散点
			for (int j = 0; j < num; j++)
			{
				one_element_block.at(j)->interpolate(one_path_block);
			}

			_path_.push_back(one_path_block);
		}
	}
}

//void repository_path_tool::extract_path(std::vector<InfoPosMachineTool>& _path_)
//{
//	getAllElement_afterRadiusCompensation();
//
//	int num = path_after_radius_compensation.size();
//
//	for (int i = 0; i< num; i++)
//	{
//		PTR_GElement one_element = path_after_radius_compensation.at(i);
//		one_element->interpolate(_path_);
//	}
//}