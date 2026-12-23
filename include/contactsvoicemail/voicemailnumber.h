#ifndef VOICEMAILNUMBER_H
#define VOICEMAILNUMBER_H

#include <QFlags>
#include <QString>

class VoicemailNumberPrivate;

// sizeof 8: vptr + d pointer {QString number; Types type}
class VoicemailNumber
{
public:
    // Bits from setPreferred()/setFromSIM(); enumerator names are guesses.
    enum Type { NoType = 0x0, Preferred = 0x1, FromSIM = 0x2 };
    Q_DECLARE_FLAGS(Types, Type)

    VoicemailNumber();
    explicit VoicemailNumber(const QString &number);
    VoicemailNumber(const QString &number, Types type);
    VoicemailNumber(const VoicemailNumber &other);
    virtual ~VoicemailNumber();
    VoicemailNumber &operator=(const VoicemailNumber &other);

    QString number() const;
    void setNumber(const QString &number);
    bool isPreferred() const;
    void setPreferred(bool preferred);
    bool isFromSIM() const;
    void setFromSIM(bool fromSIM);
    bool operator==(const VoicemailNumber &other) const;
    bool operator<(const VoicemailNumber &other) const;

private:
    VoicemailNumberPrivate *d;
};

#endif
