#ifndef INPUTWIDGET_H
#define INPUTWIDGET_H

#include <MStylableWidget>
#include <QKeyEvent>
#include <QPointer>
#include <QString>
#include <QTimer>
#include "emergencycallerexport.h"
#include "inputwidgetstyle.h"

class InputTextEdit;
class MApplicationPage;
class MButton;
class MLabel;
class MTextEdit;

// sizeof 0xa0 (operator new)
class EMERGENCYCALLER_EXPORT InputWidget : public MStylableWidget
{
    Q_OBJECT
    M_STYLABLE_WIDGET(InputWidgetStyle)

public:
    enum Mode {
        ModeReset = -1,     // leaves the warning mode, changes nothing else
        ModeNormal = 0,
        ModeWarning = 1,    // sticky until ModeReset
        ModeEmergency = 2   // the text is not masked
    };

    explicit InputWidget(QGraphicsItem *parent = 0, bool hideBackspace = false);
    virtual ~InputWidget();

    QString text() const;
    QString titleText() const;
    QString hintText() const;
    MTextEdit *editField() const;
    void setMaxLength(int length);
    bool isMaxLen();
    bool isEmpty();
    bool isValid(const QString &text);

    virtual bool eventFilter(QObject *watched, QEvent *event);

Q_SIGNALS:
    void maxLenReached();
    void textChanged(QString string);
    void tapped();

public Q_SLOTS:
    void setTitleText(const QString &text, int timeout = 0, bool clear = true, const QString &overrideOld = QString());
    void setHintText(const QString &text, int timeout = 0, bool clear = true, const QString &overrideOld = QString());
    void setText(const QString &text);
    void clear();
    void setFocus();
    void handleKeyEvent(const QKeyEvent &event);
    void insert(const QString &text);
    void setMode(Mode mode, bool maskOnly = false);

private Q_SLOTS:
    void titleTimeout();
    void hintTimeout();
    void backspacePressed();
    void backspaceReleased();
    void backspaceTimeout();
    void backspaceAction();
    void textChanged();
    void doMaxLenReached();
    void handleCursorPositionChanged();

private:
    QPointer<InputTextEdit> m_edit;             // 0x20
    QPointer<MButton> m_backspace;              // 0x24
    QTimer m_backspaceTimer;                    // 0x28
    QTimer m_backspaceLoop;                     // 0x40
    QPointer<MLabel> m_title;                   // 0x58
    QPointer<MLabel> m_hint;                    // 0x5c
    QTimer m_titleTimer;                        // 0x60
    QTimer m_hintTimer;                         // 0x78
    QString m_oldTitle;                         // 0x90
    QString m_oldHint;                          // 0x94
    MApplicationPage *m_page;                   // 0x98
    bool m_warning;                             // 0x9c
};

#endif
