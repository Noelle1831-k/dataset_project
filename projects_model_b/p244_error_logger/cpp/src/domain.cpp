#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace engine {

const Lines &severity_names() {
    static const Lines names = {"LOW", "MEDIUM", "HIGH", "CRITICAL"};
    return names;
}

bool valid_severity(const string &value) {
    const Lines &names = severity_names();
    return find(names.begin(), names.end(), value) != names.end();
}

bool valid_status(const string &value) {
    return value == "OPEN" || value == "RESOLVED";
}

i64 severity_points(const string &value) {
    if (value == "LOW") return 1000;
    if (value == "MEDIUM") return 2500;
    if (value == "HIGH") return 4500;
    if (value == "CRITICAL") return 7000;
    return 0;
}

i64 risk_score(const Record &record, i64 tick) {
    i64 age = tick - record.created;
    if (age < 0) age = 0;
    const i64 occurrence_points = min<i64>(record.occurrences, 50) * 50;
    const i64 age_points = min<i64>(age, 100) * 10;
    const i64 total = severity_points(record.severity) + occurrence_points + age_points;
    if (total < 0) return 0;
    return total <= 10000 ? total : 10000;
}

string risk_band(i64 score) {
    if (score >= 7000) return "SEVERE";
    if (score >= 4500) return "ELEVATED";
    return "NORMAL";
}

Record make_record(const string &id, const string &project, const string &module,
                   const string &severity, i64 occurrences, const string &msg, i64 tick) {
    Record record;
    record.id = id;
    record.project = project;
    record.module = module;
    record.severity = severity;
    record.status = "OPEN";
    record.msg = msg;
    record.occurrences = occurrences;
    record.created = tick;
    record.updated = tick;
    return record;
}

}  // namespace engine
