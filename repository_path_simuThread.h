#pragma once

#include "defines_qt.h"
#include "CInfoCollision.h"
#include "repository_machineNode_S.h"
#include "repository_simu.h"
#include "repository_workpiece.h"


class repository_path_simuThread_Buffer
{
public:
	repository_path_simuThread_Buffer();
	~repository_path_simuThread_Buffer();

	static std::shared_ptr<repository_path_simuThread_Buffer> get_instance();
	static std::shared_ptr<repository_path_simuThread_Buffer> uniqueInstance;

	void importWorkpiece(std::string _path);
	void importWorkblank(std::string _path);
	CRobotMatrix get_frame_defPart_in_W();

	robot_module_ptr							m_workpiece;
	robot_module_ptr							m_workblank;
	std::shared_ptr<CTriDexel>					dexel_workpiece;
	std::shared_ptr<CFCLObject>					obj_blank;
	//测试
	void importTestblank(QString _path);
	PTR_repository_workpiece mp_testBlank;
};


class repository_path_simuThread  : public repository_simu
{
	Q_OBJECT

public:
	repository_path_simuThread(QObject *parent, std::vector<InfoPosMachineToolBlock_Tool>& _path);
	~repository_path_simuThread();

public:
	virtual void								run();
	virtual void								stop();
	virtual void								pause();
	virtual void								update();
	virtual std::vector<CInfoCollision>			collide();
	void								        begin();

private:
	void										updateTool(int _toolID);
	void                                        updateLine();

	QReadWriteLock*								m_lock;
	PTR_repository_machineNodeS					mp_tools_;
	std::vector<CInfoCollision>					m_collision_result;
	std::vector<InfoPosMachineToolBlock_Tool>	m_simu_path;
	std::shared_ptr<CTriDexel>					dexel_workpiece;
	//std::shared_ptr<CTriDexel>					dexel_tool;
	vtkActor_ptr                                blank_actor;

	int                                         cur_tool_id   = 0;
	int                                         path_tool_id  = 0;
	int                                         path_block_id = 0;
	int                                         path_point_id = 0;
	int                                         simu_timer_period = 2;

	int                                         m_lineID = -1;
	int                                         m_toolID = -1;
	InfoPosMachineToolBlock						m_line_block;
	int                                         block_counter = 0;
public slots:
	void                                        slot_simuLine(int _lineID);
	void                                        slotUpdateRenderDone();
	void                                        slot_outputResult_points();

signals:
	void										sendUpdateSignal();
	void										sendInitializeDoneSignal();
	void                                        sendDeleteVTKSignal(vtkActor_ptr _signal);
	void                                        sendAddVTKSignal(vtkActor_ptr _signal);
};

typedef std::shared_ptr<repository_path_simuThread> PTR_repository_path_simu;