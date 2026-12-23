#ifndef NUMPAD_H
#define NUMPAD_H

#include <MStylableWidget>
#include <QList>
#include <QString>
#include <QStringList>
#include "emergencycallerexport.h"

class MGridLayoutPolicy;
class NumpadButton;

// sizeof 0x2c (operator new)
class EMERGENCYCALLER_EXPORT Numpad : public MStylableWidget
{
    Q_OBJECT

public:
    explicit Numpad(QGraphicsItem *parent = 0, QString buttonStyle = "celluiButton");
    virtual ~Numpad();

    void setLeftBottom(const QString &primary, const QString &secondary, const QString &style);
    void setRightBottom(const QString &primary, const QString &secondary, const QString &style);
    void retranslateLeftBottom(const QString &primary, const QString &secondary);
    void retranslateRightBottom(const QString &primary, const QString &secondary);
    NumpadButton *button(int index);    // celluid calls it

Q_SIGNALS:
    void numberClicked(QString number);
    void leftBottomClicked();
    void rightBottomClicked();

protected:
    virtual void retranslateUi();

private Q_SLOTS:
    void buttonClicked();

private:
    void retranslateButton(NumpadButton *button, const QString &primary, const QString &secondary);
    void updateExtraButton(int index, const QString &primary, const QString &secondary, const QString &style);
    QStringList buttonTexts();

    MGridLayoutPolicy *m_policy;                // 0x1c
    QList<NumpadButton *> m_buttons;            // 0x20
    QString m_buttonStyle;                      // 0x24

    M_STYLABLE_WIDGET(MWidgetStyle)
};

#endif
