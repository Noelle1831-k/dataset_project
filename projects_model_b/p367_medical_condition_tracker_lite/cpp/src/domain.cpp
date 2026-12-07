#include "common.hpp"

using namespace std;
using namespace engine;

string engine::band_for(i64 severity) {
    if (severity >= 7) {
        return "HIGH";
    }
    if (severity >= 4) {
        return "MODERATE";
    }
    return "LOW";
}

Condition engine::clone_condition(const Condition &source) {
    return source;
}

bool engine::build_condition(const string &id, const string &name, i64 severity,
                             i64 duration, Condition &out) {
    if (id.empty() || name.empty() || severity < 1 || severity > 10 || duration < 0 ||
        duration > 3650) {
        return false;
    }
    Condition built;
    built.id = id;
    built.name = name;
    built.severity = severity;
    built.duration = duration;
    built.updates = 0;
    out = built;
    return true;
}

bool engine::add_symptom(Condition &condition, const string &name, i64 severity, i64 minutes) {
    if (static_cast<int>(condition.symptoms.size()) >= kMaxSymptoms) {
        return false;
    }
    condition.symptoms.push_back({name, severity, minutes});
    return true;
}

i64 engine::symptom_severity_sum(const Condition &condition) {
    i64 total = 0;
    for (const Symptom &item : condition.symptoms) {
        total += item.severity;
    }
    return total;
}

i64 engine::symptom_minutes_sum(const Condition &condition) {
    i64 total = 0;
    for (const Symptom &item : condition.symptoms) {
        total += item.minutes;
    }
    return total;
}

i64 engine::avg_symptom_x100(const Condition &condition) {
    if (condition.symptoms.empty()) {
        return 0;
    }
    return symptom_severity_sum(condition) * 100 /
           static_cast<i64>(condition.symptoms.size());
}

i64 engine::burden(const Condition &condition) {
    return condition.severity * 100 + condition.duration * 2 +
           static_cast<i64>(condition.symptoms.size()) * 25 +
           symptom_severity_sum(condition) * 10 + symptom_minutes_sum(condition) / 10;
}
