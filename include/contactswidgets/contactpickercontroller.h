#ifndef CONTACTPICKERCONTROLLER_H
#define CONTACTPICKERCONTROLLER_H

#include <QObject>
#include <QList>
#include <QString>
#include <QContact>
#include <QContactId>

class MApplicationPage;

// Only returned by ContactsGui::contactPicker(); no public constructor declared.
class ContactPickerController : public QObject
{
    Q_OBJECT

public:
    virtual ~ContactPickerController();
    MApplicationPage *page();
    QString filter();
    void setFilter(const QString &filter);
    void setTitleText(const QString &title);
    void scrollToTop();

Q_SIGNALS:
    void contactsPicked(const QList<QtMobility::QContactId> &);
    void contactPicked(const QtMobility::QContact &);

private:
    ContactPickerController();
    Q_DISABLE_COPY(ContactPickerController)
    void *d;
};

#endif
