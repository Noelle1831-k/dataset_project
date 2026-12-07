#include "app.h"

long long analytics_score(const Asset *asset) {
    return asset->risk * 10 + asset->threat_points +
           asset->max_severity * 5 + asset->drift * 20;
}

int analytics_max_risk(const Store *store) {
    int maximum = 0;
    size_t index;
    for (index = 0; index < store->asset_count; index += 1) {
        const Asset *asset = &store->assets[index];
        if ((int)asset->risk > maximum) {
            maximum = (int)asset->risk;
        }
    }
    return maximum;
}

void report_stats(const Store *store, int argc, char **argv, FILE *out) {
    long long total_risk = 0;
    long long total_findings = 0;
    long long total_drift = 0;
    long long tampered = 0;
    long long clean = 0;
    size_t index;
    (void)argv;
    if (argc != 0) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    for (index = 0; index < store->asset_count; index += 1) {
        const Asset *asset = &store->assets[index];
        total_risk += asset->risk;
        total_findings += asset->findings;
        total_drift += asset->drift;
        if (asset->tampered == 1) {
            tampered += 1;
        }
        if (asset->findings == 0 && asset->drift == 0) {
            clean += 1;
        }
    }
    long long average = 0;
    if (store->asset_count > 0) {
        average = total_risk / (long long)store->asset_count;
    }
    fprintf(out, "STATS assets=%zu findings=%lld alerts=%zu avgRisk=%lld maxRisk=%d drift=%lld tampered=%lld clean=%lld\n",
            store->asset_count, total_findings, store->alert_count, average,
            analytics_max_risk(store), total_drift, tampered, clean);
}

void report_alerts(const Store *store, int argc, char **argv, FILE *out) {
    long long limit = 0;
    if (argc != 1) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (!parse_int(argv[0], 0, 1000, &limit)) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    size_t chosen = 0;
    if (limit < (long long)store->alert_count) {
        chosen = (size_t)limit;
    } else {
        chosen = store->alert_count;
    }
    fprintf(out, "ALERTS %zu\n", chosen);
    size_t index = store->alert_count;
    size_t emitted = 0;
    while (index > 0 && emitted < chosen) {
        index -= 1;
        const Alert *alert = &store->alerts[index];
        fprintf(out, "ALERT %d %s %d %lld %s\n", alert->alert_id, alert->kind,
                alert->asset_id, alert->severity, alert->detail);
        emitted += 1;
    }
}
