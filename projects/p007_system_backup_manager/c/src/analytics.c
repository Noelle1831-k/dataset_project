#include "app.h"

long long stored_bytes(long long logical, int ratio) {
    return (logical * (long long)(100 - ratio)) / 100;
}

long long savings_of(long long logical, long long stored) {
    if (logical <= stored) {
        return 0;
    }
    return logical - stored;
}

long long compression_gain(long long size, int ratio) {
    long long packed = stored_bytes(size, ratio);
    return size - packed;
}

long long restore_cost(const Snapshot *snaps, int count, int sid) {
    if (sid < 1 || sid > count) {
        return -1;
    }
    int index = sid - 1;
    long long cost = snaps[index].logical;
    int cursor = index - 1;
    while (cursor >= 0) {
        const Snapshot *prev = &snaps[cursor];
        if (strcmp(prev->kind, "incr") == 0) {
            cost += prev->stored;
            cursor -= 1;
            continue;
        }
        break;
    }
    return cost;
}

long long checksum(long long cost, long long logical) {
    return (cost * 31 + logical) % MOD_CHECKSUM;
}

void volume_totals(const Volume *vol, long long *logical, long long *stored) {
    long long sum_logic = 0;
    long long sum_store = 0;
    for (int i = 0; i < vol->snap_count; i += 1) {
        sum_logic += vol->snaps[i].logical;
        sum_store += vol->snaps[i].stored;
    }
    *logical = sum_logic;
    *stored = sum_store;
}

long long volume_savings(const Volume *vol) {
    long long logical = 0;
    long long stored = 0;
    volume_totals(vol, &logical, &stored);
    return logical - stored;
}

void vault_totals(Volume **vols, int n, long long *logical, long long *stored) {
    long long sum_logic = 0;
    long long sum_store = 0;
    for (int i = 0; i < n; i += 1) {
        long long part_logic = 0;
        long long part_store = 0;
        volume_totals(vols[i], &part_logic, &part_store);
        sum_logic += part_logic;
        sum_store += part_store;
    }
    *logical = sum_logic;
    *stored = sum_store;
}

void volume_line(const Volume *vol, const Volume *best, char *buffer, size_t size) {
    long long logical = 0;
    long long stored = 0;
    volume_totals(vol, &logical, &stored);
    const char *mark = "-";
    if (best != NULL && strcmp(vol->vid, best->vid) == 0) {
        mark = "*";
    }
    snprintf(buffer, size, "  %s name=%s comp=%d snaps=%d logical=%lld saving=%lld %s",
             vol->vid, vol->name, vol->comp, vol->snap_count, logical,
             logical - stored, mark);
}
