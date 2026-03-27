#include "stdafx.h"
#include "CDelaunayMesh.h"
#include "CGeoPoint3D.h"
#include <omp.h>

CDelaunayMesh::CDelaunayMesh()
{
	clearAll();
}

CDelaunayMesh::CDelaunayMesh(std::vector<fcl::Vector3d>& vertices, std::vector<fcl::Triangle>& indices)
{
	this->vertices = vertices;
	this->indices = indices;

	set_MinMax_points();

	////遍历顶点,只存位置
	//int num_pts = vertices.size();
	//for (unsigned int i = 0; i < num_pts; i++) {

	//	fcl::Vector3d vector;
	//	vector << vertices.at(i).x(), vertices.at(i).y(), vertices.at(i).z();

	//	if (i == 0)
	//	{
	//		AABB_min_pt.SetCoord(vector.x(), vector.y(), vector.z());
	//		AABB_max_pt.SetCoord(vector.x(), vector.y(), vector.z());
	//	}
	//	else
	//	{
	//		if (vector.x() > AABB_max_pt.xCoord())
	//		{
	//			AABB_max_pt.SetX(vector.x());
	//		}
	//		if (vector.y() > AABB_max_pt.yCoord())
	//		{
	//			AABB_max_pt.SetY(vector.y());
	//		}
	//		if (vector.z() > AABB_max_pt.zCoord())
	//		{
	//			AABB_max_pt.SetZ(vector.z());
	//		}
	//		if (vector.x() < AABB_min_pt.xCoord())
	//		{
	//			AABB_min_pt.SetX(vector.x());
	//		}
	//		if (vector.y() < AABB_min_pt.yCoord())
	//		{
	//			AABB_min_pt.SetY(vector.y());
	//		}
	//		if (vector.z() < AABB_min_pt.zCoord())
	//		{
	//			AABB_min_pt.SetZ(vector.z());
	//		}
	//	}
	//}

}

void CDelaunayMesh::clearAll()
{
	vertices.clear();
	indices.clear();
	AABB_min_pt.SetCoord(DBL_MAX, DBL_MAX, DBL_MAX);
	AABB_max_pt.SetCoord(DBL_MIN, DBL_MIN, DBL_MIN);
}

void CDelaunayMesh::pushBack_point(CGeoPoint3D& point)
{
	fcl::Vector3d vector;
	vector << point.xCoord(), point.yCoord(), point.zCoord();
	vertices.push_back(vector);

	set_MinMax_point(point.xCoord(), point.yCoord(), point.zCoord());
}

void CDelaunayMesh::pushBack_point(double a, double b, double c)
{
	fcl::Vector3d vector;
	vector << a, b, c;
	vertices.push_back(vector);

	set_MinMax_point(a, b, c);
}

void CDelaunayMesh::pushBack_index(int a, int b, int c)
{
	fcl::Triangle fcl_fs;
	fcl_fs[0] = a;
	fcl_fs[1] = b;
	fcl_fs[2] = c;
	indices.push_back(fcl_fs);
}

void CDelaunayMesh::pushBack_point(std::vector<fcl::Vector3d>& _vertexes)
{
	vertices.resize(_vertexes.size()); // 确保有足够空间
	copy(_vertexes.begin(), _vertexes.end(), vertices.begin());

	set_MinMax_points();
}

void CDelaunayMesh::pushBack_index(std::vector<fcl::Triangle>& _indexes)
{
	indices.resize(_indexes.size()); // 确保有足够空间
	copy(_indexes.begin(), _indexes.end(), indices.begin());
}

int  CDelaunayMesh::number_vertex()
{
	return vertices.size();
}

bool CDelaunayMesh::if_null()
{
	int num = vertices.size();
	if (num > 0)
	{
		return false;
	} 
	else
	{
		return true;
	}
}

CDelaunayMesh CDelaunayMesh::transform(CRobotMatrix _m)
{
	CDelaunayMesh res_mesh;

	res_mesh.pushBack_index(indices);

	int num_pts = vertices.size();
	for (int i = 0; i < num_pts; i++)
	{
		fcl::Vector3d ve = vertices.at(i);
		CGeoPoint3D pa(ve.x(), ve.y(), ve.z());
		CGeoPoint3D pb = _m * pa;

		res_mesh.pushBack_point(pb);
	}

	res_mesh.reset_MinMax_points();
	res_mesh.set_MinMax_points();

	return res_mesh;
}

CDelaunayMesh CDelaunayMesh::mirror(double A, double B, double C, double D)
{
	std::vector<fcl::Vector3d>  new_vertices;

	int num = vertices.size();
	for (int i = 0; i < num; i++)
	{
		double x0 = vertices.at(i).x();
		double y0 = vertices.at(i).y();
		double z0 = vertices.at(i).z();

		double x_ = ((B * B + C * C - A * A) * x0 - 2 * A * B * y0 - 2 * A * C * z0 - 2 * A * D) / (A * A + B * B + C * C);
		double y_ = ((A * A - B * B + C * C) * y0 - 2 * A * B * x0 - 2 * B * C * z0 - 2 * B * D) / (A * A + B * B + C * C);
		double z_ = ((A * A + B * B - C * C) * z0 - 2 * A * C * x0 - 2 * B * C * y0 - 2 * C * D) / (A * A + B * B + C * C);

		fcl::Vector3d mirror_p;
		mirror_p << x_, y_, z_;

		new_vertices.push_back(mirror_p);
	}
	CDelaunayMesh res_mesh(new_vertices, indices);

	return res_mesh;
}

void CDelaunayMesh::addMesh(CDelaunayMesh& _aNewMesh)
{
	std::vector<fcl::Vector3d> another_vertexes = _aNewMesh.get_all_vertexes();
	std::vector<fcl::Triangle> another_indexes  = _aNewMesh.get_all_indexes();

	int base_num = vertices.size();

	int vertex_num = another_vertexes.size();
	int index_num  = another_indexes.size();

	for (int i = 0; i < vertex_num; i++)
	{
		vertices.push_back(another_vertexes.at(i));
	}

//#pragma omp parallel for
	for (int i = 0; i < index_num; i++)
	{
		fcl::Triangle ang = another_indexes.at(i);
		fcl::Triangle ang2;
		ang2.set(ang[0] + base_num, ang[1] + base_num, ang[2] + base_num);
		indices.push_back(ang2);
	}

	set_MinMax_points();
}

std::vector<fcl::Vector3d>& CDelaunayMesh::get_all_vertexes()
{
	return vertices;
}

std::vector<fcl::Triangle>& CDelaunayMesh::get_all_indexes()
{
	return indices;
}

void CDelaunayMesh::reset_MinMax_points()
{
	AABB_min_pt.SetCoord(DBL_MAX, DBL_MAX, DBL_MAX);
	AABB_max_pt.SetCoord(DBL_MIN, DBL_MIN, DBL_MIN);
}

void CDelaunayMesh::set_MinMax_point(double _x, double _y, double _z)
{
	if (_x > AABB_max_pt.xCoord())
	{
		AABB_max_pt.SetX(_x);
	}
	if (_y > AABB_max_pt.yCoord())
	{
		AABB_max_pt.SetY(_y);
	}
	if (_z > AABB_max_pt.zCoord())
	{
		AABB_max_pt.SetZ(_z);
	}
	if (_x < AABB_min_pt.xCoord())
	{
		AABB_min_pt.SetX(_x);
	}
	if (_y < AABB_min_pt.yCoord())
	{
		AABB_min_pt.SetY(_y);
	}
	if (_z < AABB_min_pt.zCoord())
	{
		AABB_min_pt.SetZ(_z);
	}
}

void CDelaunayMesh::set_MinMax_points()
{
	//遍历顶点,只存位置
	int num_pts = vertices.size();
	for (unsigned int i = 0; i < num_pts; i++) {

		fcl::Vector3d vector;
		vector << vertices.at(i).x(), vertices.at(i).y(), vertices.at(i).z();

		if (i == 0)
		{
			AABB_min_pt.SetCoord(vector.x(), vector.y(), vector.z());
			AABB_max_pt.SetCoord(vector.x(), vector.y(), vector.z());
		}
		else
		{
			if (vector.x() > AABB_max_pt.xCoord())
			{
				AABB_max_pt.SetX(vector.x());
			}
			if (vector.y() > AABB_max_pt.yCoord())
			{
				AABB_max_pt.SetY(vector.y());
			}
			if (vector.z() > AABB_max_pt.zCoord())
			{
				AABB_max_pt.SetZ(vector.z());
			}
			if (vector.x() < AABB_min_pt.xCoord())
			{
				AABB_min_pt.SetX(vector.x());
			}
			if (vector.y() < AABB_min_pt.yCoord())
			{
				AABB_min_pt.SetY(vector.y());
			}
			if (vector.z() < AABB_min_pt.zCoord())
			{
				AABB_min_pt.SetZ(vector.z());
			}
		}
	}
}

void CDelaunayMesh::output_stl_file()
{
	//QStringList str_stl;

	QFile p("cartool.stl");
	if (p.open(QFile::WriteOnly | QIODevice::Text)) {
		QTextStream s(&p);

		int num_vertex = vertices.size();
		int num_indes = indices.size();

		QString line = "OFF";
		s << line << "\n";

		line = QString::number(num_vertex) + " " + QString::number(num_indes) + " " + "0";
		s << line << "\n";
		
		for (int i = 0; i < num_vertex; i++) {
			line = QString::number(vertices.at(i).x(), 'f', 3) + " " + QString::number(vertices.at(i).y(), 'f', 3) + " " + QString::number(vertices.at(i).z(), 'f', 3);
			s << line << "\n";
		}

		for (int i = 0; i < num_indes; i++) {
			line = QString::number(3) + " " + QString::number(indices.at(i)[0]) + " " + QString::number(indices.at(i)[1]) + " " + QString::number(indices.at(i)[2]);
			s << line << "\n";
		}

		//p.close();
	}

}

void CDelaunayMesh::input_stl_file()
{
	vertices.clear();
	indices.clear();

	int num_p = 0;
	int num_f = 0;

	QFile file("car.stl");
	if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {

		QTextStream in(&file);
		int counter = 0;
		//一直读，每次读取一行，直到最后一行。
		while (!in.atEnd()) {
			QString str;
			//从文件中读取一个字符串
			str = in.readLine();

			counter++;

			if (counter == 2)
			{
				QStringList ab = str.split(" ");
				QString a = ab[0];
				QString b = ab[1];

				num_p = a.toInt();
				num_f = b.toInt();
			}

			if (counter > 2 && counter < num_p + 3)
			{
				QStringList abc = str.split(" ");
				QString a = abc[0];
				QString b = abc[1];
				QString c = abc[2];

				pushBack_point(a.toDouble(), b.toDouble(), c.toDouble());
			}

			if (counter > num_p + 2 && counter < num_p + num_f + 3)
			{
				QStringList abcd = str.split(" ");

				QString a = abcd[0];
				QString b = abcd[1];
				QString c = abcd[2];
				QString d = abcd[3];

				pushBack_index(b.toInt(), c.toInt(), d.toInt());
			}
		}

	}


}