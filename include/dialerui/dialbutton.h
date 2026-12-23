#ifndef DIALBUTTON_H
#define DIALBUTTON_H

#include <QMetaType>

namespace Dialer {

// The type name is real (metatype string); the enumerator names are guesses.
enum DialButton {
    DialButton0 = 0, DialButton1, DialButton2, DialButton3, DialButton4,
    DialButton5, DialButton6, DialButton7, DialButton8, DialButton9,
    DialButtonAsterisk, DialButtonHash
};

}

Q_DECLARE_METATYPE(Dialer::DialButton)

#endif
