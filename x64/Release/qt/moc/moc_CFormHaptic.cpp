/****************************************************************************
** Meta object code from reading C++ file 'CFormHaptic.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../CFormHaptic.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CFormHaptic.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CFormHaptic_t {
    uint offsetsAndSizes[30];
    char stringdata0[279];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_CFormHaptic_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_CFormHaptic_t qt_meta_stringdata_CFormHaptic = {
    {
QT_MOC_LITERAL(0, 11), // "CFormHaptic"
QT_MOC_LITERAL(12, 17), // "slotConnectHaptic"
QT_MOC_LITERAL(30, 0), // ""
QT_MOC_LITERAL(31, 20), // "slotDisconnectHaptic"
QT_MOC_LITERAL(52, 14), // "slotOnTimerOut"
QT_MOC_LITERAL(67, 17), // "slotRadioKeepNone"
QT_MOC_LITERAL(85, 6), // "_state"
QT_MOC_LITERAL(92, 17), // "slotRadioKeepCone"
QT_MOC_LITERAL(110, 23), // "slotRadioKeepParaboloid"
QT_MOC_LITERAL(134, 20), // "slotCheckForceSencor"
QT_MOC_LITERAL(155, 22), // "slotCheckForceRobotEnd"
QT_MOC_LITERAL(178, 22), // "slotCheckForceObstacle"
QT_MOC_LITERAL(201, 27), // "slotCheckForceResistanceEnd"
QT_MOC_LITERAL(229, 28), // "slotCheckForceResistanceLink"
QT_MOC_LITERAL(258, 20) // "slotComboForceSelect"

    },
    "CFormHaptic\0slotConnectHaptic\0\0"
    "slotDisconnectHaptic\0slotOnTimerOut\0"
    "slotRadioKeepNone\0_state\0slotRadioKeepCone\0"
    "slotRadioKeepParaboloid\0slotCheckForceSencor\0"
    "slotCheckForceRobotEnd\0slotCheckForceObstacle\0"
    "slotCheckForceResistanceEnd\0"
    "slotCheckForceResistanceLink\0"
    "slotComboForceSelect"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CFormHaptic[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      12,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   86,    2, 0x0a,    1 /* Public */,
       3,    0,   87,    2, 0x0a,    2 /* Public */,
       4,    0,   88,    2, 0x0a,    3 /* Public */,
       5,    1,   89,    2, 0x0a,    4 /* Public */,
       7,    1,   92,    2, 0x0a,    6 /* Public */,
       8,    1,   95,    2, 0x0a,    8 /* Public */,
       9,    1,   98,    2, 0x0a,   10 /* Public */,
      10,    1,  101,    2, 0x0a,   12 /* Public */,
      11,    1,  104,    2, 0x0a,   14 /* Public */,
      12,    1,  107,    2, 0x0a,   16 /* Public */,
      13,    1,  110,    2, 0x0a,   18 /* Public */,
      14,    0,  113,    2, 0x0a,   20 /* Public */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    6,
    QMetaType::Void, QMetaType::Bool,    6,
    QMetaType::Void, QMetaType::Bool,    6,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void,

       0        // eod
};

void CFormHaptic::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CFormHaptic *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->slotConnectHaptic(); break;
        case 1: _t->slotDisconnectHaptic(); break;
        case 2: _t->slotOnTimerOut(); break;
        case 3: _t->slotRadioKeepNone((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->slotRadioKeepCone((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 5: _t->slotRadioKeepParaboloid((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 6: _t->slotCheckForceSencor((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 7: _t->slotCheckForceRobotEnd((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 8: _t->slotCheckForceObstacle((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 9: _t->slotCheckForceResistanceEnd((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 10: _t->slotCheckForceResistanceLink((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 11: _t->slotComboForceSelect(); break;
        default: ;
        }
    }
}

const QMetaObject CFormHaptic::staticMetaObject = { {
    QMetaObject::SuperData::link<CFormInterfaceBase::staticMetaObject>(),
    qt_meta_stringdata_CFormHaptic.offsetsAndSizes,
    qt_meta_data_CFormHaptic,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_CFormHaptic_t
, QtPrivate::TypeAndForceComplete<CFormHaptic, std::true_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *CFormHaptic::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CFormHaptic::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CFormHaptic.stringdata0))
        return static_cast<void*>(this);
    return CFormInterfaceBase::qt_metacast(_clname);
}

int CFormHaptic::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = CFormInterfaceBase::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 12;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
