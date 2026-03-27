#include "stdafx.h"
#include "defines_icon.h"
#include "repository_path.h"
#include "CGElement.h"
#include "CGCodeParse.h"
#include "repository_path_tool.h"
#include "CStringTranslator.h"
#include "CAMToolsQiPlugin.h"
#include "repository_paths.h"
#include "command_concrete.h"
#include "repository_tools.h"
#include "repository_workpiece.h"
#include "repository_machineTool.h"
#include "repository_machineNode_W.h"
#include "BufferSetting.h"
#include "BufferFile.h"

repository_path::repository_path()
{
	icon_string_ = TOOL_PATH_ICON;
	std::shared_ptr<command_path> c = std::make_shared<command_path>();
	set_command(c);

	//simu_timer_ptr = std::make_shared<QTimer>();
}

repository_path::~repository_path()
{
	//simu_path_ptr->stop();
	//simu_path_ptr->quit();
}

void repository_path::import_file(QString _filePath)
{
	GCodeFile.clear();

	CGCodeParse parseTool;
	CStringTranslator trans_tool;

	QFile file(_filePath);
	int linenum = 1;

	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		qDebug() << "Can't open the file!";
	}

	std::vector<PTR_GElement> res_elemList_all;
	CGStatus     last_state;

	std::vector<PTR_GElement> elements_in_one_block;
	PTR_GElement element_;
	while (!file.atEnd())
	{
		QByteArray line = file.readLine();
		QString line_str = line;

		if (parseTool.if_effective_sentence(line_str))
		{
			// 存入原始G代码
			InfoGCodes one_order;
			one_order.Gcode_ID = linenum;
			one_order.Gcode_line = line_str;
			GCodeFile.push_back(one_order);

			// 根据G代码形成图元
			QString	line_str1     = parseTool.trans_unstandard_to_standard(line_str);
			elements_in_one_block = parseTool.parseSentence2(linenum, line_str1);

			int num_get = elements_in_one_block.size();
			for (int i = 0; i < num_get; i++)
			{
				element_ = elements_in_one_block.at(i);

				if (res_elemList_all.size() != 0 && last_state.toolID != element_->Status().toolID)
				{
					PTR_repository_path_tool r = std::make_shared<repository_path_tool>();
					add_component(r);
					// 设置轨迹点
					r->setToolPath(res_elemList_all);
					// 设置轨迹刀具号
					r->setToolID(last_state.toolID);
					// 设置轨迹名字
					std::string _name;
					if (last_state.toolID == -1)
						_name = "CutIn";
					else
						_name = "T" + std::to_string(last_state.toolID);
					r->set_name(_name);
					// 清空轨迹等待下一段
					res_elemList_all.clear();
				}

				res_elemList_all.push_back(element_);
				last_state = element_->Status();
			}

		}

		linenum++;
	}

	if (res_elemList_all.size() != 0 )
	{
		PTR_repository_path_tool r = std::make_shared<repository_path_tool>();
		add_component(r);
		// 设置轨迹点
		r->setToolPath(res_elemList_all);
		// 设置轨迹刀具号
		r->setToolID(last_state.toolID);
		// 设置轨迹名字
		std::string _name;
		if (last_state.toolID == -1)
			_name = "CutIn";
		else
			_name = "T" + std::to_string(last_state.toolID);
		r->set_name(_name);
		// 清空轨迹等待下一段
		res_elemList_all.clear();
	}

	CAMToolsQiPlugin::camtools_plugin_ptr_->setTreeViewModel();
	BufferFile::get_instance()->setGCodes(GCodeFile);
	BufferFile::get_instance()->NotifyObservers();

	interpolate_path();
}

void repository_path::interpolate_path()
{
	path_after_interpolate.clear();
	// 搜集所有的加工轨迹
	// 以刀具为名称的加工轨迹个数
	int num_pathTool = this->num_components();
	// 循环搜集轨迹
	for (int i = 0; i < num_pathTool; i++)
	{
		// 获取一条刀具轨迹
		PTR_repository_path_tool path_tool = std::static_pointer_cast<repository_path_tool>(component_n(i));
		// 每个机床加工轨迹单元InfoPosMachineToolBlock_Tool，都包含：刀具号+轨迹序列
		InfoPosMachineToolBlock_Tool one_tool_path;
		// 将读入轨迹的刀具号传递给加工轨迹
		one_tool_path.tool_id = path_tool->getToolID();
		// 将原有Element分解成的
		path_tool->extract_path(one_tool_path.one_tool_trace);
		// 放入轨迹队列
		path_after_interpolate.push_back(one_tool_path);
	}


	repository_paths* pp = dynamic_cast<repository_paths*>(this->get_parent());
	int num_subpath =  pp->num_components();
	for (int i = 0; i < num_subpath; i++)
	{
		if (&(*pp->component_n(i)) != this)
		{
			std::static_pointer_cast<repository_path>(pp->component_n(i))->reset_name();
		}
	}

	// 轨迹传送给工件进行显示：需要
	singleton<repository_machineNode_W>::get_instance()->fix_path(path_after_interpolate);

	// 轨迹传送给机床进行仿真准备:需要工件相对于自己坐标系的轨迹
	singleton<repository_machineTool>::get_instance()->set_simulate_path(path_after_interpolate);
}

//std::vector<InfoPosMachineToolBlock_Tool> repository_path::path_Tansform()
//{
//	//path_after_trans.clear();
//	//path_after_trans = path_after_interpolate;
//
//	CRobotMatrix trans_m;
//	CRobotMatrix G_m = singleton<BufferSetting>::get_instance()->get_G54_Frame();
//	CRobotMatrix R_m = singleton<BufferSetting>::get_instance()->get_Ref_Frame();
//
//	int num_path = path_after_interpolate.size();
//	for (int k = 0; k < num_path; k++)
//	{
//		InfoPosMachineToolBlock_Tool one_toolPath = path_after_interpolate.at(k);
//
//		int num_block = one_toolPath.one_tool_trace.size();
//		for (int i = 0; i < num_block; i++)
//		{
//			InfoPosMachineToolBlock a_block = one_toolPath.one_tool_trace.at(i);
//
//			int num = a_block.one_block.size();
//			for (int j = 0; j < num; j++)
//			{
//				InfoPosMachineTool onePt = a_block.one_block.at(j);
//				
//				switch (onePt.G_frame_id)
//				{
//				case 1:
//					G_m = singleton<BufferSetting>::get_instance()->get_G54_Frame();
//					break;
//				case 2:
//					G_m = singleton<BufferSetting>::get_instance()->get_G55_Frame();
//					break;
//				case 3:
//					G_m = singleton<BufferSetting>::get_instance()->get_G56_Frame();
//					break;
//				case 4:
//					G_m = singleton<BufferSetting>::get_instance()->get_G57_Frame();
//					break;
//				case 5:
//					G_m = singleton<BufferSetting>::get_instance()->get_G58_Frame();
//					break;
//				case 6:
//					G_m = singleton<BufferSetting>::get_instance()->get_G59_Frame();
//					break;
//				default:
//					break;
//				}
//				
//				if (onePt.G_frame_id == 0)
//				{
//					trans_m = G_m.get_inverse_matrix() * R_m;
//					path_after_interpolate.at(k).one_tool_trace.at(i).one_block.at(j).transPos(G_m);
//				}
//
//
//				//if (onePt.G_frame_id != 0)
//				//{
//				//	path_after_interpolate.at(k).one_tool_trace.at(i).one_block.at(j).transPos(G_m);
//				//}
//				//else if (onePt.G_frame_id == 0)
//				//{
//				//	path_after_interpolate.at(k).one_tool_trace.at(i).one_block.at(j).transPos(R_m);
//				//}
//
//			}
//		}
//	}
//
//	//return path_after_trans;
//	return path_after_interpolate;
//}

void repository_path::set_actived_name()
{
	std::string	name_ = get_name();

	std::string	add_name = "/(已激活-待运行)";

	set_name(name_+ add_name);
}

void repository_path::reset_name()
{
	std::string	name_ = get_name();

	char cDelims = '/';
	std::vector<std::string> res;
	std::stringstream ss;
	ss << name_;
	std::string t;
	while (getline(ss, t, cDelims))
		res.push_back(t);

	if (res.size() != 0)
	{
		set_name(res[0]);
	}
	
}

void repository_path::inactive_simu_path()
{
	if (simu_path_ptr != nullptr && simu_path_ptr->isRunning())
		simu_path_ptr->stop();

	if (simu_path_ptr != nullptr)
	{
		disconnect(&(*simu_path_ptr), SIGNAL(sendUpdateSignal()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdateRender()));
		disconnect(&(*simu_path_ptr), SIGNAL(sendDeleteVTKSignal(vtkActor_ptr)), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdateRender()));
		disconnect(this, SIGNAL(signal_simu_line(int)), &(*simu_path_ptr), SLOT(updateLine(int)));
	}

	reset_name();
}

void repository_path::active_simu_path()
{
	//// 多线程仿真相关
	simu_path_ptr = std::make_shared<repository_path_simuThread>(nullptr, path_after_interpolate);
	connect(&(*simu_path_ptr), SIGNAL(sendUpdateSignal()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdateRender()));
	connect(CAMToolsQiPlugin::camtools_plugin_ptr_, SIGNAL(sendUpdateDoneSignal()), &(*simu_path_ptr), SLOT(slotUpdateRenderDone()));
	connect(&(*simu_path_ptr), SIGNAL(sendDeleteVTKSignal(vtkActor_ptr)), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotDeleteRender(vtkActor_ptr)));
	connect(&(*simu_path_ptr), SIGNAL(sendAddVTKSignal(vtkActor_ptr)), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotAddRender(vtkActor_ptr)));
	connect(this, SIGNAL(signal_simu_line(int)), &(*simu_path_ptr), SLOT(slot_simuLine(int)));
	simu_path_ptr->start();

	set_actived_name();

	//// 仿真相关
	//connect(&(*simu_timer_ptr), SIGNAL(timeout()), this, SLOT(slotOnTimerOut()));
	//simu_timer_ptr->start(simu_timer_period);
	//connect(&(*simu_timer_ptr), SIGNAL(sendUpdateSignal()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdateRender()));
	//mp_tools_ = std::make_shared<repository_machineNode_S>();
}

void repository_path::start_simu_path()
{
	simu_path_ptr->begin();
}

void repository_path::stop_simu_path()
{
	simu_path_ptr->pause();
}

void repository_path::single_simu_path(int _lineID)
{
	emit signal_simu_line(_lineID);
}

std::vector<InfoPosMachineToolBlock_Tool> repository_path::get_path_after_interpolate()
{
	return path_after_interpolate;
}

//void repository_path::slotOnTimerOut()
//{
//	if (m_if_update)
//	{
//		// 更新模型与actor
//		updateSimu();
//
//		//if (m_if_do_collide)
//		//{
//		//	m_collision_result.clear();
//		//	m_collision_result = collide();
//		//}
//		
//
//		// 实施更新
//		emit sendUpdateSignal();
//	}
//	
//}
//
//void repository_path::updateSimu()
//{
//	CInfoCollisions res_cols;
//
//	if (path_tool_id < path_after_interpolate.size())
//	{
//		InfoPosMachineToolBlock_Tool current_path = path_after_interpolate.at(path_tool_id);
//
//		if (current_path.tool_id != cur_tool_id)
//		{
//			updateTool(current_path.tool_id);
//			cur_tool_id = current_path.tool_id;
//		}
//
//		int a = current_path.number();
//		if (path_block_id < current_path.number())
//		{
//			InfoPosMachineToolBlock current_block = current_path.one_tool_trace.at(path_block_id);
//
//			int b = current_block.number();
//			if (path_point_id < current_block.number() && cur_tool_id > 0)
//			{
//				InfoPosMachineTool current_point = current_block.get_point_by_id(path_point_id);
//				// 更新计算
//				mp_tools_->set_Move_by_clp(current_point);
//
//				// 实施更新
//				//emit sendUpdateSignal();
//				path_point_id++;
//			}
//			else // 如果点的数量达到极限，就进行下一个block
//			{
//				path_point_id = 0;
//				path_block_id++;
//			}
//		}
//		else// 如果block的数量达到极限，就进行下一个toolPath
//		{
//			path_tool_id++;
//			path_block_id = 0;
//			path_point_id = 0;
//		}
//	}
//	else
//	{
//		// 停止仿真计数回零
//		m_if_update = false;
//		path_tool_id = 0;
//		path_block_id = 0;
//		path_point_id = 0;
//		cur_tool_id = 0;
//		//simu_timer_ptr->stop();
//		unloadTool();
//	}
//}
//
//void repository_path::updateTool(int _toolID)
//{
//	if (_toolID > 0)
//	{
//		// 停止更新
//		set_if_update(false);
//
//		// 根据名称到道具库中查找刀具信息             
//		InfoSetting tool_info = singleton<repository_tools>::get_instance()->get_tool_info(_toolID);
//
//		// 根据刀具信息进行刀具自动加载
//		mp_tools_->update_tool_sys_raw(tool_info);
//		emit sendUpdateSignal();
//
//		// 恢复更新
//		set_if_update(true);
//	}
//}
//
//void repository_path::unloadTool()
//{
//	// 停止更新
//	set_if_update(false);
//
//	// 根据刀具信息进行刀具自动加载
//	mp_tools_->unload_tool_sys_raw();
//	emit sendUpdateSignal();
//
//	// 恢复更新
//	set_if_update(true);
//}
//
//void repository_path::set_if_update(bool _if)
//{
//	m_if_update = _if;
//}

//void repository_path::slotInitializeDone()
//{
//
//}