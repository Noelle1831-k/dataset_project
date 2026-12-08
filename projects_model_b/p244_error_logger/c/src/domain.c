#include "common.h"

bool dom_valid_severity(const char *value) {
    return strcmp(value, "LOW") == 0 || strcmp(value, "MEDIUM") == 0 ||
           strcmp(value, "HIGH") == 0 || strcmp(value, "CRITICAL") == 0;
}

bool dom_valid_status(const char *value) {
    return strcmp(value, "OPEN") == 0 || strcmp(value, "RESOLVED") == 0;
}

int64_t dom_severity_points(const char *value) {
    if (strcmp(value, "LOW") == 0) return 1000;
    if (strcmp(value, "MEDIUM") == 0) return 2500;
    if (strcmp(value, "HIGH") == 0) return 4500;
    if (strcmp(value, "CRITICAL") == 0) return 7000;
    return 0;
}

int64_t dom_risk_score(const ErrorRecord *record, int64_t tick) {
    int64_t age = tick - record->created;
    int64_t occurrence_points;
    int64_t age_points;
    int64_t total;
    if (age < 0) {
        age = 0;
    }
    occurrence_points = (record->occurrences < 50 ? record->occurrences : 50) * 50;
    age_points = (age < 100 ? age : 100) * 10;
    total = dom_severity_points(record->severity) + occurrence_points + age_points;
    if (total < 0) {
        return 0;
    }
    return total <= 10000 ? total : 10000;
}

const char *dom_risk_band(int64_t score) {
    if (score >= 7000) return "SEVERE";
    if (score >= 4500) return "ELEVATED";
    return "NORMAL";
}

void dom_make_record(ErrorRecord *record, const char *id, const char *project,
                     const char *module, const char *severity, int64_t occurrences,
                     const char *msg, int64_t tick) {
    memset(record, 0, sizeof(*record));
    snprintf(record->id, sizeof(record->id), "%s", id);
    snprintf(record->project, sizeof(record->project), "%s", project);
    snprintf(record->module, sizeof(record->module), "%s", module);
    snprintf(record->severity, sizeof(record->severity), "%s", severity);
    snprintf(record->status, sizeof(record->status), "%s", "OPEN");
    snprintf(record->msg, sizeof(record->msg), "%s", msg);
    record->occurrences = occurrences;
    record->created = tick;
    record->updated = tick;
}
