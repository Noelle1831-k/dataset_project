#include "common.h"

#define MAX_RISK 10000
#define AUTO_QUARANTINE 8500
#define ALERT_RISK 9000

Threat dom_make(const char *id, const char *zone, int64_t risk) {
    Threat item;
    memset(&item, 0, sizeof(item));
    snprintf(item.id, sizeof(item.id), "%s", id);
    snprintf(item.zone, sizeof(item.zone), "%s", zone);
    item.risk = risk;
    return item;
}

Snapshot dom_capture(const Threat *item) {
    Snapshot snap;
    snap.exists = item != NULL;
    if (snap.exists) {
        snap.value = *item;
    } else {
        memset(&snap.value, 0, sizeof(snap.value));
    }
    return snap;
}

const char *dom_status(const Threat *item) {
    return item->quarantined ? "QUARANTINED" : "ACTIVE";
}

bool dom_qtrigger(int64_t risk) {
    return risk >= AUTO_QUARANTINE;
}

bool dom_alert(int64_t risk) {
    return risk >= ALERT_RISK;
}

bool dom_valid(const Threat *item) {
    return item->risk >= 0 && item->risk <= MAX_RISK &&
           item->threats >= 0 && item->scans >= 0;
}
