#include "common.hpp"

using namespace std;

namespace engine {

i64 clampValue(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

bool isDeviceType(const string &type) {
    return type == "laptop" || type == "mobile" || type == "server";
}

void recompute(Device &device) {
    i64 penalty = clampValue(PENALTY_PER_SEV * device.sevSum, 0, PENALTY_CAP);
    i64 base = (POSTURE_MAX - device.posture) * 100;
    device.risk = clampValue(base + penalty, 0, RISK_MAX);
    device.blocked = device.risk >= QUARANTINE_RISK ? 1 : 0;
}

Device createDevice(const string &devId, const string &devType, i64 posture, i64 seq) {
    Device device;
    device.devId = devId;
    device.devType = devType;
    device.posture = posture;
    device.sevSum = 0;
    device.threats = 0;
    device.risk = 0;
    device.blocked = 0;
    device.seq = seq;
    recompute(device);
    return device;
}

void applyPosture(Device &device, i64 posture, i64 seq) {
    device.posture = posture;
    device.seq = seq;
    recompute(device);
}

void applyThreat(Device &device, i64 sev, i64 seq) {
    device.sevSum += sev;
    device.threats += 1;
    device.seq = seq;
    recompute(device);
}

}  // namespace engine
