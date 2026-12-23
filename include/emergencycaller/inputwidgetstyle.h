#ifndef INPUTWIDGETSTYLE_H
#define INPUTWIDGETSTYLE_H

#include <mwidgetstyle.h>

class InputWidgetStyle : public MWidgetStyle
{
    Q_OBJECT
    M_STYLE(InputWidgetStyle)
};

class InputWidgetStyleContainer : public MWidgetStyleContainer
{
    M_STYLE_CONTAINER(InputWidgetStyle)
    M_STYLE_MODE(Warning)
    M_STYLE_MODE(Emergency)
};

#endif
