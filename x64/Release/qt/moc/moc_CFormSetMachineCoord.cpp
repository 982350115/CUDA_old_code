/****************************************************************************
** Meta object code from reading C++ file 'CFormSetMachineCoord.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../CFormSetMachineCoord.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CFormSetMachineCoord.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CFormSetMachineCoord_t {
    uint offsetsAndSizes[12];
    char stringdata0[77];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_CFormSetMachineCoord_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_CFormSetMachineCoord_t qt_meta_stringdata_CFormSetMachineCoord = {
    {
QT_MOC_LITERAL(0, 20), // "CFormSetMachineCoord"
QT_MOC_LITERAL(21, 16), // "signal_sendValue"
QT_MOC_LITERAL(38, 0), // ""
QT_MOC_LITERAL(39, 15), // "CRobotParaEuler"
QT_MOC_LITERAL(55, 9), // "slot_Done"
QT_MOC_LITERAL(65, 11) // "slot_Cancel"

    },
    "CFormSetMachineCoord\0signal_sendValue\0"
    "\0CRobotParaEuler\0slot_Done\0slot_Cancel"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CFormSetMachineCoord[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   32,    2, 0x06,    1 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       4,    0,   35,    2, 0x0a,    3 /* Public */,
       5,    0,   36,    2, 0x0a,    4 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void CFormSetMachineCoord::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CFormSetMachineCoord *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->signal_sendValue((*reinterpret_cast< std::add_pointer_t<CRobotParaEuler>>(_a[1]))); break;
        case 1: _t->slot_Done(); break;
        case 2: _t->slot_Cancel(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CFormSetMachineCoord::*)(CRobotParaEuler );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CFormSetMachineCoord::signal_sendValue)) {
                *result = 0;
                return;
            }
        }
    }
}

const QMetaObject CFormSetMachineCoord::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CFormSetMachineCoord.offsetsAndSizes,
    qt_meta_data_CFormSetMachineCoord,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_CFormSetMachineCoord_t
, QtPrivate::TypeAndForceComplete<CFormSetMachineCoord, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<CRobotParaEuler, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *CFormSetMachineCoord::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CFormSetMachineCoord::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CFormSetMachineCoord.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int CFormSetMachineCoord::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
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

// SIGNAL 0
void CFormSetMachineCoord::signal_sendValue(CRobotParaEuler _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
