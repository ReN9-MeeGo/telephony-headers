#ifndef CONTACTSGUIACTIONRESULT_H
#define CONTACTSGUIACTIONRESULT_H

#include <QObject>
#include <QContactId>

class MSceneWindow;

// sizeof 0x10
class ContactsGuiActionResult : public QObject
{
    Q_OBJECT

public:
    explicit ContactsGuiActionResult(QObject *parent = 0);
    virtual ~ContactsGuiActionResult();
    void attachToPage(MSceneWindow *page);

public Q_SLOTS:
    void setSavedContact(const QtMobility::QContactId &contactId);

Q_SIGNALS:
    void contactEditedSaved(bool, const QtMobility::QContactId &);
    void finished();
    void requestFinished(const QtMobility::QContactId &);

private Q_SLOTS:
    void onRequestFinished();

private:
    Q_DISABLE_COPY(ContactsGuiActionResult)
    void *m_request;
    void *m_reserved;
};

#endif
