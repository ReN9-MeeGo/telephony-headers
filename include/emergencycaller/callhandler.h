#ifndef CALLHANDLER_H
#define CALLHANDLER_H

#include <QObject>
#include <QPointer>
#include <QString>
#include "emergencycallerexport.h"

class QGraphicsItem;
class EmergencyCallPage;

namespace CallUi { class CallUiServiceApi; class PendingCallRequest; }
namespace Cellular { class EmergencyNumbers; }

// sizeof 0x1c
class EMERGENCYCALLER_EXPORT CallHandler : public QObject
{
    Q_OBJECT

public:
    explicit CallHandler(QObject *parent = 0);
    virtual ~CallHandler();

    bool callOngoing() const;
    bool isEmergencyNumber(const QString &nro);
    static void initCall();

Q_SIGNALS:
    void callStarted();
    void callDone();

public Q_SLOTS:
    bool startEmergencyCall(const QString &nro);
    void startDialerUi(QGraphicsItem *previousPage = 0);

private Q_SLOTS:
    void callStarted(CallUi::PendingCallRequest *req);
    void callDone(QString uid, int reason, int duration, QString message);

private:
    CallUi::CallUiServiceApi *m_callUi;         // 0x08
    QPointer<EmergencyCallPage> m_page;         // 0x0c
    QString m_callId;                           // 0x10
    bool m_callOngoing;                         // 0x14
    Cellular::EmergencyNumbers *m_numbers;      // 0x18
};

#endif
