/****************************************************************************
** Meta object code from reading C++ file 'repository_machineTool.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../repository_machineTool.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'repository_machineTool.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_repository_machineTool_t {
    uint offsetsAndSizes[28];
    char stringdata0[225];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_repository_machineTool_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_repository_machineTool_t qt_meta_stringdata_repository_machineTool = {
    {
QT_MOC_LITERAL(0, 22), // "repository_machineTool"
QT_MOC_LITERAL(23, 17), // "signal_updataTree"
QT_MOC_LITERAL(41, 0), // ""
QT_MOC_LITERAL(42, 16), // "sendUpdateSignal"
QT_MOC_LITERAL(59, 15), // "sendStartSignal"
QT_MOC_LITERAL(75, 17), // "simulate_inThread"
QT_MOC_LITERAL(93, 14), // "slotOnTimerOut"
QT_MOC_LITERAL(108, 18), // "slotToolChangeDone"
QT_MOC_LITERAL(127, 22), // "stop_simulate_inThread"
QT_MOC_LITERAL(150, 19), // "slotSetMachineCoord"
QT_MOC_LITERAL(170, 15), // "CRobotParaEuler"
QT_MOC_LITERAL(186, 6), // "_euler"
QT_MOC_LITERAL(193, 22), // "slot_simulate_onePoint"
QT_MOC_LITERAL(216, 8) // "_line_id"

    },
    "repository_machineTool\0signal_updataTree\0"
    "\0sendUpdateSignal\0sendStartSignal\0"
    "simulate_inThread\0slotOnTimerOut\0"
    "slotToolChangeDone\0stop_simulate_inThread\0"
    "slotSetMachineCoord\0CRobotParaEuler\0"
    "_euler\0slot_simulate_onePoint\0_line_id"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_repository_machineTool[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   68,    2, 0x06,    1 /* Public */,
       3,    0,   69,    2, 0x06,    2 /* Public */,
       4,    0,   70,    2, 0x06,    3 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       5,    0,   71,    2, 0x0a,    4 /* Public */,
       6,    0,   72,    2, 0x0a,    5 /* Public */,
       7,    0,   73,    2, 0x0a,    6 /* Public */,
       8,    0,   74,    2, 0x0a,    7 /* Public */,
       9,    1,   75,    2, 0x0a,    8 /* Public */,
      12,    1,   78,    2, 0x0a,   10 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 10,   11,
    QMetaType::Void, QMetaType::Int,   13,

       0        // eod
};

void repository_machineTool::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<repository_machineTool *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->signal_updataTree(); break;
        case 1: _t->sendUpdateSignal(); break;
        case 2: _t->sendStartSignal(); break;
        case 3: _t->simulate_inThread(); break;
        case 4: _t->slotOnTimerOut(); break;
        case 5: _t->slotToolChangeDone(); break;
        case 6: _t->stop_simulate_inThread(); break;
        case 7: _t->slotSetMachineCoord((*reinterpret_cast< std::add_pointer_t<CRobotParaEuler>>(_a[1]))); break;
        case 8: _t->slot_simulate_onePoint((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (repository_machineTool::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&repository_machineTool::signal_updataTree)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (repository_machineTool::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&repository_machineTool::sendUpdateSignal)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (repository_machineTool::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&repository_machineTool::sendStartSignal)) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject repository_machineTool::staticMetaObject = { {
    QMetaObject::SuperData::link<repository::staticMetaObject>(),
    qt_meta_stringdata_repository_machineTool.offsetsAndSizes,
    qt_meta_data_repository_machineTool,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_repository_machineTool_t
, QtPrivate::TypeAndForceComplete<repository_machineTool, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<CRobotParaEuler, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>


>,
    nullptr
} };


const QMetaObject *repository_machineTool::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *repository_machineTool::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_repository_machineTool.stringdata0))
        return static_cast<void*>(this);
    return repository::qt_metacast(_clname);
}

int repository_machineTool::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = repository::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void repository_machineTool::signal_updataTree()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void repository_machineTool::sendUpdateSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void repository_machineTool::sendStartSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
