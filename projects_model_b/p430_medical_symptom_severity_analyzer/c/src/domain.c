#include "common.h"
Record dom_clone(const Record *record) {
    Record copy;
    memcpy(copy.rid, record->rid, sizeof(copy.rid));
    memcpy(copy.symptom, record->symptom, sizeof(copy.symptom));
    copy.severity = record->severity;
    copy.day = record->day;
    copy.revisions = record->revisions;
    return copy;
}
int dom_valid(const Record *record) {
    return record->rid[0] != '\0' && record->symptom[0] != '\0' &&
           record->severity >= MIN_SEVERITY && record->severity <= MAX_SEVERITY &&
           record->day >= DAY_MIN && record->day <= DAY_MAX;
}
int dom_adjust(Record *record, int64_t severity) {
    if (severity < MIN_SEVERITY || severity > MAX_SEVERITY) return 0;
    record->severity = severity;
    record->revisions += 1;
    return 1;
}
