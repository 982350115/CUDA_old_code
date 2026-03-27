/****************************************************************************
** Meta object code from reading C++ file 'CFormFrameSet.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../CFormFrameSet.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CFormFrameSet.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CFormFrameSet_t {
    uint offsetsAndSizes[18];
    char stringdata0[95];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_CFormFrameSet_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_CFormFrameSet_t qt_meta_stringdata_CFormFrameSet = {
    {
QT_MOC_LITERAL(0, 13), // "CFormFrameSet"
QT_MOC_LITERAL(14, 9), // "showEvent"
QT_MOC_LITERAL(24, 0), // ""
QT_MOC_LITERAL(25, 11), // "QShowEvent*"
QT_MOC_LITERAL(37, 5), // "event"
QT_MOC_LITERAL(43, 17), // "slot_comboxChange"
QT_MOC_LITERAL(61, 6), // "_index"
QT_MOC_LITERAL(68, 15), // "slot_finishEdit"
QT_MOC_LITERAL(84, 10) // "updateEdit"

    },
    "CFormFrameSet\0showEvent\0\0QShowEvent*\0"
    "event\0slot_comboxChange\0_index\0"
    "slot_finishEdit\0updateEdit"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CFormFrameSet[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   38,    2, 0x0a,    1 /* Public */,
       5,    1,   41,    2, 0x0a,    3 /* Public */,
       7,    0,   44,    2, 0x0a,    5 /* Public */,
       8,    0,   45,    2, 0x0a,    6 /* Public */,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void CFormFrameSet::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CFormFrameSet *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->showEvent((*reinterpret_cast< std::add_pointer_t<QShowEvent*>>(_a[1]))); break;
        case 1: _t->slot_comboxChange((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->slot_finishEdit(); break;
        case 3: _t->updateEdit(); break;
        default: ;
        }
    }
}

const QMetaObject CFormFrameSet::staticMetaObject = { {
    QMetaObject::SuperData::link<CFormInterfaceBase::staticMetaObject>(),
    qt_meta_stringdata_CFormFrameSet.offsetsAndSizes,
    qt_meta_data_CFormFrameSet,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_CFormFrameSet_t
, QtPrivate::TypeAndForceComplete<CFormFrameSet, std::true_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<QShowEvent *, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *CFormFrameSet::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CFormFrameSet::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CFormFrameSet.stringdata0))
        return static_cast<void*>(this);
    return CFormInterfaceBase::qt_metacast(_clname);
}

int CFormFrameSet::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = CFormInterfaceBase::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 4;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
