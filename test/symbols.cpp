// References every symbol the consumers import; never run.
#include <QThread>
#include <QKeyEvent>
#include "dialerwidget.h"
#include "dialeraccountselector.h"
#include "dtmfdialog.h"
#include "tones.h"
#include "calluiserviceapi.h"
#include "contactsgui.h"
#include "contactpickercontroller.h"
#include "avatarwidget.h"
#include "avatarwidgetmodel.h"
#include "multicontactssheet.h"
#include "voicemaildialog.h"
#include "voicemailstore.h"
#include "messagingif.h"
#include "callmodel.h"
#include "callhandler.h"
#include "inputwidget.h"
#include "numpad.h"

template <int A, int B> struct Same;
template <int A> struct Same<A, A> { enum { ok = 1 }; };
#define SIZE(T, N) enum { size_##T = Same<sizeof(Alias_##T), N>::ok }
typedef Dialer::DialerWidget Alias_DialerWidget;          SIZE(DialerWidget, 0x20);
typedef Dialer::DTMFDialog Alias_DTMFDialog;              SIZE(DTMFDialog, 0x20);
typedef Dialer::Tones Alias_Tones;                        SIZE(Tones, 0x0c);
typedef Dialer::DialerAccountSelector Alias_Selector;     SIZE(Selector, 0x08);
typedef CallUi::CallUiServiceApi Alias_Api;               SIZE(Api, 0x0c);
typedef CallUi::PendingCallRequest Alias_Request;         SIZE(Request, 0x0c);
typedef AvatarWidget Alias_AvatarWidget;                  SIZE(AvatarWidget, 0x20);
typedef MultiContactsSheet Alias_MultiContactsSheet;      SIZE(MultiContactsSheet, 0x40);
typedef VoicemailDialog Alias_VoicemailDialog;            SIZE(VoicemailDialog, 0x20);
typedef Voicemail Alias_Voicemail;                        SIZE(Voicemail, 0x0c);
typedef VoicemailNumber Alias_VoicemailNumber;            SIZE(VoicemailNumber, 0x08);
typedef MessagingIf Alias_MessagingIf;                    SIZE(MessagingIf, 0x0c);
typedef ContactsGuiActionResult Alias_ActionResult;       SIZE(ActionResult, 0x10);

// Subclasses as in call-history: import typeinfo, vtable and moc functions of the base.
struct Selector : Dialer::DialerAccountSelector {
    bool isCellular() const { return true; }
    void showSelector() {
        emit accountChanged(true, true, QString(), QString(), QString(), QString(), QString());
        emit creditsChanged(QString());
    }
    const QMetaObject *metaObject() const { return &DialerAccountSelector::staticMetaObject; }
    void *qt_metacast(const char *s) { return DialerAccountSelector::qt_metacast(s); }
    int qt_metacall(QMetaObject::Call c, int i, void **a) { return DialerAccountSelector::qt_metacall(c, i, a); }
};
struct Sheet : MultiContactsSheet {
    Sheet() : MultiContactsSheet(QString()) {}
    const QMetaObject *metaObject() const { return &MultiContactsSheet::staticMetaObject; }
    void *qt_metacast(const char *s) { return MultiContactsSheet::qt_metacast(s); }
    int qt_metacall(QMetaObject::Call c, int i, void **a) { return MultiContactsSheet::qt_metacall(c, i, a); }
};

void dialer(QGraphicsItem *item)
{
    Dialer::DialerWidget *w = new Dialer::DialerWidget(Dialer::DialerWidget::DialerMode, new Selector, item);
    w->resetState(); w->onPageBlocked(); w->onPageUnblocked(); w->dismissDialogs();
    w->setTonesEnabled(true); w->setText(w->text());
    Dialer::DTMFDialog *d = new Dialer::DTMFDialog;
    d->activate(); d->deactivate(); d->setText(QString());
    Dialer::Tones::instance()->start(1);
    Dialer::Tones::instance()->stop();
    Dialer::Tones::instance()->beep();
}

QString callui()
{
    CallUi::CallUiServiceApi api;
    return api.RequestCallToContact(QString(), QString(), 0)->callId();
}

void contacts(QtMobility::QContact &c, QObject *o)
{
    ContactPickerController *p = ContactsGui::contactPicker(true, ContactsPickerFilter::FilterFlags(6),
                                                            ContactsPickerSort::DefaultSortOrder);
    p->page(); p->setFilter(p->filter()); p->setTitleText(QString()); p->scrollToTop();
    ContactsGui::openContactCard(c); ContactsGui::openContactCard(1u); ContactsGui::editContact(c);
    ContactsGui::openContactMergePicker(o, c, "", "");
    AvatarWidget *a = new AvatarWidget;
    a->setContact(c); a->setContactId(1); a->setAvatar(QString()); a->setShowInverted(true);
    AvatarWidgetModel::detailsRequired();
    Sheet *s = new Sheet;
    s->beginUpdate(); s->addContact(1, QString()); s->endUpdate();
    new VoicemailDialog(true);
    new Voicemail(o);
    VoicemailNumber n(*reinterpret_cast<VoicemailNumber *>(o));
    o->setProperty(n.number().toLatin1(), QVariant(VoicemailStore::voicemailContactGUID));
}

void messaging()
{
    MessagingIf m;
    m.showSmsEditor(QStringList());
    m.startConversation(QString(), QString(), 0);
    m.startConversation(QString(), QString(), 0, true);
}

using namespace CommHistory;
int history(QThread *t)
{
    CallModel *m = new CallModel;
    m->setFirstChunkSize(1); m->setBackgroundThread(t); m->enableContactChanges(true);
    m->setFilter(CallModel::SortByTime); m->getEvents(); m->deleteAll();
    Event e(m->event(QModelIndex())), f, g(e);
    f = e;
    f.setIsRead(true);
    return e.eventCount() + e.isVideoCall() + e.isMissedCall() + e.isEmergencyCall() + e.id() + e.type()
        + e.isRead() + e.endTime().isValid() + e.isValid() + e.contacts().size() + e.localUid().size()
        + e.direction() + e.remoteUid().size() + e.startTime().isValid();
}
const QMetaObject *callModelMeta() { return &CallModel::staticMetaObject; }

typedef InputWidget Alias_InputWidget;                    SIZE(InputWidget, 0xa0);
typedef CallHandler Alias_CallHandler;                    SIZE(CallHandler, 0x1c);
void emergency(QObject *o, QGraphicsItem *i)
{
    CallHandler h(o);
    h.isEmergencyNumber(QString()); h.startEmergencyCall(QString()); h.startDialerUi(i);
    InputWidget w(i, true);
    w.setTitleText(QString()); w.setHintText(QString()); w.setMaxLength(8); w.clear(); w.setText(w.text());
    w.setMode(InputWidget::ModeNormal); w.editField();
    Numpad n(i, QString());
    n.setLeftBottom(QString(), QString(), QString()); n.setRightBottom(QString(), QString(), QString());
    n.retranslateRightBottom(QString(), QString()); n.button(1);
}
