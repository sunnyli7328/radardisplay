#include "appconfig.h"
#include <QFile>
#include <QSettings>

QString AppConfig::ConfigFile = "config.ini";
int AppConfig::CurrentIndex = 0;
int AppConfig::LearnPointNum = 4;
int AppConfig::TransmitThresholdNum = 5;
int AppConfig::selected_num = 0;
//LearnPointNum

bool   AppConfig::Course     = false;
double AppConfig::PRadius = 5000.12;
double AppConfig::Concentric_circle_spacing = 1000.34;
bool   AppConfig::ShowOnce   = false;
bool   AppConfig::ShowTrack  = true;
double AppConfig::DevLongitude  = 108.1234;
double AppConfig::DevLatitude   = 34.1234;
double AppConfig::DevHeight     = 2.0;
double AppConfig::DevAzimuth    = 0.01;
//double AppConfig::dcu_gpsH      = 0.01;
double AppConfig::DevPitch      = 0.01;

QString AppConfig::UdpServerIP  = "127.0.0.1";
int AppConfig::UdpServerPort    = 8000;
QString AppConfig::UdpBindIP    = "127.0.0.1";
int AppConfig::UdpBindPort      = 6000;
QString AppConfig::MulticastGroupIP = "224.1.1.1";

bool   AppConfig::DebugModel    = false;
//以下暂未使用


bool AppConfig::HexSendTcpClient = false;
bool AppConfig::HexReceiveTcpClient = false;
bool AppConfig::AsciiTcpClient = false;
bool AppConfig::DebugTcpClient = false;
bool AppConfig::AutoSendTcpClient = false;
int AppConfig::IntervalTcpClient = 1000;
QString AppConfig::TcpBindIP = "127.0.0.1";
int AppConfig::TcpBindPort = 6001;
QString AppConfig::TcpServerIP = "127.0.0.1";
int AppConfig::TcpServerPort = 6000;

bool AppConfig::HexSendTcpServer = false;
bool AppConfig::HexReceiveTcpServer = false;
bool AppConfig::AsciiTcpServer = false;
bool AppConfig::DebugTcpServer = false;
bool AppConfig::AutoSendTcpServer = false;
int AppConfig::IntervalTcpServer = 1000;
QString AppConfig::ForwardIP = "127.0.0.1";
int AppConfig::ForwardPort = 7000;
bool AppConfig::SelectAllTcpServer = true;

bool AppConfig::NetForward = false;
int  AppConfig::AppProtocol = 0;
bool AppConfig::HexReceiveUdpClient = false;
bool AppConfig::AsciiUdpClient = false;
bool AppConfig::DebugUdpClient = false;
bool AppConfig::AutoSendUdpClient = false;
int AppConfig::IntervalUdpClient = 1000;

int AppConfig::Near_H_delta = 0;            //
int AppConfig::Far_H_delta = 0;             //
int AppConfig::Near_AZ_delta = 0;           //
int AppConfig::Far_AZ_delta = 0;            //
int AppConfig::Near_EL_delta = 0;           //
int AppConfig::Far_EL_delta = 0;            //

int AppConfig::R0_s = 0;                  //短码起始距离（m）
int AppConfig::N_s = 0;                   //短码点数
int AppConfig::daita_R = 0;               //距离分辨率（m）
int AppConfig::R0_l = 0;                  //长码起始距离（m）

// default B-scan range: azimuth 0-360, distance 0-5000
int AppConfig::B_AZ_start = 0;            //
int AppConfig::B_AZ_stop = 360;           //
int AppConfig::B_dis_start = 0;            //
int AppConfig::B_dis_stop = 5000;         //

float AppConfig::Track_azimuth_range = 6.5;            //
float AppConfig::Track_distance_range = 200.0;            //

int AppConfig::far_dear_split_dis = 1900;
float AppConfig::near_track_compensate_angle = -13.1f;
float AppConfig::far_track_compensate_angle = -14.1f;

bool AppConfig::HexSendUdpServer = false;
bool AppConfig::HexReceiveUdpServer = false;
bool AppConfig::AsciiUdpServer = false;
bool AppConfig::DebugUdpServer = false;
bool AppConfig::AutoSendUdpServer = false;
int AppConfig::IntervalUdpServer = 1000;
QString AppConfig::UdpListenIP = "127.0.0.1";
int AppConfig::UdpListenPort = 6000;
bool AppConfig::SelectAllUdpServer = true;

bool AppConfig::HexSendWebClient = false;
bool AppConfig::HexReceiveWebClient = false;
bool AppConfig::AsciiWebClient = true;
bool AppConfig::DebugWebClient = false;
bool AppConfig::AutoSendWebClient = false;
int AppConfig::IntervalWebClient = 1000;
QString AppConfig::WebServerIP = "ws://127.0.0.1";
int AppConfig::WebServerPort = 6001;

bool AppConfig::HexSendWebServer = false;
bool AppConfig::HexReceiveWebServer = false;
bool AppConfig::AsciiWebServer = true;
bool AppConfig::DebugWebServer = false;
bool AppConfig::AutoSendWebServer = false;
int AppConfig::IntervalWebServer = 1000;
QString AppConfig::WebListenIP = "127.0.0.1";
int AppConfig::WebListenPort = 6001;
bool AppConfig::SelectAllWebServer = true;

void AppConfig::readConfig()
{
    QSettings set(AppConfig::ConfigFile, QSettings::IniFormat);

    set.beginGroup("AppConfig");
    AppConfig::CurrentIndex = set.value("CurrentIndex").toInt();
    AppConfig::LearnPointNum = set.value("LearnPointNum").toInt();
    AppConfig::TransmitThresholdNum = set.value("TransmitThresholdNum").toInt();
    set.endGroup();

    set.beginGroup("PDisplay");
    AppConfig::PRadius = set.value("PRadius", AppConfig::PRadius).toDouble();
    AppConfig::Concentric_circle_spacing = set.value("Concentric_circle_spacing", AppConfig::Concentric_circle_spacing).toDouble();
    AppConfig::ShowOnce  = set.value("ShowOnce", AppConfig::ShowOnce).toBool();
    AppConfig::ShowTrack = set.value("ShowTrack", AppConfig::ShowTrack).toBool();
    AppConfig::DevLongitude = set.value("DevLongitude", AppConfig::DevLongitude).toDouble();
    AppConfig::DevLatitude = set.value("DevLatitude", AppConfig::DevLatitude).toDouble();
    AppConfig::DevHeight = set.value("DevHeight", AppConfig::DevHeight).toDouble();
    AppConfig::DevAzimuth = set.value("DevAzimuth", AppConfig::DevAzimuth).toDouble();
    //    AppConfig::dcu_gpsH = set.value("dcu_gpsH", AppConfig::dcu_gpsH).toDouble();
    AppConfig::DevPitch = set.value("DevPitch", AppConfig::DevPitch).toDouble();
    AppConfig::Near_H_delta = set.value("Near_H_delta", AppConfig::Near_H_delta).toInt();
    AppConfig::Far_H_delta = set.value("Far_H_delta", AppConfig::Far_H_delta).toInt();
    AppConfig::Near_AZ_delta = set.value("Near_AZ_delta", AppConfig::Near_AZ_delta).toInt();
    AppConfig::Far_AZ_delta = set.value("Far_AZ_delta", AppConfig::Far_AZ_delta).toInt();
    AppConfig::Near_EL_delta = set.value("Near_EL_delta", AppConfig::Near_EL_delta).toInt();
    AppConfig::Far_EL_delta = set.value("Far_EL_delta", AppConfig::Far_EL_delta).toInt();
    //
    AppConfig::R0_s = set.value("R0_s", AppConfig::R0_s).toInt();
    AppConfig::N_s = set.value("N_s", AppConfig::N_s).toInt();
    AppConfig::daita_R = set.value("daita_R", AppConfig::daita_R).toInt();
    AppConfig::R0_l = set.value("R0_l", AppConfig::R0_l).toInt();
    //
    // B-range values are intentionally not loaded from persistent storage;
    // they should default to their hard-coded initial values each run.
    // AppConfig::B_AZ_start = set.value("B_AZ_start", AppConfig::B_AZ_start).toInt();
    // AppConfig::B_AZ_stop = set.value("B_AZ_stop", AppConfig::B_AZ_stop).toInt();
    // AppConfig::B_dis_start = set.value("B_dis_start", AppConfig::B_dis_start).toInt();
    // AppConfig::B_dis_stop = set.value("B_dis_stop", AppConfig::B_dis_stop).toInt();

    AppConfig::Course = set.value("Course", AppConfig::Course).toBool();

    AppConfig::Track_azimuth_range = set.value("Track_azimuth_range", AppConfig::Track_azimuth_range).toFloat();
    AppConfig::Track_distance_range = set.value("Track_distance_range", AppConfig::Track_distance_range).toFloat();

    AppConfig::far_dear_split_dis = set.value("far_dear_split_dis", AppConfig::far_dear_split_dis).toInt();
    AppConfig::near_track_compensate_angle = set.value("near_track_compensate_angle", AppConfig::near_track_compensate_angle).toFloat();
    AppConfig::far_track_compensate_angle = set.value("far_track_compensate_angle", AppConfig::far_track_compensate_angle).toFloat();
    set.endGroup();

    set.beginGroup("TcpClientConfig");
    AppConfig::HexSendTcpClient = set.value("HexSendTcpClient", AppConfig::HexSendTcpClient).toBool();
    AppConfig::HexReceiveTcpClient = set.value("HexReceiveTcpClient", AppConfig::HexReceiveTcpClient).toBool();
    AppConfig::AsciiTcpClient = set.value("AsciiTcpClient", AppConfig::AsciiTcpClient).toBool();
    AppConfig::DebugTcpClient = set.value("DebugTcpClient", AppConfig::DebugTcpClient).toBool();
    AppConfig::AutoSendTcpClient = set.value("AutoSendTcpClient", AppConfig::AutoSendTcpClient).toBool();
    AppConfig::IntervalTcpClient = set.value("IntervalTcpClient", AppConfig::IntervalTcpClient).toInt();
    AppConfig::TcpBindIP = set.value("TcpBindIP", AppConfig::TcpBindIP).toString();
    AppConfig::TcpBindPort = set.value("TcpBindPort", AppConfig::TcpBindPort).toInt();
    AppConfig::TcpServerIP = set.value("TcpServerIP", AppConfig::TcpServerIP).toString();
    AppConfig::TcpServerPort = set.value("TcpServerPort", AppConfig::TcpServerPort).toInt();
    set.endGroup();

    set.beginGroup("TcpServerConfig");
    AppConfig::HexSendTcpServer = set.value("HexSendTcpServer", AppConfig::HexSendTcpServer).toBool();
    AppConfig::HexReceiveTcpServer = set.value("HexReceiveTcpServer", AppConfig::HexReceiveTcpServer).toBool();
    AppConfig::AsciiTcpServer = set.value("AsciiTcpServer", AppConfig::AsciiTcpServer).toBool();
    AppConfig::DebugTcpServer = set.value("DebugTcpServer", AppConfig::DebugTcpServer).toBool();
    AppConfig::AutoSendTcpServer = set.value("AutoSendTcpServer", AppConfig::AutoSendTcpServer).toBool();
    AppConfig::IntervalTcpServer = set.value("IntervalTcpServer", AppConfig::IntervalTcpServer).toInt();
    AppConfig::ForwardIP = set.value("ForwardIP", AppConfig::ForwardIP).toString();
    AppConfig::ForwardPort = set.value("ForwardPort", AppConfig::ForwardPort).toInt();
    AppConfig::SelectAllTcpServer = set.value("SelectAllTcpServer", AppConfig::SelectAllTcpServer).toBool();
    set.endGroup();

    set.beginGroup("UdpClientConfig");
    AppConfig::NetForward = set.value("NetForward", AppConfig::NetForward).toBool();
    AppConfig::AppProtocol = set.value("AppProtocol", AppConfig::AppProtocol).toInt();
    AppConfig::HexReceiveUdpClient = set.value("HexReceiveUdpClient", AppConfig::HexReceiveUdpClient).toBool();
    AppConfig::AsciiUdpClient = set.value("AsciiUdpClient", AppConfig::AsciiUdpClient).toBool();
    AppConfig::DebugUdpClient = set.value("DebugUdpClient", AppConfig::DebugUdpClient).toBool();
    AppConfig::AutoSendUdpClient = set.value("AutoSendUdpClient", AppConfig::AutoSendUdpClient).toBool();
    AppConfig::IntervalUdpClient = set.value("IntervalUdpClient", AppConfig::IntervalUdpClient).toInt();
    AppConfig::UdpBindIP = set.value("UdpBindIP", AppConfig::UdpBindIP).toString();
    AppConfig::UdpBindPort = set.value("UdpBindPort", AppConfig::UdpBindPort).toInt();
    AppConfig::UdpServerIP = set.value("UdpServerIP", AppConfig::UdpServerIP).toString();
    AppConfig::UdpServerPort = set.value("UdpServerPort", AppConfig::UdpServerPort).toInt();
    AppConfig::MulticastGroupIP = set.value("MulticastGroupIP", AppConfig::MulticastGroupIP).toString();
    set.endGroup();

    set.beginGroup("UdpServerConfig");
    AppConfig::HexSendUdpServer = set.value("HexSendUdpServer", AppConfig::HexSendUdpServer).toBool();
    AppConfig::HexReceiveUdpServer = set.value("HexReceiveUdpServer", AppConfig::HexReceiveUdpServer).toBool();
    AppConfig::AsciiUdpServer = set.value("AsciiUdpServer", AppConfig::AsciiUdpServer).toBool();
    AppConfig::DebugUdpServer = set.value("DebugUdpServer", AppConfig::DebugUdpServer).toBool();
    AppConfig::AutoSendUdpServer = set.value("AutoSendUdpServer", AppConfig::AutoSendUdpServer).toBool();
    AppConfig::IntervalUdpServer = set.value("IntervalUdpServer", AppConfig::IntervalUdpServer).toInt();
    AppConfig::UdpListenIP = set.value("UdpListenIP", AppConfig::UdpListenIP).toString();
    AppConfig::UdpListenPort = set.value("UdpListenPort", AppConfig::UdpListenPort).toInt();
    AppConfig::SelectAllUdpServer = set.value("SelectAllUdpServer", AppConfig::SelectAllUdpServer).toBool();
    set.endGroup();

    set.beginGroup("WebClientConfig");
    AppConfig::HexSendWebClient = set.value("HexSendWebClient", AppConfig::HexSendWebClient).toBool();
    AppConfig::HexReceiveWebClient = set.value("HexReceiveWebClient", AppConfig::HexReceiveWebClient).toBool();
    AppConfig::AsciiWebClient = set.value("AsciiWebClient", AppConfig::AsciiWebClient).toBool();
    AppConfig::DebugWebClient = set.value("DebugWebClient", AppConfig::DebugWebClient).toBool();
    AppConfig::AutoSendWebClient = set.value("AutoSendWebClient", AppConfig::AutoSendWebClient).toBool();
    AppConfig::IntervalWebClient = set.value("IntervalWebClient", AppConfig::IntervalWebClient).toInt();
    AppConfig::WebServerIP = set.value("WebServerIP", AppConfig::WebServerIP).toString();
    AppConfig::WebServerPort = set.value("WebServerPort", AppConfig::WebServerPort).toInt();
    set.endGroup();

    set.beginGroup("WebServerConfig");
    AppConfig::HexSendWebServer = set.value("HexSendWebServer", AppConfig::HexSendWebServer).toBool();
    AppConfig::HexReceiveWebServer = set.value("HexReceiveWebServer", AppConfig::HexReceiveWebServer).toBool();
    AppConfig::AsciiWebServer = set.value("AsciiWebServer", AppConfig::AsciiWebServer).toBool();
    AppConfig::DebugWebServer = set.value("DebugWebServer", AppConfig::DebugWebServer).toBool();
    AppConfig::AutoSendWebServer = set.value("AutoSendWebServer", AppConfig::AutoSendWebServer).toBool();
    AppConfig::IntervalWebServer = set.value("IntervalWebServer", AppConfig::IntervalWebServer).toInt();
    AppConfig::WebListenIP = set.value("WebListenIP", AppConfig::WebListenIP).toString();
    AppConfig::WebListenPort = set.value("WebListenPort", AppConfig::WebListenPort).toInt();
    AppConfig::SelectAllWebServer = set.value("SelectAllWebServer", AppConfig::SelectAllWebServer).toBool();
    set.endGroup();

    //配置文件不存在或者不全则重新生成
    if (!checkIniFile(AppConfig::ConfigFile)) {
        writeConfig();
        return;
    }
}

void AppConfig::writeConfig()
{
    QSettings set(AppConfig::ConfigFile, QSettings::IniFormat);

    set.beginGroup("AppConfig");
    set.setValue("CurrentIndex", AppConfig::CurrentIndex);
    set.setValue("LearnPointNum", AppConfig::LearnPointNum);
    set.setValue("TransmitThresholdNum", AppConfig::TransmitThresholdNum);
    set.endGroup();

    set.beginGroup("PDisplay");
    set.setValue("PRadius", AppConfig::PRadius);
    set.setValue("Concentric_circle_spacing", AppConfig::Concentric_circle_spacing);
    set.setValue("ShowOnce", AppConfig::ShowOnce);
    set.setValue("ShowTrack", AppConfig::ShowTrack);
    set.setValue("DevLongitude", AppConfig::DevLongitude);
    set.setValue("DevLatitude", AppConfig::DevLatitude);
    set.setValue("DevHeight", AppConfig::DevHeight);
    set.setValue("DevAzimuth", AppConfig::DevAzimuth);
    //    set.setValue("dcu_gpsH", AppConfig::dcu_gpsH);
    set.setValue("DevPitch", AppConfig::DevPitch);
    set.setValue("Near_H_delta", AppConfig::Near_H_delta);
    set.setValue("Far_H_delta", AppConfig::Far_H_delta);
    set.setValue("Near_AZ_delta", AppConfig::Near_AZ_delta);
    set.setValue("Far_AZ_delta", AppConfig::Far_AZ_delta);
    set.setValue("Near_EL_delta", AppConfig::Near_EL_delta);
    set.setValue("Far_EL_delta", AppConfig::Far_EL_delta);

    set.setValue("R0_s", AppConfig::R0_s);
    set.setValue("N_s", AppConfig::N_s);
    set.setValue("daita_R", AppConfig::daita_R);
    set.setValue("R0_l", AppConfig::R0_l);
    //
    // B-range values are not written to configuration to prevent persistence across launches
    // set.setValue("B_AZ_start", AppConfig::B_AZ_start);
    // set.setValue("B_AZ_stop", AppConfig::B_AZ_stop);
    // set.setValue("B_dis_start", AppConfig::B_dis_start);
    // set.setValue("B_dis_stop", AppConfig::B_dis_stop);

    set.setValue("Course", AppConfig::Course);

    set.setValue("Track_azimuth_range", AppConfig::Track_azimuth_range);
    set.setValue("Track_distance_range", AppConfig::Track_distance_range);

    set.setValue("far_dear_split_dis", AppConfig::far_dear_split_dis);
    set.setValue("near_track_compensate_angle", AppConfig::near_track_compensate_angle);
    set.setValue("far_track_compensate_angle", AppConfig::far_track_compensate_angle);
    set.endGroup();

    set.beginGroup("TcpClientConfig");
    set.setValue("HexSendTcpClient", AppConfig::HexSendTcpClient);
    set.setValue("HexReceiveTcpClient", AppConfig::HexReceiveTcpClient);
    set.setValue("DebugTcpClient", AppConfig::DebugTcpClient);
    set.setValue("AutoSendTcpClient", AppConfig::AutoSendTcpClient);
    set.setValue("IntervalTcpClient", AppConfig::IntervalTcpClient);
    set.setValue("TcpBindIP", AppConfig::TcpBindIP);
    set.setValue("TcpBindPort", AppConfig::TcpBindPort);
    set.setValue("TcpServerIP", AppConfig::TcpServerIP);
    set.setValue("TcpServerPort", AppConfig::TcpServerPort);
    set.endGroup();

    set.beginGroup("TcpServerConfig");
    set.setValue("HexSendTcpServer", AppConfig::HexSendTcpServer);
    set.setValue("HexReceiveTcpServer", AppConfig::HexReceiveTcpServer);
    set.setValue("DebugTcpServer", AppConfig::DebugTcpServer);
    set.setValue("AutoSendTcpServer", AppConfig::AutoSendTcpServer);
    set.setValue("IntervalTcpServer", AppConfig::IntervalTcpServer);
    set.setValue("ForwardIP", AppConfig::ForwardIP);
    set.setValue("ForwardPort", AppConfig::ForwardPort);
    set.setValue("SelectAllTcpServer", AppConfig::SelectAllTcpServer);
    set.endGroup();

    set.beginGroup("UdpClientConfig");
    set.setValue("NetForward", AppConfig::NetForward);
    set.setValue("AppProtocol", AppConfig::AppProtocol);
    set.setValue("HexReceiveUdpClient", AppConfig::HexReceiveUdpClient);
    set.setValue("DebugUdpClient", AppConfig::DebugUdpClient);
    set.setValue("AutoSendUdpClient", AppConfig::AutoSendUdpClient);
    set.setValue("IntervalUdpClient", AppConfig::IntervalUdpClient);
    set.setValue("UdpBindIP", AppConfig::UdpBindIP);
    set.setValue("UdpBindPort", AppConfig::UdpBindPort);
    set.setValue("UdpServerIP", AppConfig::UdpServerIP);
    set.setValue("UdpServerPort", AppConfig::UdpServerPort);
    set.setValue("MulticastGroupIP", AppConfig::MulticastGroupIP);
    set.endGroup();

    set.beginGroup("UdpServerConfig");
    set.setValue("HexSendUdpServer", AppConfig::HexSendUdpServer);
    set.setValue("HexReceiveUdpServer", AppConfig::HexReceiveUdpServer);
    set.setValue("DebugUdpServer", AppConfig::DebugUdpServer);
    set.setValue("AutoSendUdpServer", AppConfig::AutoSendUdpServer);
    set.setValue("IntervalUdpServer", AppConfig::IntervalUdpServer);
    set.setValue("UdpListenIP", AppConfig::UdpListenIP);
    set.setValue("UdpListenPort", AppConfig::UdpListenPort);
    set.setValue("SelectAllUdpServer", AppConfig::SelectAllUdpServer);
    set.endGroup();

    set.beginGroup("WebClientConfig");
    set.setValue("HexSendWebClient", AppConfig::HexSendWebClient);
    set.setValue("HexReceiveWebClient", AppConfig::HexReceiveWebClient);
    set.setValue("DebugWebClient", AppConfig::DebugWebClient);
    set.setValue("AutoSendWebClient", AppConfig::AutoSendWebClient);
    set.setValue("IntervalWebClient", AppConfig::IntervalWebClient);
    set.setValue("WebServerIP", AppConfig::WebServerIP);
    set.setValue("WebServerPort", AppConfig::WebServerPort);
    set.endGroup();

    set.beginGroup("WebServerConfig");
    set.setValue("HexSendWebServer", AppConfig::HexSendWebServer);
    set.setValue("HexReceiveWebServer", AppConfig::HexReceiveWebServer);
    set.setValue("DebugWebServer", AppConfig::DebugWebServer);
    set.setValue("AutoSendWebServer", AppConfig::AutoSendWebServer);
    set.setValue("IntervalWebServer", AppConfig::IntervalWebServer);
    set.setValue("WebListenIP", AppConfig::WebListenIP);
    set.setValue("WebListenPort", AppConfig::WebListenPort);
    set.setValue("SelectAllWebServer", AppConfig::SelectAllWebServer);
    set.endGroup();
}

bool AppConfig::checkIniFile(const QString &iniFile)
{
    //如果配置文件大小为0,则以初始值继续运行,并生成配置文件
    QFile file(iniFile);
    if (file.size() == 0) {
        return false;
    }

    //如果配置文件不完整,则以初始值继续运行,并生成配置文件
    if (file.open(QFile::ReadOnly)) {
        bool ok = true;
        while (!file.atEnd()) {
            QString line = file.readLine();
            line.replace("\r", "");
            line.replace("\n", "");
            QStringList list = line.split("=");

            if (list.count() == 2) {
                if (list.at(1) == "") {
                    //qDebug() << "ini node no value" << list.at(0);
                    ok = false;
                    break;
                }
            }
        }

        if (!ok) {
            return false;
        }
    } else {
        return false;
    }

    return true;
}
