#ifndef MESSAGINGIF_H
#define MESSAGINGIF_H

#include <mservicefwbaseif.h>
#include <QString>
#include <QStringList>

class PendingMessage;

// sizeof 0x0c, like MServiceFwBaseIf. The destructor is implicit: consumers
// inline it (vtable store + ~MServiceFwBaseIf()).
class MessagingIf : public MServiceFwBaseIf
{
    Q_OBJECT

public:
    explicit MessagingIf(const QString &preferredService = "", QObject *parent = 0);

    virtual void setService(const QString &service);

    void showInbox();
    void showInbox(int accountIdFilter, bool startChat = false);
    void showSmsEditor(const QStringList &contacts, const QString &messageBody = QString(),
                       const QString &vcardFilename = QString());
    void startConversation(const QString &accountPath, const QString &contactId, uint chatType);
    void startConversation(const QString &accountPath, const QString &contactId, uint chatType, bool openVkb);
};

#endif
