#include "common.h"

int64_t dom_coverage_bps(int64_t covered, int64_t total) {
    if (total <= 0) {
        return 0;
    }
    return covered * BPS_SCALE / total;
}

const char *dom_heat_for(int64_t bps) {
    if (bps < 5000) {
        return "CRITICAL";
    }
    if (bps < 7000) {
        return "LOW";
    }
    if (bps < 8500) {
        return "MODERATE";
    }
    return "HIGH";
}

bool dom_build_record(const char *file_id, const char *path, int64_t total,
                      int64_t covered, FileRecord *record) {
    if (file_id[0] == '\0' || path[0] == '\0') {
        return false;
    }
    if (total < 1 || total > MAX_TOTAL || covered < 0 || covered > total) {
        return false;
    }
    memset(record, 0, sizeof(*record));
    text_copy(record->file_id, sizeof(record->file_id), file_id);
    text_copy(record->path, sizeof(record->path), path);
    record->total = total;
    record->covered = covered;
    record->bps = dom_coverage_bps(covered, total);
    text_copy(record->heat, sizeof(record->heat), dom_heat_for(record->bps));
    return true;
}

bool dom_replace_measurements(const FileRecord *record, int64_t total,
                              int64_t covered, FileRecord *updated) {
    return dom_build_record(record->file_id, record->path, total, covered, updated);
}

bool dom_is_valid_record(const FileRecord *record) {
    if (record->file_id[0] == '\0' || record->path[0] == '\0') {
        return false;
    }
    if (record->total < 1 || record->covered < 0 || record->covered > record->total) {
        return false;
    }
    int64_t expected = dom_coverage_bps(record->covered, record->total);
    return record->bps == expected && strcmp(record->heat, dom_heat_for(expected)) == 0;
}
