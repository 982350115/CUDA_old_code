/****************************************************************************
** Meta object code from reading C++ file 'CFormDemonMachineTool.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../CFormDemonMachineTool.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CFormDemonMachineTool.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CFormDemonMachineTool_t {
    uint offsetsAndSizes[20];
    char stringdata0[137];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_CFormDemonMachineTool_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_CFormDemonMachineTool_t qt_meta_stringdata_CFormDemonMachineTool = {
    {
QT_MOC_LITERAL(0, 21), // "CFormDemonMachineTool"
QT_MOC_LITERAL(22, 15), // "slotSliderMoveX"
QT_MOC_LITERAL(38, 0), // ""
QT_MOC_LITERAL(39, 4), // "_val"
QT_MOC_LITERAL(44, 15), // "slotSliderMoveY"
QT_MOC_LITERAL(60, 15), // "slotSliderMoveZ"
QT_MOC_LITERAL(76, 15), // "slotSliderMoveA"
QT_MOC_LITERAL(92, 15), // "slotSliderMoveB"
QT_MOC_LITERAL(108, 15), // "slotSliderMoveC"
QT_MOC_LITERAL(124, 12) // "slotMoveBack"

    },
    "CFormDemonMachineTool\0slotSliderMoveX\0"
    "\0_val\0slotSliderMoveY\0slotSliderMoveZ\0"
    "slotSliderMoveA\0slotSliderMoveB\0"
    "slotSliderMoveC\0slotMoveBack"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CFormDemonMachineTool[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   56,    2, 0x0a,    1 /* Public */,
       4,    1,   59,    2, 0x0a,    3 /* Public */,
       5,    1,   62,    2, 0x0a,    5 /* Public */,
       6,    1,   65,    2, 0x0a,    7 /* Public */,
       7,    1,   68,    2, 0x0a,    9 /* Public */,
       8,    1,   71,    2, 0x0a,   11 /* Public */,
       9,    0,   74,    2, 0x0a,   13 /* Public */,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void,

       0        // eod
};

void CFormDemonMachineTool::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CFormDemonMachineTool *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->slotSliderMoveX((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->slotSliderMoveY((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->slotSliderMoveZ((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 3: _t->slotSliderMoveA((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 4: _t->slotSliderMoveB((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->slotSliderMoveC((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->slotMoveBack(); break;
        default: ;
        }
    }
}

const QMetaObject CFormDemonMachineTool::staticMetaObject = { {
    QMetaObject::SuperData::link<CFormInterfaceBase::staticMetaObject>(),
    qt_meta_stringdata_CFormDemonMachineTool.offsetsAndSizes,
    qt_meta_data_CFormDemonMachineTool,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_CFormDemonMachineTool_t
, QtPrivate::TypeAndForceComplete<CFormDemonMachineTool, std::true_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *CFormDemonMachineTool::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CFormDemonMachineTool::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CFormDemonMachineTool.stringdata0))
        return static_cast<void*>(this);
    return CFormInterfaceBase::qt_metacast(_clname);
}

int CFormDemonMachineTool::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = CFormInterfaceBase::qt_metacall(_c, _id, _a);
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
QT_WARNING_POP
QT_END_MOC_NAMESPACE
