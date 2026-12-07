#include "common.h"

int64_t srch_count(const JrLog *log, const char *field, const char *value) {
    int64_t hits = 0;
    int i;
    for (i = 0; i < log->entryCount; i++) {
        const JrEntry *entry = &log->entries[i];
        if (strcmp(field, "kind") == 0 && strcmp(entry->kind, value) == 0) {
            hits++;
        } else if (strcmp(field, "team") == 0 && strcmp(entry->team, value) == 0) {
            hits++;
        } else if (strcmp(field, "mode") == 0 && strcmp(entry->mode, value) == 0) {
            hits++;
        }
    }
    return hits;
}

int64_t srch_range(const JrLog *log, int64_t low, int64_t high) {
    int64_t hits = 0;
    int i;
    for (i = 0; i < log->entryCount; i++) {
        if (log->entries[i].tick >= low && log->entries[i].tick <= high) {
            hits++;
        }
    }
    return hits;
}

bool srch_matches(const char *field, const char *value, const RegIndex *reg) {
    if (strcmp(field, "team") == 0) {
        return reg_has(reg, value);
    }
    if (strcmp(field, "mode") == 0) {
        return strcmp(value, "LENIENT") == 0 || strcmp(value, "STANDARD") == 0 ||
               strcmp(value, "STRICT") == 0;
    }
    if (strcmp(field, "kind") == 0) {
        return strcmp(value, "FLAG") == 0 || strcmp(value, "STEP") == 0 ||
               strcmp(value, "INIT") == 0 || strcmp(value, "UNDO") == 0;
    }
    return false;
}
