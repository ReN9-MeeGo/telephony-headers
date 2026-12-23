#ifndef DTMFDIALOG_H
#define DTMFDIALOG_H

#include <MDialog>
#include <QEvent>
#include "dialeruiexport.h"
#include "dialbutton.h"

namespace Dialer {

class DTMFDialog_Private;

// sizeof 0x20: MDialog 0x1c + d pointer
class DIALERUI_EXPORT DTMFDialog : public MDialog
{
    Q_OBJECT

public:
    DTMFDialog();
    virtual ~DTMFDialog();

    void setText(const QString &text);
    QString text() const;

public Q_SLOTS:
    void onKeyEvent(QEvent::Type type, quint32 nativeScanCode);
    void activate();
    void deactivate();

Q_SIGNALS:
    void dialButtonPressed(Dialer::DialButton button);
    void dialButtonReleased(Dialer::DialButton button);
    void deactivated();

private:
    Q_DISABLE_COPY(DTMFDialog)
    friend class DTMFDialog_Private;
    DTMFDialog_Private *d;
};

}

#endif
