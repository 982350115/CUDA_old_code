/****************************************************************************
** Meta object code from reading C++ file 'repository_path.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../repository_path.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'repository_path.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_repository_path_t {
    uint offsetsAndSizes[10];
    char stringdata0[59];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_repository_path_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_repository_path_t qt_meta_stringdata_repository_path = {
    {
QT_MOC_LITERAL(0, 15), // "repository_path"
QT_MOC_LITERAL(16, 16), // "signal_simu_line"
QT_MOC_LITERAL(33, 0), // ""
QT_MOC_LITERAL(34, 7), // "_lineID"
QT_MOC_LITERAL(42, 16) // "single_simu_path"

    },
    "repository_path\0signal_simu_line\0\0"
    "_lineID\0single_simu_path"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_repository_path[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       2,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   26,    2, 0x06,    1 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       4,    1,   29,    2, 0x0a,    3 /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int,    3,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    3,

       0        // eod
};

void repository_path::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<repository_path *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->signal_simu_line((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->single_simu_path((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (repository_path::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&repository_path::signal_simu_line)) {
                *result = 0;
                return;
            }
        }
    }
}

const QMetaObject repository_path::staticMetaObject = { {
    QMetaObject::SuperData::link<repository::staticMetaObject>(),
    qt_meta_stringdata_repository_path.offsetsAndSizes,
    qt_meta_data_repository_path,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_repository_path_t
, QtPrivate::TypeAndForceComplete<repository_path, std::true_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>


>,
    nullptr
} };


const QMetaObject *repository_path::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *repository_path::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_repository_path.stringdata0))
        return static_cast<void*>(this);
    return repository::qt_metacast(_clname);
}

int repository_path::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

// SIGNAL 0
void repository_path::signal_simu_line(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
