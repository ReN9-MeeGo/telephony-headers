#ifndef CONTACTSGUI_H
#define CONTACTSGUI_H

#include <QList>
#include <QSharedPointer>
#include <QString>
#include <QContact>
#include <QContactId>
#include "contactspickerfilter.h"
#include "contactsguiactionresult.h"

class ContactPickerController;

// Static functions: no this pointer is passed by any caller. The open*/edit*
// functions return a QSharedPointer through a hidden first argument.
class ContactsGui
{
public:
    static ContactPickerController *contactPicker(bool multipleSelection,
                                                  ContactsPickerFilter::FilterFlags filter,
                                                  ContactsPickerSort::SortOrder sortOrder,
                                                  QList<QtMobility::QContactId> selected = QList<QtMobility::QContactId>(),
                                                  QString title = QString());
    static QSharedPointer<ContactsGuiActionResult> openContactCard(const QtMobility::QContact &contact);
    static QSharedPointer<ContactsGuiActionResult> openContactCard(const QtMobility::QContactLocalId &contactId);
    static QSharedPointer<ContactsGuiActionResult> editContact(QtMobility::QContact &contact);
    static QSharedPointer<ContactsGuiActionResult> openContactMergePicker(QObject *receiver,
                                                                          const QtMobility::QContact &contact,
                                                                          const char *acceptedSlot,
                                                                          const char *canceledSlot);
};

#endif
