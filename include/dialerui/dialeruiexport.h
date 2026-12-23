#ifndef DIALERUIEXPORT_H
#define DIALERUIEXPORT_H

#include <QtGlobal>

#if defined(BUILDING_LIBDIALERUI)
#  define DIALERUI_EXPORT Q_DECL_EXPORT
#else
#  define DIALERUI_EXPORT Q_DECL_IMPORT
#endif

#endif
