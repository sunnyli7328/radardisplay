#ifndef COMMON_H
#define COMMON_H

#include <QDateTime>
#include <QLineEdit>
#include <QtEndian>
#include <QMetaProperty>
#define MAX_TARGET_NUM			100		//最大目标个数
#define MAX_PERIOD_CPI_NUM     	200		//一个扫描周期最多CPI个数

#define MAX_SEARCH_DOT_NUM		1000	//最大目标个数

#define BUF_SIZE_1MB 			(1024*1024)
#define BUF_SIZE_16MB 			(16*1024*1024)
#define BUF_SIZE_64MB 			(64*1024*1024)
#define BUF_SIZE_96MB 			(96*1024*1024)

#define OUT_PKG_SIZE			2048

#pragma pack(push)
#pragma pack(1)

typedef struct
{
    uint16_t  tag;
    uint16_t  len;
    uint16_t  dest;
    uint16_t  source;
    uint8_t   m_type;
    uint8_t   s_type;
    uint16_t  number;
    uint32_t  time;
}FromRadar_head;			//指挥控制系统与探测雷达通信


typedef struct
{
    uint16_t  tag;
    uint16_t  len;
    uint16_t  dest;
    uint16_t  source;
    uint8_t   m_type;
    uint8_t   s_type;
    uint16_t  number;
    uint32_t  time;
}ToRadar_head;			//指挥控制系统与探测雷达通信

typedef struct
{
    uint16_t  tag;
}ToRadar_tail;			//指挥控制系统与探测雷达通信



#pragma pack()

uint CheckSum(uint* p, int len);

uint BDTimeToUTCTime(uint millisecondBD);

qint64 gpsToUtcTimestamp(const qint64 gpsMillis);

qint64 gpsToUtcTimestampMs(const qint64 gpsMillis);

QDateTime gpsToLocalDataTime(const qint64 gpsMillis);

char calculateNmeaChecksum(const QByteArray &sentence);

// #define R0_s 10
// #define N_s  10
// #define daita_R 10
// #define R0_l 10
// int getR(int n);

#endif // COMMON_H
