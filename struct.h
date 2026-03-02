#ifndef TARGET_H
#define TARGET_H

struct Target {
    int id;
    double azimuth;  // 方位角 (0-360°)
    double range; // 距离 (0-100 归一化)
};

#endif
