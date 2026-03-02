#ifndef APPCONFIG_H
#define APPCONFIG_H

#include <QString>

class AppConfig
{
public:

    static QString ConfigFile;          //配置文件路径
    static int CurrentIndex;            //当前索引
    static int LearnPointNum;            //当前索引
    static int TransmitThresholdNum;
    //PPI绘图配置
    static double PRadius;              //P显半径
    static double Concentric_circle_spacing;//P显同心圆半径
    static bool   ShowOnce;           //是否显示一次点
    static bool   ShowTrack;          //是否显示航迹点

    //数据解析，地图显示
    static double DevLongitude;         //雷达安装经度
    static double DevLatitude;          //雷达安装纬度
    static double DevHeight;            //雷达安装高度
    static double DevAzimuth;           //雷达方位角修正
    static double DevPitch;             //雷达俯仰角修正
    //    static double dcu_gpsH;             //雷达俯仰角修正
    //
    static bool   DebugModel;           //调试模式


    //TCP客户端配置参数
    static bool HexSendTcpClient;       //16进制发送
    static bool HexReceiveTcpClient;    //16进制接收
    static bool AsciiTcpClient;         //ASCII模式
    static bool DebugTcpClient;         //启用数据调试
    static bool AutoSendTcpClient;      //自动发送数据
    static int IntervalTcpClient;       //发送数据间隔
    static QString TcpBindIP;           //绑定地址
    static int TcpBindPort;             //绑定端口
    static QString TcpServerIP;         //服务器地址
    static int TcpServerPort;           //服务器端口

    //TCP服务器配置参数
    static bool HexSendTcpServer;       //16进制发送
    static bool HexReceiveTcpServer;    //16进制接收
    static bool AsciiTcpServer;         //ASCII模式
    static bool DebugTcpServer;         //启用数据调试
    static bool AutoSendTcpServer;      //自动发送数据
    static int IntervalTcpServer;       //发送数据间隔
    static QString ForwardIP;         //监听地址
    static int ForwardPort;           //监听端口
    static bool SelectAllTcpServer;     //选中所有

    //修正参数配置
    static int Near_H_delta;            //
    static int Far_H_delta;             //
    static int Near_AZ_delta;           //
    static int Far_AZ_delta;            //
    static int Near_EL_delta;           //
    static int Far_EL_delta;            //

    static int R0_s;
    static int N_s;
    static int daita_R;
    static int R0_l;

    static int B_AZ_start;            //
    static int B_AZ_stop;             //
    static int B_dis_start;           //
    static int B_dis_stop;            //

    static float Track_azimuth_range;
    static float Track_distance_range;

    static int far_dear_split_dis;
    static float near_track_compensate_angle;
    static float far_track_compensate_angle;

    //UDP客户端配置参数
    static bool NetForward;             //启用数据网络转发功能
    static int  AppProtocol;            //转发协议
    static bool HexReceiveUdpClient;    //16进制接收
    static bool AsciiUdpClient;         //ASCII模式
    static bool DebugUdpClient;         //启用数据调试
    static bool AutoSendUdpClient;      //自动发送数据
    static int IntervalUdpClient;       //发送数据间隔
    static QString UdpBindIP;           //绑定地址
    static int UdpBindPort;             //绑定端口
    static QString UdpServerIP;         //服务器地址
    static int UdpServerPort;           //服务器端口
    static QString MulticastGroupIP;    //组播地址

    //UDP服务器配置参数
    static bool HexSendUdpServer;       //16进制发送
    static bool HexReceiveUdpServer;    //16进制接收
    static bool AsciiUdpServer;         //ASCII模式
    static bool DebugUdpServer;         //启用数据调试
    static bool AutoSendUdpServer;      //自动发送数据
    static int IntervalUdpServer;       //发送数据间隔
    static QString UdpListenIP;         //监听地址
    static int UdpListenPort;           //监听端口
    static bool SelectAllUdpServer;     //选中所有

    //WEB客户端配置参数
    static bool HexSendWebClient;       //16进制发送
    static bool HexReceiveWebClient;    //16进制接收
    static bool AsciiWebClient;         //ASCII模式
    static bool DebugWebClient;         //启用数据调试
    static bool AutoSendWebClient;      //自动发送数据
    static int IntervalWebClient;       //发送数据间隔
    static QString WebServerIP;         //服务器地址
    static int WebServerPort;           //服务器端口

    //WEB服务器配置参数
    static bool HexSendWebServer;       //16进制发送
    static bool HexReceiveWebServer;    //16进制接收
    static bool AsciiWebServer;         //ASCII模式
    static bool DebugWebServer;         //启用数据调试
    static bool AutoSendWebServer;      //自动发送数据
    static int IntervalWebServer;       //发送数据间隔
    static QString WebListenIP;         //监听地址
    static int WebListenPort;           //监听端口
    static bool SelectAllWebServer;     //选中所有


    static bool Course;                  //是否累加航向角

    static int selected_num;

    //读写配置参数
    static void readConfig();           //读取配置参数
    static void writeConfig();          //写入配置参数

    static bool checkIniFile(const QString &iniFile);

};

#endif // APPCONFIG_H
