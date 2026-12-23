#ifndef PENDINGCALLREQUEST_H
#define PENDINGCALLREQUEST_H

#include <QObject>
#include <QString>
#include "calluiexport.h"

class QDBusError;
class QDBusPendingCall;
class QDBusPendingCallWatcher;

namespace CallUi {

class PendingCallRequestPrivate;

// sizeof 0x0c: QObject + d pointer
class CALLUI_EXPORT PendingCallRequest : public QObject
{
    Q_OBJECT

public:
    virtual ~PendingCallRequest();

    QString callId() const;
    bool isFinished() const;
    bool isValid() const;
    bool isError() const;
    QString errorName() const;
    QString errorMessage() const;

Q_SIGNALS:
    void finished(CallUi::PendingCallRequest *request);

private Q_SLOTS:
    void watcherFinished(QDBusPendingCallWatcher *watcher);
    void emitFinished();

private:
    friend class CallUiServiceApi;
    PendingCallRequest(QObject *parent, QDBusPendingCall call);
    PendingCallRequest(QObject *parent, const QDBusError &error);
    void setFinished(const QString &callId);
    void setFinishedWithError(const QString &name, const QString &message);

    Q_DISABLE_COPY(PendingCallRequest)
    PendingCallRequestPrivate *const d;
};

}

#endif
