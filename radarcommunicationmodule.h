#ifndef RADARCOMMUNICATIONMODULE_H
#define RADARCOMMUNICATIONMODULE_H

#include <QObject>
#include <QHostAddress>
#include <QObject>
#include <QUdpSocket>
#include <QMap>
#include "common.h"

class RadarCommunicationModule : public QObject
{
    Q_OBJECT
public:
    explicit RadarCommunicationModule(QObject *parent = nullptr, QString ip="0.0.0.0", quint16 port=6000);
    ~RadarCommunicationModule();
signals:
    void sigBound(bool val, QString str);

    void sigRawDatas(QByteArray& ba);

public slots:
    void slotStart();

    void slotReadyRead();

    // void slotStateChanged(QAbstractSocket::SocketState state);

    // void slotError(QAbstractSocket::SocketError err);

    // void slotToRadar(QByteArray ba);

    // void slotSendDatas(QByteArray ba);
private:
    QString ip_;
    quint16 port_;

    QUdpSocket *pSocket_;
    //客户端的心跳计数
    QMap< QPair<QHostAddress , quint16> , quint8 >  clients;

    QByteArray ba_total_;

};

#endif // RADARCOMMUNICATIONMODULE_H
