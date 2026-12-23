#ifndef EMERGENCYCALLPAGE_H
#define EMERGENCYCALLPAGE_H

#include <MApplicationPage>
#include "emergencycallerexport.h"

class InputWidget;
class MButton;
class MNGFClient;

namespace Cellular { class EmergencyNumbers; }

// sizeof 0x34 (operator new)
class EMERGENCYCALLER_EXPORT EmergencyCallPage : public MApplicationPage
{
    Q_OBJECT

public:
    EmergencyCallPage(QGraphicsItem *parent = 0);
    virtual ~EmergencyCallPage();

    virtual void createContent();

Q_SIGNALS:
    void startEmergencyCall(QString nro);

protected:
    virtual void retranslateUi();

private Q_SLOTS:
    void dialPressed();
    void setTitle(const QString &text);
    void restoreWindowState();
    void updateDialButton(const QString &text);
    void starPressed();
    void hashPressed();

private:
    void initWindowState();

    InputWidget *m_input;                       // 0x1c
    MButton *m_dialButton;                      // 0x20
    MButton *m_cancelButton;                    // 0x24
    Cellular::EmergencyNumbers *m_numbers;      // 0x28
    Qt::WindowStates m_windowState;             // 0x2c
    MNGFClient *m_feedback;                     // 0x30
};

#endif
