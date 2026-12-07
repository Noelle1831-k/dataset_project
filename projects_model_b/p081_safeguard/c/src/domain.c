#include "common.h"

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

bool dom_is_type(const char *dev_type) {
    return strcmp(dev_type, "laptop") == 0 || strcmp(dev_type, "mobile") == 0 ||
           strcmp(dev_type, "server") == 0;
}

void dom_recompute(Device *device) {
    int64_t penalty = dom_clamp(260 * device->sev_sum, 0, 4000);
    int64_t base = (100 - device->posture) * 100;
    device->risk = dom_clamp(base + penalty, 0, 10000);
    device->blocked = device->risk >= 7000 ? 1 : 0;
}

Device dom_create(const char *dev_id, const char *dev_type, int64_t posture, int64_t seq) {
    Device device;
    memset(&device, 0, sizeof(device));
    memcpy(device.dev_id, dev_id, strlen(dev_id) + 1);
    memcpy(device.dev_type, dev_type, strlen(dev_type) + 1);
    device.posture = posture;
    device.sev_sum = 0;
    device.threats = 0;
    device.risk = 0;
    device.blocked = 0;
    device.seq = seq;
    dom_recompute(&device);
    return device;
}

void dom_apply_posture(Device *device, int64_t posture, int64_t seq) {
    device->posture = posture;
    device->seq = seq;
    dom_recompute(device);
}

void dom_apply_threat(Device *device, int64_t sev, int64_t seq) {
    device->sev_sum += sev;
    device->threats += 1;
    device->seq = seq;
    dom_recompute(device);
}
