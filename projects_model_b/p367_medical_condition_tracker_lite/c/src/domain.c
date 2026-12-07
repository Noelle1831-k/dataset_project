#include "common.h"

const char *dom_band(int64_t severity) {
    if (severity >= 7) {
        return "HIGH";
    }
    if (severity >= 4) {
        return "MODERATE";
    }
    return "LOW";
}

void dom_clone(const Condition *source, Condition *out) {
    memcpy(out, source, sizeof(Condition));
}

bool dom_build(const char *id, const char *name, int64_t severity, int64_t duration,
               Condition *out) {
    if (id == NULL || name == NULL || id[0] == '\0' || name[0] == '\0') {
        return false;
    }
    if (severity < 1 || severity > 10 || duration < 0 || duration > 3650) {
        return false;
    }
    memset(out, 0, sizeof(Condition));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->name, sizeof(out->name), "%s", name);
    out->severity = severity;
    out->duration = duration;
    out->updates = 0;
    out->symptom_count = 0;
    return true;
}

bool dom_add_symptom(Condition *condition, const char *name, int64_t severity, int64_t minutes) {
    if (condition->symptom_count >= MAX_SYMPTOMS) {
        return false;
    }
    Symptom *slot = &condition->symptoms[condition->symptom_count];
    snprintf(slot->name, sizeof(slot->name), "%s", name);
    slot->severity = severity;
    slot->minutes = minutes;
    condition->symptom_count += 1;
    return true;
}

int64_t dom_symptom_severity_sum(const Condition *condition) {
    int64_t total = 0;
    for (int index = 0; index < condition->symptom_count; ++index) {
        total += condition->symptoms[index].severity;
    }
    return total;
}

int64_t dom_symptom_minutes_sum(const Condition *condition) {
    int64_t total = 0;
    for (int index = 0; index < condition->symptom_count; ++index) {
        total += condition->symptoms[index].minutes;
    }
    return total;
}

int64_t dom_avg_symptom_x100(const Condition *condition) {
    if (condition->symptom_count == 0) {
        return 0;
    }
    return dom_symptom_severity_sum(condition) * 100 / condition->symptom_count;
}

int64_t dom_burden(const Condition *condition) {
    return condition->severity * 100 + condition->duration * 2 +
           (int64_t)condition->symptom_count * 25 + dom_symptom_severity_sum(condition) * 10 +
           dom_symptom_minutes_sum(condition) / 10;
}
