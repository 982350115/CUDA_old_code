#include "stdafx.h"
#include "repository_path_simuThread.h"
#include "repository_tools.h"
#include "BufferSetting.h"
#include "CStringTranslator.h"
//#include "CGAL_model_STL.h" //CGAL临时移除

std::mutex path_mutex;
std::shared_ptr<repository_path_simuThread_Buffer> repository_path_simuThread_Buffer::uniqueInstance;
std::mutex simuThread_Buffer_mutex;

repository_path_simuThread::repository_path_simuThread(QObject *parent, std::vector<InfoPosMachineToolBlock_Tool>& _path)
	: repository_simu(parent, _path)
{
	m_lock = new QReadWriteLock();

	m_if_simu = true;
	m_simu_path = _path;

	mp_tools_ = std::make_shared<repository_machineNode_S>();
	dexel_workpiece = std::make_shared<CTriDexel>();
	//dexel_tool = std::make_shared<CTriDexel>();
}

repository_path_simuThread::~repository_path_simuThread()
{
	//delete m_lock;
	m_if_simu = false;
}

//void repository_path_simuThread::run()
//{
//	set_if_simu(true);
//	set_if_update(false);
//
//	std::shared_ptr<CFCLObject> obj_blank = repository_path_simuThread_Buffer::get_instance()->m_workblank->getCollisionObject();
//	blank_actor = vtkActor::New();
//	blank_actor = dexel_workpiece->creatDexelModel(obj_blank);
//	emit sendAddVTKSignal(blank_actor);
//
//	while (m_if_simu)
//	{
//		if (m_if_update)
//		{
//			// 更新模型与actor
//			path_mutex.lock();
//
//			update();
//
//			//干涉检验
//			//if (m_if_do_collide)
//			//{
//			//	m_collision_result.clear();
//			//	m_collision_result = collide();
//			//}
//			
//			//构造刀具深度模型
//			if (cur_tool_id > 0)
//			{
//				std::shared_ptr<CTriDexel> dexel_tool = mp_tools_->create_tool_dexel();
//				dexel_workpiece->cutByAnotherTriDexel(dexel_tool);
//				//emit sendDeleteVTKSignal(blank_actor);
//				//blank_actor = dexel_workpiece->updateDexelActor();
//				//emit sendAddVTKSignal(blank_actor);
//
//				dexel_workpiece->updateDexelActor_byPolydate();
//			}
//
//			path_mutex.unlock();
//
//			m_if_update = false;
//			// 实施更新
//			emit sendUpdateSignal();
//		}
//		else if (m_lineID > 0)
//		{
//			// 更新模型与actor
//			path_mutex.lock();
//
//			updateLine();
//
//			path_mutex.unlock();
//
//			// 实施更新
//			emit sendUpdateSignal();
//		}
//		else
//		{
//			QThread::msleep(simu_timer_period);//阻塞延时5ms
//		}
//	}
//
//	path_mutex.lock();
//	mp_tools_->unload_tool_sys_raw();
//	path_mutex.unlock();
//	emit sendUpdateSignal();
//
//	slot_outputResult_points();
//}

void repository_path_simuThread::run()
{
	set_if_simu(true);
	set_if_update(false);

	std::shared_ptr<CFCLObject> obj_blank = repository_path_simuThread_Buffer::get_instance()->m_workblank->getCollisionObject();
	blank_actor = vtkActor::New();
	blank_actor = dexel_workpiece->creatDexelModel(obj_blank);
	emit sendAddVTKSignal(blank_actor);

	while (m_if_simu)
	{
		if (m_if_update)
		{
			// 更新模型与actor
			path_mutex.lock();

			update();

			//干涉检验
			//if (m_if_do_collide)
			//{
			//	m_collision_result.clear();
			//	m_collision_result = collide();
			//}

			path_mutex.unlock();

			m_if_update = false;
			// 实施更新
			emit sendUpdateSignal();
		}
		else if (m_lineID > 0)
		{
			// 更新模型与actor
			path_mutex.lock();

			updateLine();

			path_mutex.unlock();

			// 实施更新
			emit sendUpdateSignal();
		}
		else
		{
			QThread::msleep(simu_timer_period);//阻塞延时5ms
		}
	}

	path_mutex.lock();
	mp_tools_->unload_tool_sys_raw();
	path_mutex.unlock();
	emit sendUpdateSignal();

	slot_outputResult_points();
}

void repository_path_simuThread::begin()
{
	m_if_update = true;
}

void repository_path_simuThread::stop()
{
	m_if_simu = false;
}

void repository_path_simuThread::pause()
{
	m_if_update = false;
}

//void repository_path_simuThread::update()
//{
//	//QWriteLocker writeLocker(&(*m_lock));
//
//	CInfoCollisions res_cols;
//
//	if (path_tool_id < m_simu_path.size())
//	{
//		InfoPosMachineToolBlock_Tool current_path = m_simu_path.at(path_tool_id);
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
//
//				// 更新计算
//				mp_tools_->set_Move_by_clp(current_point);
//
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
//		m_if_simu = false;
//		path_tool_id = 0;
//		path_block_id = 0;
//		path_point_id = 0;
//		cur_tool_id = 0;
//	}
//}

void repository_path_simuThread::update()
{
	CInfoCollisions res_cols;

	if (path_tool_id < m_simu_path.size())
	{
		InfoPosMachineToolBlock_Tool current_path = m_simu_path.at(path_tool_id);

		if (current_path.tool_id != cur_tool_id)
		{
			//QMessageBox* msgBox = new QMessageBox(QMessageBox::Warning, "Info:", QString::number(current_path.tool_id));//参数 Icon icon, const QString &title, const QString &text,
			//msgBox->setModal(false);//设置为非模态
			//msgBox->setAttribute(Qt::WA_DeleteOnClose); //关掉消息框后删除指针
			//msgBox->show();

			updateTool(current_path.tool_id);
			cur_tool_id = current_path.tool_id;
		}

		int num_block = current_path.number();
		if (path_block_id < num_block)
		{
			InfoPosMachineToolBlock current_block = current_path.one_tool_trace.at(path_block_id);

			int num_pt = current_block.number();
			if (num_pt > 0 && cur_tool_id > 0)
			{
				// 更新计算
				// (1)工件加工模型更新
				if (current_block.if_all_in_machineCoord()/* && num_pt > 2*/)
				{
					//std::shared_ptr<CTriDexel> dexel_tool = mp_tools_->create_tool_dexel(current_block);
					//dexel_workpiece->cutByAnotherTriDexel(dexel_tool);
					std::vector<std::shared_ptr<CTriDexel>> dexel_tool = mp_tools_->create_tool_dexeles(current_block);
					int num_tools = dexel_tool.size();
					for (int i = 0; i < num_tools; i++)
					{
						dexel_workpiece->cutByAnotherTriDexel(dexel_tool.at(i));
					}

					dexel_workpiece->updateDexelActor_byPolydate();
				}

				// (2)刀具位置更新
				InfoPosMachineTool current_point = current_block.get_point_by_id(num_pt - 1);
				mp_tools_->set_Move_by_clp(current_point);
			}

			path_block_id++;

			//int b = current_block.number();
			//if (path_point_id < current_block.number() && cur_tool_id > 0)
			//{
			//	InfoPosMachineTool current_point = current_block.get_point_by_id(path_point_id);

			//	// 更新计算
			//	mp_tools_->set_Move_by_clp(current_point);

			//	path_point_id++;
			//}
			//else // 如果点的数量达到极限，就进行下一个block
			//{
			//	path_point_id = 0;
			//	path_block_id++;
			//}
		}
		else// 如果block的数量达到极限，就进行下一个toolPath
		{
			path_tool_id++;
			path_block_id = 0;
			path_point_id = 0;
		}
	}
	else
	{
		// 停止仿真计数回零
		m_if_simu = false;
		path_tool_id = 0;
		path_block_id = 0;
		path_point_id = 0;
		cur_tool_id = 0;
	}
}

std::vector<CInfoCollision> repository_path_simuThread::collide()
{
	std::vector<CInfoCollision> res_vec;

	return res_vec;
}

void repository_path_simuThread::updateTool(int _toolID)
{
	if (_toolID > 0)
	{
		// 停止更新
		bool pre_if = m_if_update;
		set_if_update(false);

		// 根据名称到道具库中查找刀具信息             
		InfoSetting tool_info = singleton<repository_tools>::get_instance()->get_tool_info(_toolID);

		// 根据刀具信息进行刀具自动加载
		mp_tools_->update_tool_sys_raw(tool_info);

		// 恢复更新
		set_if_update(pre_if);
	}
}

void repository_path_simuThread::slot_simuLine(int _lineID)
{
	if (!m_if_update)
	{
		int path_tool_counter = 0;

		// 仿真计算
		int path_size = m_simu_path.size();
		while (path_size != 0 && path_tool_counter < path_size) // 当有轨迹可仿真，并且仿真计数器也就是已经仿真的点数少于总点数时，也可以理解为还没仿真完整个轨迹时
		{
			InfoPosMachineToolBlock_Tool current_path = m_simu_path.at(path_tool_counter);

			if (_lineID > current_path.get_start_lineID() && _lineID < current_path.get_end_lineID())
			{
				m_line_block = current_path.get_block_by_id(_lineID);
				m_toolID = current_path.tool_id;
				break;
			}
			else
			{
				path_tool_counter++;
			}
		}

		m_lineID = _lineID;
	}

}

void repository_path_simuThread::updateLine()
{
	int point_size = m_line_block.one_block.size();

	if (m_toolID != cur_tool_id)
	{
		updateTool(m_toolID);
		cur_tool_id = m_toolID;
	}

	if (block_counter < point_size)
	{
		// 获取当前仿真点
		InfoPosMachineTool this_pt = m_line_block.one_block.at(block_counter);

		mp_tools_->set_Move_by_clp(this_pt);

		//// 碰撞测试
		//if (if_block_collide == false)
		//{
		//	mp_tools_->set_Move_by_clp(this_pt);
		//	//res_cols = collide_tool.collide_detect();
		//}

		//// 处理碰撞警告
		//if (res_cols.all_infos.size() != 0 && if_block_collide == false) //如果有碰撞信息，而且之前没有碰撞，就显示
		//{
		//	res_cols.G_id = m_line_block.Gcode_id;
		//	res_cols.Gcode_line = m_line_block.Gcode_line;

		//	BufferWarning::get_instance()->push_info(res_cols);
		//	res_cols.reset();
		//	if_block_collide = true; //这个模块已经有碰撞了
		//}

		//// 仿真更新
		//emit sendUpdateSignal();

		block_counter++;
	}
	else
	{
		m_lineID = -1;
		m_toolID = -1;
		block_counter = 0;
	}
}

void repository_path_simuThread::slotUpdateRenderDone()
{
	m_if_update = true;
}

void repository_path_simuThread::slot_outputResult_points()
{
	CStringTranslator strTool;

	std::vector<CGeoPoint3D> pts_out = dexel_workpiece->outputResult_PointCloud();
	int num = pts_out.size();

	std::ofstream outfile("resultPointCloud.txt"); // 创建ofstream对象，并打开文件

	if (!outfile.is_open()) { // 检查文件是否成功打开
		std::cerr << "无法打开文件" << std::endl;
	}

	CRobotMatrix G54;
	G54.SetRobotMatrix(244.14, -1195.59, 500, 0, 0, 0);

	for (int i = 0; i < num; i++)
	{
		CGeoPoint3D pts_ = G54 * pts_out.at(i);

		double x_ = pts_.xCoord();
		double y_ = pts_.yCoord();
		double z_ = pts_.zCoord();

		std::string str_x = strTool.Double_To_stdString(x_);
		std::string str_y = strTool.Double_To_stdString(y_);
		std::string str_z = strTool.Double_To_stdString(z_);

		outfile << str_x << " " << str_y << " " << str_z << std::endl; // 写入内容
	}

	outfile.close(); // 关闭文件

	// 生成点云树的分枝

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

repository_path_simuThread_Buffer::repository_path_simuThread_Buffer()
{
	m_workpiece = std::make_shared<robot_module>();
	m_workblank = std::make_shared<robot_module>();
	mp_testBlank = std::make_shared<repository_workpiece>();
	dexel_workpiece = std::make_shared<CTriDexel>();
}

repository_path_simuThread_Buffer::~repository_path_simuThread_Buffer()
{

}

std::shared_ptr<repository_path_simuThread_Buffer> repository_path_simuThread_Buffer::get_instance()
{
	// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
	// 直到当前线程执行sglt_mutex.unlock()
	if (!uniqueInstance.get())
	{
		simuThread_Buffer_mutex.lock();
		if (!uniqueInstance.get())
		{
			std::shared_ptr<repository_path_simuThread_Buffer> p(new repository_path_simuThread_Buffer);
			uniqueInstance = p;
		}
		// 解锁，以便让别的线程获得机会。
		simuThread_Buffer_mutex.unlock();
	}

	return uniqueInstance;
}

void repository_path_simuThread_Buffer::importWorkpiece(std::string _path)
{
	vtkRBG _color; _color.R = 1.0; _color.G = 0.0; _color.B = 0.0;
	m_workpiece->load_robot_module_imp(_path, _color);
	m_workpiece->set_current_matrix(get_frame_defPart_in_W());
}

void repository_path_simuThread_Buffer::importWorkblank(std::string _path)
{
	vtkRBG _color; _color.R = 0.0; _color.G = 1.0; _color.B = 0.0;
	m_workblank->load_robot_module_imp(_path, _color);

	//CRobotMatrix testM;
	//testM.SetRobotMatrix(-53.632, 61.642, 59.5, 0, 0, 0);
	//testM.SetRobotMatrix(-53.632, 68.358, 0, 180, 0, 0);
	//testM.SetRobotMatrix(0.0, 80, 24.5, 0, 0, 0);
	//testM.SetRobotMatrix(-50.0, 60, 14.6, 0, 0, 0);

	m_workblank->set_current_matrix(/*testM**/ get_frame_defPart_in_W());
}

CRobotMatrix repository_path_simuThread_Buffer::get_frame_defPart_in_W()
{
	CRobotMatrix T_def_in_M = singleton<BufferSetting>::get_instance()->get_default_Frame();
	return T_def_in_M;
}

void repository_path_simuThread_Buffer::importTestblank(QString _path)
{
	//vtkRBG _color; _color.R = 0.0; _color.G = 1.0; _color.B = 0.0;
	//m_workblank->load_robot_module_imp(_path, _color);

	//mp_testBlank->import_stl_model(_path);

	obj_blank = std::make_shared<CFCLObject>();
	obj_blank = m_workblank->getCollisionObject();

	CGeoPoint3D aaa = obj_blank->get_min_point();
	CGeoPoint3D bbb = obj_blank->get_max_point();

	vtkActor_ptr blank_actor = dexel_workpiece->creatDexelModel(obj_blank, 1.0);
}