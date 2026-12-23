#ifndef AVATARWIDGETMODEL_H
#define AVATARWIDGETMODEL_H

#include <QStringList>

// Only the static helper is declared; the real class derives from MImageWidgetModel.
class AvatarWidgetModel
{
public:
    static QStringList detailsRequired();
};

#endif
