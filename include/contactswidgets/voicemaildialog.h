#ifndef VOICEMAILDIALOG_H
#define VOICEMAILDIALOG_H

#include <MSheet>
#include <voicemail.h>

class VoicemailDialogPrivate;

// sizeof 0x20: MSheet 0x1c + d pointer
class VoicemailDialog : public MSheet
{
    Q_OBJECT

public:
    explicit VoicemailDialog(bool arg);
    virtual ~VoicemailDialog();

Q_SIGNALS:
    void preferredVoicemailNumber(const QString &preferredVoicemailNumber, Voicemail::VoicemailError error);
    void voicemailNumbers(const QList<VoicemailNumber> &voicemailNumbers, Voicemail::VoicemailError error);

protected Q_SLOTS:
    virtual void onStoreVoicemailNumbersComplete(Voicemail::VoicemailError error);

private Q_SLOTS:
    void onStoreInitComplete();
    void onCancelButtonClicked();
    void onSaveButtonClicked();

private:
    Q_DISABLE_COPY(VoicemailDialog)
    VoicemailDialogPrivate *d;
};

#endif
