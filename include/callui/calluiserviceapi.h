#ifndef CALLUISERVICEAPI_H
#define CALLUISERVICEAPI_H

#include <QObject>
#include <QString>
#include "calluiexport.h"
#include "pendingcallrequest.h"

namespace CallUi {

class CallUiServiceApiPrivate;

// sizeof 0x0c: QObject + d pointer
class CALLUI_EXPORT CallUiServiceApi : public QObject
{
    Q_OBJECT

public:
    explicit CallUiServiceApi(QObject *parent = 0);
    virtual ~CallUiServiceApi();

public Q_SLOTS:
    bool Call(const QString &accountPath, const QString &targetId) const;
    bool CallVoicemail() const;
    CallUi::PendingCallRequest *RequestCall(const QString &accountPath, const QString &targetId,
                                            bool requestVideo = false);
    CallUi::PendingCallRequest *RequestCellularCall(const QString &phoneNumber);
    CallUi::PendingCallRequest *RequestEmergencyCall();
    CallUi::PendingCallRequest *RequestCallToContact(const QString &accountPath, const QString &targetId,
                                                     quint32 localContactId,
                                                     const QString &contactName = QString(),
                                                     bool requestVideo = false);

Q_SIGNALS:
    // const and by-value arguments as exported
    void NewCall(QString uid, int direction, QString targetId) const;
    void CallEnded(QString uid, int reason, int duration, QString message) const;
    void CallAnswered(QString uid) const;
    void CommandCompleted(QString uid) const;
    void CommandFailed(QString uid) const;

private:
    Q_DISABLE_COPY(CallUiServiceApi)
    CallUiServiceApiPrivate *const d;
};

}

#endif
