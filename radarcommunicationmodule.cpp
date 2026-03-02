#include "radarcommunicationmodule.h"



//重载<运算符，让map知道如何对key排序
bool operator < ( const QPair<QHostAddress ,quint16> & a , const QPair<QHostAddress ,quint16> & b )
{
    if( a.first.toString() == b.first.toString()   )
    {
        return a.second < b.second;
    }
    else
    {
        return  a.first.toString() < b.first.toString();
    }

}
RadarCommunicationModule::RadarCommunicationModule(QObject *parent, QString ip, quint16 port)

{
    ip_   = ip;
    port_ = port;
}
RadarCommunicationModule::~RadarCommunicationModule()
{
    //关闭
    pSocket_->close();
    pSocket_->deleteLater();
}
void RadarCommunicationModule::slotStart()
{
    //在线程中创建这个对象
    pSocket_ = new QUdpSocket();
    pSocket_->setSocketOption(QAbstractSocket::ReceiveBufferSizeSocketOption,8*1024*1024);
    //绑定QUdpSocket相应的信号槽
    connect(pSocket_,&QUdpSocket::readyRead,this, &RadarCommunicationModule::slotReadyRead);
    bool ret= pSocket_->bind(QHostAddress(ip_), port_, QUdpSocket::ShareAddress);

    if(ret)
    {
       QString strInfo=tr("雷达网络通信端口绑定成功！");

    }    else{
        // logger->debug(QString("RadarCommunicationModule::slotStart(),绑定失败！"));
        QString strInfo=tr("雷达网络通信端口绑定失败,请检查端口号配置是否正确或者端口是否被占用！！！");
        emit sigBound(false, strInfo);

    }
}
void RadarCommunicationModule::slotReadyRead()
{

    //是否有数据抵达
    while ( pSocket_->hasPendingDatagrams())
    {
        //获取要读取数据的大小
        int size = pSocket_->pendingDatagramSize();

        //定义一块缓冲区，来接收数据
        QByteArray arr;
        arr.resize(size);

        QHostAddress  addr; //发送方的IP
        quint16  port;//发送方的端口

        //接收数据的同时，获取到对方的IP与端口
        int ret = pSocket_->readDatagram(arr.data(),size, &addr,&port);

        //复位缓冲区条件：每当有系统状态包时
        // QByteArray end = arr.mid(arr.size() - 4);
        QByteArray end = arr.mid(0, 2);

        ba_total_ += arr;
        static const QByteArray c_end  = QByteArray::fromHex("0FF0");  //需要修改结束符
        if( end == c_end){
            //存入接收缓存队列
            // ResultScheduler::getInstance()->push(ba_total_);
            // qDebug() << "ba_total_:" << ba_total_.toHex().toUpper();
            emit sigRawDatas(ba_total_);
            ba_total_.clear();
        }

    }
}
