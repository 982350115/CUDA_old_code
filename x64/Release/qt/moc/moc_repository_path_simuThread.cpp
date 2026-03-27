/****************************************************************************
** Meta object code from reading C++ file 'repository_path_simuThread.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../repository_path_simuThread.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'repository_path_simuThread.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_repository_path_simuThread_t {
    uint offsetsAndSizes[24];
    char stringdata0[196];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_repository_path_simuThread_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_repository_path_simuThread_t qt_meta_stringdata_repository_path_simuThread = {
    {
QT_MOC_LITERAL(0, 26), // "repository_path_simuThread"
QT_MOC_LITERAL(27, 16), // "sendUpdateSignal"
QT_MOC_LITERAL(44, 0), // ""
QT_MOC_LITERAL(45, 24), // "sendInitializeDoneSignal"
QT_MOC_LITERAL(70, 19), // "sendDeleteVTKSignal"
QT_MOC_LITERAL(90, 12), // "vtkActor_ptr"
QT_MOC_LITERAL(103, 7), // "_signal"
QT_MOC_LITERAL(111, 16), // "sendAddVTKSignal"
QT_MOC_LITERAL(128, 13), // "slot_simuLine"
QT_MOC_LITERAL(142, 7), // "_lineID"
QT_MOC_LITERAL(150, 20), // "slotUpdateRenderDone"
QT_MOC_LITERAL(171, 24) // "slot_outputResult_points"

    },
    "repository_path_simuThread\0sendUpdateSignal\0"
    "\0sendInitializeDoneSignal\0sendDeleteVTKSignal\0"
    "vtkActor_ptr\0_signal\0sendAddVTKSignal\0"
    "slot_simuLine\0_lineID\0slotUpdateRenderDone\0"
    "slot_outputResult_points"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_repository_path_simuThread[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   56,    2, 0x06,    1 /* Public */,
       3,    0,   57,    2, 0x06,    2 /* Public */,
       4,    1,   58,    2, 0x06,    3 /* Public */,
       7,    1,   61,    2, 0x06,    5 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       8,    1,   64,    2, 0x0a,    7 /* Public */,
      10,    0,   67,    2, 0x0a,    9 /* Public */,
      11,    0,   68,    2, 0x0a,   10 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void, 0x80000000 | 5,    6,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    9,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void repository_path_simuThread::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<repository_path_simuThread *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->sendUpdateSignal(); break;
        case 1: _t->sendInitializeDoneSignal(); break;
        case 2: _t->sendDeleteVTKSignal((*reinterpret_cast< std::add_pointer_t<vtkActor_ptr>>(_a[1]))); break;
        case 3: _t->sendAddVTKSignal((*reinterpret_cast< std::add_pointer_t<vtkActor_ptr>>(_a[1]))); break;
        case 4: _t->slot_simuLine((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->slotUpdateRenderDone(); break;
        case 6: _t->slot_outputResult_points(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (repository_path_simuThread::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&repository_path_simuThread::sendUpdateSignal)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (repository_path_simuThread::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&repository_path_simuThread::sendInitializeDoneSignal)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (repository_path_simuThread::*)(vtkActor_ptr );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&repository_path_simuThread::sendDeleteVTKSignal)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (repository_path_simuThread::*)(vtkActor_ptr );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&repository_path_simuThread::sendAddVTKSignal)) {
                *result = 3;
                return;
            }
        }
    }
}

const QMetaObject repository_path_simuThread::staticMetaObject = { {
    QMetaObject::SuperData::link<repository_simu::staticMetaObject>(),
    qt_meta_stringdata_repository_path_simuThread.offsetsAndSizes,
    qt_meta_data_repository_path_simuThread,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_repository_path_simuThread_t
, QtPrivate::TypeAndForceComplete<repository_path_simuThread, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<vtkActor_ptr, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<vtkActor_ptr, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *repository_path_simuThread::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *repository_path_simuThread::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_repository_path_simuThread.stringdata0))
        return static_cast<void*>(this);
    return repository_simu::qt_metacast(_clname);
}

int repository_path_simuThread::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = repository_simu::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void repository_path_simuThread::sendUpdateSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void repository_path_simuThread::sendInitializeDoneSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void repository_path_simuThread::sendDeleteVTKSignal(vtkActor_ptr _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void repository_path_simuThread::sendAddVTKSignal(vtkActor_ptr _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
