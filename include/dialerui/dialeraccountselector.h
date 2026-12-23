#ifndef DIALERACCOUNTSELECTOR_H
#define DIALERACCOUNTSELECTOR_H

#include <QObject>
#include <QString>
#include "dialeruiexport.h"

namespace Dialer {

class DIALERUI_EXPORT DialerAccountSelector : public QObject
{
    Q_OBJECT

public:
    // vtable slot 12: name guessed, the call-history override compares the
    // account path with the ring account.
    virtual bool isCellular() const = 0;

public Q_SLOTS:
    virtual void showSelector() = 0;

Q_SIGNALS:
    void accountChanged(bool isCellular, bool haveMultipleAccounts,
                        const QString &primaryTitle, const QString &secondaryTitle,
                        const QString &initialCredits, const QString &logoGraphicId,
                        const QString &backgroundColor);
    void creditsChanged(const QString &credits);
};

}

#endif
