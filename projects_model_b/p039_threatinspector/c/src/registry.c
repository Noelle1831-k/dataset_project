#include "common.h"

static int kind_index(const char *kind) {
    for (int i = 0; KIND_VALUES[i] != NULL; i += 1) {
        if (strcmp(kind, KIND_VALUES[i]) == 0) return i;
    }
    return -1;
}

static int verdict_index(const char *verdict) {
    for (int i = 0; VERDICT_VALUES[i] != NULL; i += 1) {
        if (strcmp(verdict, VERDICT_VALUES[i]) == 0) return i;
    }
    return -1;
}

static void adjust(Registry *reg, const ThreatRecord *record, int delta) {
    const int kind = kind_index(record->kind);
    const int verdict = verdict_index(record->verdict);
    if (kind >= 0) reg->kind_counts[kind] += delta;
    if (verdict >= 0) reg->verdict_counts[verdict] += delta;
    reg->alerts += dom_is_alert(record) ? delta : 0;
}

static int by_id(const void *left, const void *right) {
    const ThreatRecord *a = (const ThreatRecord *)left;
    const ThreatRecord *b = (const ThreatRecord *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_count(const Registry *reg) {
    return reg->count;
}

bool reg_contains(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->records[i].id, id) == 0) return true;
    }
    return false;
}

const ThreatRecord *reg_get(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->records[i].id, id) == 0) return &reg->records[i];
    }
    return NULL;
}

StatusCode reg_insert(Registry *reg, const ThreatRecord *record) {
    if (reg_contains(reg, record->id)) return ST_DUPLICATE;
    if (reg->count >= MAX_RECORDS) return ST_CAPACITY;
    reg->records[reg->count] = *record;
    adjust(reg, record, 1);
    reg->count += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const ThreatRecord *record) {
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->records[i].id, record->id) == 0) {
            adjust(reg, &reg->records[i], -1);
            reg->records[i] = *record;
            adjust(reg, record, 1);
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_remove(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->records[i].id, id) == 0) {
            adjust(reg, &reg->records[i], -1);
            for (int j = i; j + 1 < reg->count; j += 1) {
                reg->records[j] = reg->records[j + 1];
            }
            reg->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

int reg_copy_ordered(const Registry *reg, ThreatRecord *out) {
    for (int i = 0; i < reg->count; i += 1) out[i] = reg->records[i];
    qsort(out, (size_t)reg->count, sizeof(ThreatRecord), by_id);
    return reg->count;
}

void reg_restore(Registry *reg, const ThreatRecord *records, int count) {
    reg->count = 0;
    memset(reg->kind_counts, 0, sizeof(reg->kind_counts));
    memset(reg->verdict_counts, 0, sizeof(reg->verdict_counts));
    reg->alerts = 0;
    for (int i = 0; i < count; i += 1) {
        reg->records[reg->count] = records[i];
        adjust(reg, &records[i], 1);
        reg->count += 1;
    }
}

StatusCode reg_snapshot(const Registry *reg, Snapshot *out) {
    out->records = NULL;
    out->count = reg->count;
    if (reg->count == 0) return ST_OK;
    ThreatRecord *copy = (ThreatRecord *)malloc(
        sizeof(ThreatRecord) * (size_t)reg->count);
    if (copy == NULL) {
        out->count = 0;
        return ST_CAPACITY;
    }
    for (int i = 0; i < reg->count; i += 1) copy[i] = reg->records[i];
    out->records = copy;
    return ST_OK;
}
