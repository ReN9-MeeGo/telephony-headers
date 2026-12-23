#ifndef DIALERWIDGET_H
#define DIALERWIDGET_H

#include <MWidget>
#include "dialeruiexport.h"
#include "dialbutton.h"

class QKeyEvent;

namespace Dialer {

class DialerAccountSelector;
class DialerWidget_Private;

// sizeof 0x20: MWidget 0x1c + d pointer
class DIALERUI_EXPORT DialerWidget : public MWidget
{
    Q_OBJECT

public:
    // Enumerator names are guesses; call-history passes 0, DTMFDialog 1.
    enum Mode { DialerMode = 0, DtmfMode = 1 };

    explicit DialerWidget(Mode mode, DialerAccountSelector *accountSelector = 0,
                          QGraphicsItem *parent = 0);
    virtual ~DialerWidget();

    void resetState();
    void setText(const QString &text);
    QString text() const;
    void openVoicemailEditor();
    void setTonesEnabled(bool enabled);
    bool tonesEnabled();

public Q_SLOTS:
    void onSceneWindowDismissed();
    void onDTMFDialogDisappeared();
    void onPageBlocked();
    void onPageUnblocked();
    void onKeyEvent(const QKeyEvent &e);
    void onDeactivated();
    void dismissDialogs();

Q_SIGNALS:
    void callRequested(const QString &address);
    void dialButtonPressed(Dialer::DialButton button);
    void dialButtonReleased(Dialer::DialButton button);
    void requestSetProgressIndicatorVisible(bool visible);
    void closeButtonClicked();
    void deactivated();
    void requestLastCalledPhoneNumber();
    void requestAddOrMergeWithContact(const QString &number);

private:
    Q_DISABLE_COPY(DialerWidget)
    friend class DialerWidget_Private;
    DialerWidget_Private *d;
};

}

#endif
