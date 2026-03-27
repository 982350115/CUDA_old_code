/****************************************************************************
** Meta object code from reading C++ file 'repository_robot.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../repository_robot.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'repository_robot.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_repository_robot_t {
    uint offsetsAndSizes[8];
    char stringdata0[52];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_repository_robot_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_repository_robot_t qt_meta_stringdata_repository_robot = {
    {
QT_MOC_LITERAL(0, 16), // "repository_robot"
QT_MOC_LITERAL(17, 18), // "slotInitializeDone"
QT_MOC_LITERAL(36, 0), // ""
QT_MOC_LITERAL(37, 14) // "slotOnTimerOut"

    },
    "repository_robot\0slotInitializeDone\0"
    "\0slotOnTimerOut"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_repository_robot[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       2,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   26,    2, 0x0a,    1 /* Public */,
       3,    0,   27,    2, 0x0a,    2 /* Public */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void repository_robot::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<repository_robot *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->slotInitializeDone(); break;
        case 1: _t->slotOnTimerOut(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject repository_robot::staticMetaObject = { {
    QMetaObject::SuperData::link<repository::staticMetaObject>(),
    qt_meta_stringdata_repository_robot.offsetsAndSizes,
    qt_meta_data_repository_robot,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_repository_robot_t
, QtPrivate::TypeAndForceComplete<repository_robot, std::true_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *repository_robot::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *repository_robot::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_repository_robot.stringdata0))
        return static_cast<void*>(this);
    return repository::qt_metacast(_clname);
}

int repository_robot::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = repository::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 2)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 2;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
