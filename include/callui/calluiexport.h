#ifndef CALLUIEXPORT_H
#define CALLUIEXPORT_H

#include <QtGlobal>

#if defined(BUILDING_LIBCALLUI)
#  define CALLUI_EXPORT Q_DECL_EXPORT
#else
#  define CALLUI_EXPORT Q_DECL_IMPORT
#endif

#endif
