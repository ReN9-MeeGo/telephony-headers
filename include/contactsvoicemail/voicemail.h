#ifndef VOICEMAIL_H
#define VOICEMAIL_H

#include <QList>
#include <QObject>
#include <QString>
#include "voicemailnumber.h"

class VoicemailStore;

// sizeof 0x0c: QObject + VoicemailStore pointer
class Voicemail : public QObject
{
    Q_OBJECT

public:
    enum VoicemailError { NoError = 0 };   // enumerators unknown

    explicit Voicemail(QObject *parent = 0);
    virtual ~Voicemail();

public Q_SLOTS:
    virtual void queryPreferredVoicemailNumber();   // vtable slot 12
    virtual void queryVoicemailNumbers();           // vtable slot 13

Q_SIGNALS:
    void preferredVoicemailNumber(const QString &preferredVoicemailNumber, Voicemail::VoicemailError error);
    void preferredVoicemailNumberChanged(const QString &preferredVoicemailNumber, Voicemail::VoicemailError error);
    void voicemailNumbers(const QList<VoicemailNumber> &voicemailNumbers, Voicemail::VoicemailError error);
    void voicemailNumbersChanged(const QList<VoicemailNumber> &voicemailNumbers, Voicemail::VoicemailError error);

private Q_SLOTS:
    void onStoreInitComplete();

private:
    Q_DISABLE_COPY(Voicemail)
    VoicemailStore *m_store;
};

#endif
