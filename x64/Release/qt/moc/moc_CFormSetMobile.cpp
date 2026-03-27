/****************************************************************************
** Meta object code from reading C++ file 'CFormSetMobile.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "stdafx.h"
#include "../../../../CFormSetMobile.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CFormSetMobile.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CFormSetMobile_t {
    uint offsetsAndSizes[32];
    char stringdata0[175];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_CFormSetMobile_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_CFormSetMobile_t qt_meta_stringdata_CFormSetMobile = {
    {
QT_MOC_LITERAL(0, 14), // "CFormSetMobile"
QT_MOC_LITERAL(15, 13), // "slotAddFlange"
QT_MOC_LITERAL(29, 0), // ""
QT_MOC_LITERAL(30, 17), // "slotUploadPicture"
QT_MOC_LITERAL(48, 10), // "slotCheckX"
QT_MOC_LITERAL(59, 8), // "_ifCheck"
QT_MOC_LITERAL(68, 10), // "slotCheckY"
QT_MOC_LITERAL(79, 10), // "slotCheckZ"
QT_MOC_LITERAL(90, 11), // "slotCheckRX"
QT_MOC_LITERAL(102, 11), // "slotCheckRY"
QT_MOC_LITERAL(114, 11), // "slotCheckRZ"
QT_MOC_LITERAL(126, 14), // "slotInputModel"
QT_MOC_LITERAL(141, 13), // "slotEditColor"
QT_MOC_LITERAL(155, 3), // "row"
QT_MOC_LITERAL(159, 6), // "column"
QT_MOC_LITERAL(166, 8) // "slotSave"

    },
    "CFormSetMobile\0slotAddFlange\0\0"
    "slotUploadPicture\0slotCheckX\0_ifCheck\0"
    "slotCheckY\0slotCheckZ\0slotCheckRX\0"
    "slotCheckRY\0slotCheckRZ\0slotInputModel\0"
    "slotEditColor\0row\0column\0slotSave"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CFormSetMobile[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      11,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   80,    2, 0x0a,    1 /* Public */,
       3,    0,   81,    2, 0x0a,    2 /* Public */,
       4,    1,   82,    2, 0x0a,    3 /* Public */,
       6,    1,   85,    2, 0x0a,    5 /* Public */,
       7,    1,   88,    2, 0x0a,    7 /* Public */,
       8,    1,   91,    2, 0x0a,    9 /* Public */,
       9,    1,   94,    2, 0x0a,   11 /* Public */,
      10,    1,   97,    2, 0x0a,   13 /* Public */,
      11,    0,  100,    2, 0x0a,   15 /* Public */,
      12,    2,  101,    2, 0x0a,   16 /* Public */,
      15,    0,  106,    2, 0x0a,   19 /* Public */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    5,
    QMetaType::Void, QMetaType::Bool,    5,
    QMetaType::Void, QMetaType::Bool,    5,
    QMetaType::Void, QMetaType::Bool,    5,
    QMetaType::Void, QMetaType::Bool,    5,
    QMetaType::Void, QMetaType::Bool,    5,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,   13,   14,
    QMetaType::Void,

       0        // eod
};

void CFormSetMobile::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CFormSetMobile *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->slotAddFlange(); break;
        case 1: _t->slotUploadPicture(); break;
        case 2: _t->slotCheckX((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->slotCheckY((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->slotCheckZ((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 5: _t->slotCheckRX((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 6: _t->slotCheckRY((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 7: _t->slotCheckRZ((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 8: _t->slotInputModel(); break;
        case 9: _t->slotEditColor((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 10: _t->slotSave(); break;
        default: ;
        }
    }
}

const QMetaObject CFormSetMobile::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_CFormSetMobile.offsetsAndSizes,
    qt_meta_data_CFormSetMobile,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_CFormSetMobile_t
, QtPrivate::TypeAndForceComplete<CFormSetMobile, std::true_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<bool, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *CFormSetMobile::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CFormSetMobile::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CFormSetMobile.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int CFormSetMobile::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 11;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
