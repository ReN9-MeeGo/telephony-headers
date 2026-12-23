#ifndef VOICEMAILSTORE_H
#define VOICEMAILSTORE_H

#include <QObject>
#include <QLatin1String>

// Declared for the static GUID only (consumers use it as a QLatin1String).
// The other members are left out: do not construct this class.
class VoicemailStore : public QObject
{
public:
    static const QLatin1String voicemailContactGUID;

private:
    VoicemailStore();
};

#endif
