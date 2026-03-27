/****************************************************************************
** Meta object code from reading C++ file 'CFormSetHandle.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../CFormSetHandle.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CFormSetHandle.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CFormSetHandle_t {
    uint offsetsAndSizes[8];
    char stringdata0[43];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_CFormSetHandle_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_CFormSetHandle_t qt_meta_stringdata_CFormSetHandle = {
    {
QT_MOC_LITERAL(0, 14), // "CFormSetHandle"
QT_MOC_LITERAL(15, 11), // "slotSetDone"
QT_MOC_LITERAL(27, 0), // ""
QT_MOC_LITERAL(28, 14) // "slotInputModel"

    },
    "CFormSetHandle\0slotSetDone\0\0slotInputModel"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CFormSetHandle[] = {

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

void CFormSetHandle::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CFormSetHandle *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->slotSetDone(); break;
        case 1: _t->slotInputModel(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject CFormSetHandle::staticMetaObject = { {
    QMetaObject::SuperData::link<CFormInterfaceBase::staticMetaObject>(),
    qt_meta_stringdata_CFormSetHandle.offsetsAndSizes,
    qt_meta_data_CFormSetHandle,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_CFormSetHandle_t
, QtPrivate::TypeAndForceComplete<CFormSetHandle, std::true_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *CFormSetHandle::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CFormSetHandle::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CFormSetHandle.stringdata0))
        return static_cast<void*>(this);
    return CFormInterfaceBase::qt_metacast(_clname);
}

int CFormSetHandle::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = CFormInterfaceBase::qt_metacall(_c, _id, _a);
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
