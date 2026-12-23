#ifndef DIALER_TONES_H
#define DIALER_TONES_H

#include <QObject>
#include "dialeruiexport.h"

namespace Dialer {

class Tones_Private;

// sizeof 0x0c: QObject + d pointer
class DIALERUI_EXPORT Tones : public QObject
{
    Q_OBJECT

public:
    // Enumerator names are guesses; 0 is the default of start().
    enum Volume { VolumeNormal = 0, VolumeBeep = 1, VolumeFeedback = 2 };

    virtual ~Tones();

    static Tones *instance();

    void setDtmfLocalFeedbackVolume(int volume);
    void enterDialerMode();

public Q_SLOTS:
    void start(int aTone, Volume aVolume = VolumeNormal);
    void stop(bool force = false);
    void beep();
    bool isTonesOn();

Q_SIGNALS:
    void toneSettingChanged(bool on);

private:
    Tones();
    Q_DISABLE_COPY(Tones)
    friend class Tones_Private;
    Tones_Private *d;
};

}

#endif
