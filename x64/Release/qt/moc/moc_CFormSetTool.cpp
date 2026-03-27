/****************************************************************************
** Meta object code from reading C++ file 'CFormSetTool.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../CFormSetTool.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CFormSetTool.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CFormSetTool_t {
    uint offsetsAndSizes[10];
    char stringdata0[57];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_CFormSetTool_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_CFormSetTool_t qt_meta_stringdata_CFormSetTool = {
    {
QT_MOC_LITERAL(0, 12), // "CFormSetTool"
QT_MOC_LITERAL(13, 16), // "slotOnBtToolFlat"
QT_MOC_LITERAL(30, 0), // ""
QT_MOC_LITERAL(31, 16), // "slotOnBtToolBall"
QT_MOC_LITERAL(48, 8) // "slotDone"

    },
    "CFormSetTool\0slotOnBtToolFlat\0\0"
    "slotOnBtToolBall\0slotDone"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CFormSetTool[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   32,    2, 0x0a,    1 /* Public */,
       3,    0,   33,    2, 0x0a,    2 /* Public */,
       4,    0,   34,    2, 0x0a,    3 /* Public */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void CFormSetTool::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CFormSetTool *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->slotOnBtToolFlat(); break;
        case 1: _t->slotOnBtToolBall(); break;
        case 2: _t->slotDone(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject CFormSetTool::staticMetaObject = { {
    QMetaObject::SuperData::link<CFormInterfaceBase::staticMetaObject>(),
    qt_meta_stringdata_CFormSetTool.offsetsAndSizes,
    qt_meta_data_CFormSetTool,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_CFormSetTool_t
, QtPrivate::TypeAndForceComplete<CFormSetTool, std::true_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *CFormSetTool::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CFormSetTool::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CFormSetTool.stringdata0))
        return static_cast<void*>(this);
    return CFormInterfaceBase::qt_metacast(_clname);
}

int CFormSetTool::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = CFormInterfaceBase::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 3;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
