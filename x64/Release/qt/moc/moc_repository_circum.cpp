/****************************************************************************
** Meta object code from reading C++ file 'repository_circum.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../repository_circum.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'repository_circum.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_repository_circum_t {
    uint offsetsAndSizes[2];
    char stringdata0[18];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_repository_circum_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_repository_circum_t qt_meta_stringdata_repository_circum = {
    {
QT_MOC_LITERAL(0, 17) // "repository_circum"

    },
    "repository_circum"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_repository_circum[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

void repository_circum::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    (void)_o;
    (void)_id;
    (void)_c;
    (void)_a;
}

const QMetaObject repository_circum::staticMetaObject = { {
    QMetaObject::SuperData::link<repository::staticMetaObject>(),
    qt_meta_stringdata_repository_circum.offsetsAndSizes,
    qt_meta_data_repository_circum,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_repository_circum_t
, QtPrivate::TypeAndForceComplete<repository_circum, std::true_type>



>,
    nullptr
} };


const QMetaObject *repository_circum::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *repository_circum::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_repository_circum.stringdata0))
        return static_cast<void*>(this);
    return repository::qt_metacast(_clname);
}

int repository_circum::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = repository::qt_metacall(_c, _id, _a);
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
