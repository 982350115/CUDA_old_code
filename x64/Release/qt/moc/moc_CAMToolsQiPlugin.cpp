/****************************************************************************
** Meta object code from reading C++ file 'CAMToolsQiPlugin.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../CAMToolsQiPlugin.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/qplugin.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CAMToolsQiPlugin.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CAMToolsQiPlugin_t {
    uint offsetsAndSizes[156];
    char stringdata0[1253];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_CAMToolsQiPlugin_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_CAMToolsQiPlugin_t qt_meta_stringdata_CAMToolsQiPlugin = {
    {
QT_MOC_LITERAL(0, 16), // "CAMToolsQiPlugin"
QT_MOC_LITERAL(17, 15), // "sendStartSignal"
QT_MOC_LITERAL(33, 0), // ""
QT_MOC_LITERAL(34, 14), // "sendStopSignal"
QT_MOC_LITERAL(49, 20), // "sendUpdateDoneSignal"
QT_MOC_LITERAL(70, 16), // "slotUpdateRender"
QT_MOC_LITERAL(87, 13), // "slotAddRender"
QT_MOC_LITERAL(101, 12), // "vtkActor_ptr"
QT_MOC_LITERAL(114, 7), // "_vtkPtr"
QT_MOC_LITERAL(122, 16), // "slotDeleteRender"
QT_MOC_LITERAL(139, 11), // "slotFileSet"
QT_MOC_LITERAL(151, 15), // "slotInputMobile"
QT_MOC_LITERAL(167, 10), // "slotRename"
QT_MOC_LITERAL(178, 12), // "slotNewRobot"
QT_MOC_LITERAL(191, 17), // "slotNewRobot_back"
QT_MOC_LITERAL(209, 10), // "_robotName"
QT_MOC_LITERAL(220, 13), // "slotNewMobile"
QT_MOC_LITERAL(234, 18), // "slotNewMobile_back"
QT_MOC_LITERAL(253, 12), // "slotNewFrame"
QT_MOC_LITERAL(266, 21), // "slotNewFrameForFather"
QT_MOC_LITERAL(288, 13), // "slotNewCircum"
QT_MOC_LITERAL(302, 15), // "slotInputHaptic"
QT_MOC_LITERAL(318, 22), // "slotCollisionDetection"
QT_MOC_LITERAL(341, 16), // "slotImportCircum"
QT_MOC_LITERAL(358, 14), // "slotImportPart"
QT_MOC_LITERAL(373, 15), // "slotImportGCode"
QT_MOC_LITERAL(389, 10), // "slotDelete"
QT_MOC_LITERAL(400, 20), // "slotDeleteFromFather"
QT_MOC_LITERAL(421, 12), // "slotSetColor"
QT_MOC_LITERAL(434, 15), // "slotNewPartBase"
QT_MOC_LITERAL(450, 12), // "slotNewPartX"
QT_MOC_LITERAL(463, 12), // "slotNewPartY"
QT_MOC_LITERAL(476, 12), // "slotNewPartZ"
QT_MOC_LITERAL(489, 12), // "slotNewPartA"
QT_MOC_LITERAL(502, 12), // "slotNewPartB"
QT_MOC_LITERAL(515, 12), // "slotNewPartC"
QT_MOC_LITERAL(528, 12), // "slotNewPartS"
QT_MOC_LITERAL(541, 14), // "slotNewFixture"
QT_MOC_LITERAL(556, 16), // "slotActivateTool"
QT_MOC_LITERAL(573, 13), // "slotNewHandle"
QT_MOC_LITERAL(587, 15), // "slotNewHandle_e"
QT_MOC_LITERAL(603, 17), // "slotCreateFixture"
QT_MOC_LITERAL(621, 14), // "slotCreateTool"
QT_MOC_LITERAL(636, 15), // "slotNewTool_Occ"
QT_MOC_LITERAL(652, 11), // "slotNewTool"
QT_MOC_LITERAL(664, 16), // "slotNewTool_back"
QT_MOC_LITERAL(681, 12), // "slotNewTools"
QT_MOC_LITERAL(694, 18), // "slotDeleteAllTools"
QT_MOC_LITERAL(713, 14), // "slotRemoveTool"
QT_MOC_LITERAL(728, 16), // "slotRemoveHandle"
QT_MOC_LITERAL(745, 17), // "slotRemoveHandleE"
QT_MOC_LITERAL(763, 13), // "slotRemoveVTK"
QT_MOC_LITERAL(777, 7), // "_signal"
QT_MOC_LITERAL(785, 19), // "slotNewWorkpieceRaw"
QT_MOC_LITERAL(805, 16), // "slotNewWorkpiece"
QT_MOC_LITERAL(822, 21), // "slotNewWorkpiece_back"
QT_MOC_LITERAL(844, 11), // "slotNewPath"
QT_MOC_LITERAL(856, 17), // "slotNewPointCloud"
QT_MOC_LITERAL(874, 14), // "slotActivePath"
QT_MOC_LITERAL(889, 16), // "slotInactivePath"
QT_MOC_LITERAL(906, 13), // "slotStartPath"
QT_MOC_LITERAL(920, 12), // "slotStopPath"
QT_MOC_LITERAL(933, 23), // "slotImportPathWorkpiece"
QT_MOC_LITERAL(957, 23), // "slotImportPathWorkblank"
QT_MOC_LITERAL(981, 14), // "slotPathShow2D"
QT_MOC_LITERAL(996, 14), // "slotPathShow3D"
QT_MOC_LITERAL(1011, 20), // "slotPathShow3D_total"
QT_MOC_LITERAL(1032, 21), // "slotPathShow3D_total2"
QT_MOC_LITERAL(1054, 18), // "slotDoMachineGCode"
QT_MOC_LITERAL(1073, 21), // "slotPauseMachineGCode"
QT_MOC_LITERAL(1095, 20), // "slotStopMachineGCode"
QT_MOC_LITERAL(1116, 17), // "slotOutputProject"
QT_MOC_LITERAL(1134, 16), // "slotInputProject"
QT_MOC_LITERAL(1151, 20), // "slotSetCoordRelation"
QT_MOC_LITERAL(1172, 14), // "slotUpdataTree"
QT_MOC_LITERAL(1187, 28), // "slotComparePointcloudAndMesh"
QT_MOC_LITERAL(1216, 22), // "slotPointCloudDelaunay"
QT_MOC_LITERAL(1239, 13) // "slotTranslate"

    },
    "CAMToolsQiPlugin\0sendStartSignal\0\0"
    "sendStopSignal\0sendUpdateDoneSignal\0"
    "slotUpdateRender\0slotAddRender\0"
    "vtkActor_ptr\0_vtkPtr\0slotDeleteRender\0"
    "slotFileSet\0slotInputMobile\0slotRename\0"
    "slotNewRobot\0slotNewRobot_back\0"
    "_robotName\0slotNewMobile\0slotNewMobile_back\0"
    "slotNewFrame\0slotNewFrameForFather\0"
    "slotNewCircum\0slotInputHaptic\0"
    "slotCollisionDetection\0slotImportCircum\0"
    "slotImportPart\0slotImportGCode\0"
    "slotDelete\0slotDeleteFromFather\0"
    "slotSetColor\0slotNewPartBase\0slotNewPartX\0"
    "slotNewPartY\0slotNewPartZ\0slotNewPartA\0"
    "slotNewPartB\0slotNewPartC\0slotNewPartS\0"
    "slotNewFixture\0slotActivateTool\0"
    "slotNewHandle\0slotNewHandle_e\0"
    "slotCreateFixture\0slotCreateTool\0"
    "slotNewTool_Occ\0slotNewTool\0"
    "slotNewTool_back\0slotNewTools\0"
    "slotDeleteAllTools\0slotRemoveTool\0"
    "slotRemoveHandle\0slotRemoveHandleE\0"
    "slotRemoveVTK\0_signal\0slotNewWorkpieceRaw\0"
    "slotNewWorkpiece\0slotNewWorkpiece_back\0"
    "slotNewPath\0slotNewPointCloud\0"
    "slotActivePath\0slotInactivePath\0"
    "slotStartPath\0slotStopPath\0"
    "slotImportPathWorkpiece\0slotImportPathWorkblank\0"
    "slotPathShow2D\0slotPathShow3D\0"
    "slotPathShow3D_total\0slotPathShow3D_total2\0"
    "slotDoMachineGCode\0slotPauseMachineGCode\0"
    "slotStopMachineGCode\0slotOutputProject\0"
    "slotInputProject\0slotSetCoordRelation\0"
    "slotUpdataTree\0slotComparePointcloudAndMesh\0"
    "slotPointCloudDelaunay\0slotTranslate"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CAMToolsQiPlugin[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      72,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  446,    2, 0x06,    1 /* Public */,
       3,    0,  447,    2, 0x06,    2 /* Public */,
       4,    0,  448,    2, 0x06,    3 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       5,    0,  449,    2, 0x0a,    4 /* Public */,
       6,    1,  450,    2, 0x0a,    5 /* Public */,
       9,    1,  453,    2, 0x0a,    7 /* Public */,
      10,    0,  456,    2, 0x0a,    9 /* Public */,
      11,    0,  457,    2, 0x0a,   10 /* Public */,
      12,    0,  458,    2, 0x0a,   11 /* Public */,
      13,    0,  459,    2, 0x0a,   12 /* Public */,
      14,    1,  460,    2, 0x0a,   13 /* Public */,
      16,    0,  463,    2, 0x0a,   15 /* Public */,
      17,    1,  464,    2, 0x0a,   16 /* Public */,
      18,    0,  467,    2, 0x0a,   18 /* Public */,
      19,    0,  468,    2, 0x0a,   19 /* Public */,
      20,    0,  469,    2, 0x0a,   20 /* Public */,
      21,    0,  470,    2, 0x0a,   21 /* Public */,
      22,    0,  471,    2, 0x0a,   22 /* Public */,
      23,    0,  472,    2, 0x0a,   23 /* Public */,
      24,    0,  473,    2, 0x0a,   24 /* Public */,
      25,    0,  474,    2, 0x0a,   25 /* Public */,
      26,    0,  475,    2, 0x0a,   26 /* Public */,
      27,    0,  476,    2, 0x0a,   27 /* Public */,
      28,    0,  477,    2, 0x0a,   28 /* Public */,
      29,    0,  478,    2, 0x0a,   29 /* Public */,
      30,    0,  479,    2, 0x0a,   30 /* Public */,
      31,    0,  480,    2, 0x0a,   31 /* Public */,
      32,    0,  481,    2, 0x0a,   32 /* Public */,
      33,    0,  482,    2, 0x0a,   33 /* Public */,
      34,    0,  483,    2, 0x0a,   34 /* Public */,
      35,    0,  484,    2, 0x0a,   35 /* Public */,
      36,    0,  485,    2, 0x0a,   36 /* Public */,
      37,    0,  486,    2, 0x0a,   37 /* Public */,
      38,    0,  487,    2, 0x0a,   38 /* Public */,
      39,    0,  488,    2, 0x0a,   39 /* Public */,
      40,    0,  489,    2, 0x0a,   40 /* Public */,
      41,    0,  490,    2, 0x0a,   41 /* Public */,
      42,    0,  491,    2, 0x0a,   42 /* Public */,
      43,    0,  492,    2, 0x0a,   43 /* Public */,
      44,    0,  493,    2, 0x0a,   44 /* Public */,
      45,    1,  494,    2, 0x0a,   45 /* Public */,
      46,    0,  497,    2, 0x0a,   47 /* Public */,
      47,    0,  498,    2, 0x0a,   48 /* Public */,
      48,    0,  499,    2, 0x0a,   49 /* Public */,
      49,    0,  500,    2, 0x0a,   50 /* Public */,
      50,    0,  501,    2, 0x0a,   51 /* Public */,
      51,    1,  502,    2, 0x0a,   52 /* Public */,
      53,    0,  505,    2, 0x0a,   54 /* Public */,
      54,    0,  506,    2, 0x0a,   55 /* Public */,
      55,    1,  507,    2, 0x0a,   56 /* Public */,
      56,    0,  510,    2, 0x0a,   58 /* Public */,
      57,    0,  511,    2, 0x0a,   59 /* Public */,
      58,    0,  512,    2, 0x0a,   60 /* Public */,
      59,    0,  513,    2, 0x0a,   61 /* Public */,
      60,    0,  514,    2, 0x0a,   62 /* Public */,
      61,    0,  515,    2, 0x0a,   63 /* Public */,
      62,    0,  516,    2, 0x0a,   64 /* Public */,
      63,    0,  517,    2, 0x0a,   65 /* Public */,
      64,    0,  518,    2, 0x0a,   66 /* Public */,
      65,    0,  519,    2, 0x0a,   67 /* Public */,
      66,    0,  520,    2, 0x0a,   68 /* Public */,
      67,    0,  521,    2, 0x0a,   69 /* Public */,
      68,    0,  522,    2, 0x0a,   70 /* Public */,
      69,    0,  523,    2, 0x0a,   71 /* Public */,
      70,    0,  524,    2, 0x0a,   72 /* Public */,
      71,    0,  525,    2, 0x0a,   73 /* Public */,
      72,    0,  526,    2, 0x0a,   74 /* Public */,
      73,    0,  527,    2, 0x0a,   75 /* Public */,
      74,    0,  528,    2, 0x0a,   76 /* Public */,
      75,    0,  529,    2, 0x0a,   77 /* Public */,
      76,    0,  530,    2, 0x0a,   78 /* Public */,
      77,    0,  531,    2, 0x0a,   79 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 7,    8,
    QMetaType::Void, 0x80000000 | 7,    8,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   15,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   15,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   15,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 7,   52,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   15,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void CAMToolsQiPlugin::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CAMToolsQiPlugin *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->sendStartSignal(); break;
        case 1: _t->sendStopSignal(); break;
        case 2: _t->sendUpdateDoneSignal(); break;
        case 3: _t->slotUpdateRender(); break;
        case 4: _t->slotAddRender((*reinterpret_cast< std::add_pointer_t<vtkActor_ptr>>(_a[1]))); break;
        case 5: _t->slotDeleteRender((*reinterpret_cast< std::add_pointer_t<vtkActor_ptr>>(_a[1]))); break;
        case 6: _t->slotFileSet(); break;
        case 7: _t->slotInputMobile(); break;
        case 8: _t->slotRename(); break;
        case 9: _t->slotNewRobot(); break;
        case 10: _t->slotNewRobot_back((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 11: _t->slotNewMobile(); break;
        case 12: _t->slotNewMobile_back((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 13: _t->slotNewFrame(); break;
        case 14: _t->slotNewFrameForFather(); break;
        case 15: _t->slotNewCircum(); break;
        case 16: _t->slotInputHaptic(); break;
        case 17: _t->slotCollisionDetection(); break;
        case 18: _t->slotImportCircum(); break;
        case 19: _t->slotImportPart(); break;
        case 20: _t->slotImportGCode(); break;
        case 21: _t->slotDelete(); break;
        case 22: _t->slotDeleteFromFather(); break;
        case 23: _t->slotSetColor(); break;
        case 24: _t->slotNewPartBase(); break;
        case 25: _t->slotNewPartX(); break;
        case 26: _t->slotNewPartY(); break;
        case 27: _t->slotNewPartZ(); break;
        case 28: _t->slotNewPartA(); break;
        case 29: _t->slotNewPartB(); break;
        case 30: _t->slotNewPartC(); break;
        case 31: _t->slotNewPartS(); break;
        case 32: _t->slotNewFixture(); break;
        case 33: _t->slotActivateTool(); break;
        case 34: _t->slotNewHandle(); break;
        case 35: _t->slotNewHandle_e(); break;
        case 36: _t->slotCreateFixture(); break;
        case 37: _t->slotCreateTool(); break;
        case 38: _t->slotNewTool_Occ(); break;
        case 39: _t->slotNewTool(); break;
        case 40: _t->slotNewTool_back((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 41: _t->slotNewTools(); break;
        case 42: _t->slotDeleteAllTools(); break;
        case 43: _t->slotRemoveTool(); break;
        case 44: _t->slotRemoveHandle(); break;
        case 45: _t->slotRemoveHandleE(); break;
        case 46: _t->slotRemoveVTK((*reinterpret_cast< std::add_pointer_t<vtkActor_ptr>>(_a[1]))); break;
        case 47: _t->slotNewWorkpieceRaw(); break;
        case 48: _t->slotNewWorkpiece(); break;
        case 49: _t->slotNewWorkpiece_back((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 50: _t->slotNewPath(); break;
        case 51: _t->slotNewPointCloud(); break;
        case 52: _t->slotActivePath(); break;
        case 53: _t->slotInactivePath(); break;
        case 54: _t->slotStartPath(); break;
        case 55: _t->slotStopPath(); break;
        case 56: _t->slotImportPathWorkpiece(); break;
        case 57: _t->slotImportPathWorkblank(); break;
        case 58: _t->slotPathShow2D(); break;
        case 59: _t->slotPathShow3D(); break;
        case 60: _t->slotPathShow3D_total(); break;
        case 61: _t->slotPathShow3D_total2(); break;
        case 62: _t->slotDoMachineGCode(); break;
        case 63: _t->slotPauseMachineGCode(); break;
        case 64: _t->slotStopMachineGCode(); break;
        case 65: _t->slotOutputProject(); break;
        case 66: _t->slotInputProject(); break;
        case 67: _t->slotSetCoordRelation(); break;
        case 68: _t->slotUpdataTree(); break;
        case 69: _t->slotComparePointcloudAndMesh(); break;
        case 70: _t->slotPointCloudDelaunay(); break;
        case 71: _t->slotTranslate(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CAMToolsQiPlugin::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CAMToolsQiPlugin::sendStartSignal)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CAMToolsQiPlugin::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CAMToolsQiPlugin::sendStopSignal)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (CAMToolsQiPlugin::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CAMToolsQiPlugin::sendUpdateDoneSignal)) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject CAMToolsQiPlugin::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CAMToolsQiPlugin.offsetsAndSizes,
    qt_meta_data_CAMToolsQiPlugin,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_CAMToolsQiPlugin_t
, QtPrivate::TypeAndForceComplete<CAMToolsQiPlugin, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<vtkActor_ptr, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<vtkActor_ptr, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QString, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QString, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QString, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<vtkActor_ptr, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QString, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *CAMToolsQiPlugin::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CAMToolsQiPlugin::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CAMToolsQiPlugin.stringdata0))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "PluginInterface"))
        return static_cast< PluginInterface*>(this);
    if (!strcmp(_clname, "CAMTools.PluginInterface/0.1"))
        return static_cast< PluginInterface*>(this);
    return QObject::qt_metacast(_clname);
}

int CAMToolsQiPlugin::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 72)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 72;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 72)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 72;
    }
    return _id;
}

// SIGNAL 0
void CAMToolsQiPlugin::sendStartSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void CAMToolsQiPlugin::sendStopSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void CAMToolsQiPlugin::sendUpdateDoneSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

QT_PLUGIN_METADATA_SECTION
static constexpr unsigned char qt_pluginMetaData_CAMToolsQiPlugin[] = {
    'Q', 'T', 'M', 'E', 'T', 'A', 'D', 'A', 'T', 'A', ' ', '!',
    // metadata version, Qt version, architectural requirements
    0, QT_VERSION_MAJOR, QT_VERSION_MINOR, qPluginArchRequirements(),
    0xbf, 
    // "IID"
    0x02,  0x78,  0x1c,  'C',  'A',  'M',  'T',  'o', 
    'o',  'l',  's',  '.',  'P',  'l',  'u',  'g', 
    'i',  'n',  'I',  'n',  't',  'e',  'r',  'f', 
    'a',  'c',  'e',  '/',  '0',  '.',  '1', 
    // "className"
    0x03,  0x70,  'C',  'A',  'M',  'T',  'o',  'o', 
    'l',  's',  'Q',  'i',  'P',  'l',  'u',  'g', 
    'i',  'n', 
    // "MetaData"
    0x04,  0xa1,  0x64,  'k',  'e',  'y',  's',  0x81, 
    0x6f,  'c',  'a',  'm',  't',  'o',  'o',  'l', 
    's',  '_',  'p',  'l',  'u',  'g',  'i',  'n', 
    0xff, 
};
QT_MOC_EXPORT_PLUGIN(CAMToolsQiPlugin, CAMToolsQiPlugin)

QT_WARNING_POP
QT_END_MOC_NAMESPACE
