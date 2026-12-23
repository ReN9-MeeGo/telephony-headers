#ifndef AVATARWIDGET_H
#define AVATARWIDGET_H

#include <MImageWidget>
#include <QContact>
#include <QContactPresence>
#include <QPixmap>
#include <QUrl>

class AvatarWidgetPrivate;

// sizeof 0x20: MImageWidget 0x1c + d pointer
class AvatarWidget : public MImageWidget
{
    Q_OBJECT

public:
    explicit AvatarWidget(MWidget *parent = 0);
    virtual ~AvatarWidget();

public Q_SLOTS:
    void setContactId(const QtMobility::QContactLocalId &contactId);
    void setContact(const QtMobility::QContact &contact);
    void setUseModel(bool use);
    void setPresenceState(QtMobility::QContactPresence::PresenceState presenceState);
    QtMobility::QContactPresence::PresenceState presenceState();
    QString statusMessage();
    void setAvatar(const QString &avatar);
    void setAvatar(const QUrl &url);
    void setAvatarPixmap(const QPixmap &pixmap);
    void setPreferredService(const QString &service);
    QString preferredService();
    void setNameLabelDisplayed(bool visible);
    void setPresenceDisplayed(bool visible);
    void setContactNameInitials(const QString &nameInitials);
    void setContactDisplayLabel(const QString &displayLabel);
    void setWaitingForApproval(bool isWaiting);
    bool isWaitingForApproval();
    void setFailed(bool isFailed);
    bool isFailed();
    void setConsumeMouseEvent(bool consume);
    bool consumeMouseEvent();
    void setShowDownStateEffect(bool show);
    bool showDownStateEffect();
    void setShowInverted(bool showInverted);

Q_SIGNALS:
    void clicked();

protected:
    virtual QSizeF sizeHint(Qt::SizeHint which, const QSizeF &constraint = QSizeF()) const;
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *event);
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent *event);

private:
    Q_DISABLE_COPY(AvatarWidget)
    AvatarWidgetPrivate *d;
};

#endif
