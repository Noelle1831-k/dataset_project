#include "common.hpp"
using namespace std;
using namespace engine;
Record engine::clone_record(const Record& record) {
  Record copy;
  copy.rid = record.rid;
  copy.symptom = record.symptom;
  copy.severity = record.severity;
  copy.day = record.day;
  copy.revisions = record.revisions;
  return copy;
}
bool engine::valid_record(const Record& record) {
  return !record.rid.empty() && !record.symptom.empty() &&
    record.severity >= MIN_SEVERITY && record.severity <= MAX_SEVERITY &&
    record.day >= DAY_MIN && record.day <= DAY_MAX;
}
bool engine::adjust_severity(Record& record, i64 severity) {
  if (severity < MIN_SEVERITY || severity > MAX_SEVERITY) return false;
  record.severity = severity;
  record.revisions += 1;
  return true;
}
