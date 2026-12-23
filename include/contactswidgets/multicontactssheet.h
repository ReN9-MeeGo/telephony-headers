#ifndef MULTICONTACTSSHEET_H
#define MULTICONTACTSSHEET_H

#include <MSheet>
#include <QList>
#include <QString>
#include <QContactId>

// sizeof 0x40; member names and pointer types are guesses
class MultiContactsSheet : public MSheet
{
    Q_OBJECT

public:
    explicit MultiContactsSheet(const QString &title);
    virtual ~MultiContactsSheet();
    void beginUpdate();
    void addContact(QtMobility::QContactLocalId contactId, const QString &label);
    void endUpdate();

private Q_SLOTS:
    void onSelectionChanged();
    void onCancel();
    void onMerge();
    void onFetchProgress();
    void onMergeRequestFinished();

private:
    Q_DISABLE_COPY(MultiContactsSheet)
    struct Contact { QtMobility::QContactLocalId id; QString label; };
    QList<Contact> m_contacts;      // +0x1c, filled by addContact()
    QList<void *> m_details;        // +0x20, cleared by beginUpdate()
    void *m_pointers[6];            // +0x24..+0x38, zeroed by the constructor
    QString m_title;                // +0x3c
};

#endif
