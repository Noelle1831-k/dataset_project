#include "common.h"

FileRecord dom_make_record(const char *id, const char *path, const char *lang, int64_t lines) {
    FileRecord record;
    memset(&record, 0, sizeof(record));
    snprintf(record.file_id, sizeof(record.file_id), "%s", id);
    snprintf(record.path, sizeof(record.path), "%s", path);
    snprintf(record.lang, sizeof(record.lang), "%s", lang);
    record.lines = lines;
    record.score = -1;
    snprintf(record.grade, sizeof(record.grade), "-");
    snprintf(record.status, sizeof(record.status), "PENDING");
    return record;
}

FileRecord dom_clone(const FileRecord *record) {
    FileRecord copy = *record;
    return copy;
}

const char *dom_grade_for(int64_t score) {
    if (score >= 9300) {
        return "A";
    }
    if (score >= 8500) {
        return "B";
    }
    if (score >= 7500) {
        return "C";
    }
    if (score >= 6000) {
        return "D";
    }
    return "F";
}

const char *dom_status_for(int64_t score, int64_t indent, int64_t naming,
                           int64_t unused, int64_t docs) {
    if (indent == 0 && naming == 0 && unused == 0 && docs == 0) {
        return "CLEAN";
    }
    if (score < 7000) {
        return "BLOCK";
    }
    return "REVIEW";
}

void dom_apply_audit(FileRecord *record, const int64_t counts[4]) {
    record->indent = counts[0];
    record->naming = counts[1];
    record->unused = counts[2];
    record->docs = counts[3];
    int64_t weighted = record->indent * 12 + record->naming * 18
                     + record->unused * 25 + record->docs * 30;
    int64_t penalty = (weighted * 100) / record->lines;
    if (penalty > 10000) {
        penalty = 10000;
    }
    record->score = 10000 - penalty;
    snprintf(record->grade, sizeof(record->grade), "%s", dom_grade_for(record->score));
    snprintf(record->status, sizeof(record->status), "%s",
             dom_status_for(record->score, record->indent, record->naming,
                            record->unused, record->docs));
    record->audits++;
}
