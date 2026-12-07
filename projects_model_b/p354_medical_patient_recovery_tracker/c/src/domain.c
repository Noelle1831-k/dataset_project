#include "common.h"

const char *const kStatusActive = "active";
const char *const kStatusHold = "on_hold";
const char *const kStatusDischarged = "discharged";
const char *const kKindMed = "med";
const char *const kKindPt = "pt";
const char *const kKindAppt = "appt";
const char *const kPlans[3] = {"basic", "plus", "intensive"};
const char *const kKinds[3] = {"med", "pt", "appt"};
const char *const kStatuses[3] = {"active", "on_hold", "discharged"};

void patient_free(Patient *patient) {
    free(patient->milestones);
    patient->milestones = NULL;
    patient->milestone_count = 0;
    patient->milestone_cap = 0;
}

Patient patient_clone(const Patient *source) {
    Patient copy;
    memset(&copy, 0, sizeof(copy));
    strcpy(copy.pid, source->pid);
    strcpy(copy.name, source->name);
    strcpy(copy.plan, source->plan);
    strcpy(copy.status, source->status);
    copy.baseline = source->baseline;
    if (source->milestone_count > 0) {
        copy.milestones = malloc(sizeof(Milestone) * (size_t)source->milestone_count);
        if (copy.milestones != NULL) {
            memcpy(copy.milestones, source->milestones,
                   sizeof(Milestone) * (size_t)source->milestone_count);
            copy.milestone_count = source->milestone_count;
            copy.milestone_cap = source->milestone_count;
        }
    }
    return copy;
}

int64_t dom_weight(const char *kind) {
    if (strcmp(kind, kKindPt) == 0) {
        return 120;
    }
    if (strcmp(kind, kKindAppt) == 0) {
        return 105;
    }
    return 100;
}

int64_t patient_weighted(const Patient *patient) {
    int64_t total = 0;
    for (int i = 0; i < patient->milestone_count; ++i) {
        total += patient->milestones[i].points * dom_weight(patient->milestones[i].kind);
    }
    return total;
}

int64_t patient_score(const Patient *patient) {
    int64_t value = patient->baseline + patient_weighted(patient) / 100;
    return value > 1000 ? 1000 : value;
}

int64_t patient_adherence(const Patient *patient) {
    int64_t target = 20000;
    if (strcmp(patient->plan, "basic") == 0) {
        target = 12000;
    } else if (strcmp(patient->plan, "intensive") == 0) {
        target = 32000;
    }
    int64_t value = patient_weighted(patient) * 10000 / target;
    return value > 10000 ? 10000 : value;
}

const char *patient_last_kind(const Patient *patient) {
    if (patient->milestone_count == 0) {
        return "none";
    }
    return patient->milestones[patient->milestone_count - 1].kind;
}

const char *patient_trend(const Patient *patient) {
    if (patient->milestone_count == 0) {
        return "none";
    }
    if (patient->milestone_count == 1) {
        return patient->milestones[0].points > 0 ? "rising" : "flat";
    }
    int64_t last = patient->milestones[patient->milestone_count - 1].points;
    int64_t prior = patient->milestones[patient->milestone_count - 2].points;
    if (last > prior) {
        return "rising";
    }
    return last == prior ? "flat" : "falling";
}

bool dom_valid_name(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 24) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)text[i];
        bool allowed = (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z')
            || (ch >= 'a' && ch <= 'z') || ch == '-' || ch == '_';
        if (!allowed) {
            return false;
        }
    }
    return true;
}

StatusCode dom_build_patient(const char *pid, const char *name, const char *plan,
                             int64_t baseline, Patient *out) {
    if (strlen(pid) > 16 || !dom_valid_name(pid)) {
        return ST_BAD_ARG;
    }
    if (!dom_valid_name(name)) {
        return ST_BAD_ARG;
    }
    bool plan_ok = false;
    for (int i = 0; i < 3; ++i) {
        if (strcmp(plan, kPlans[i]) == 0) {
            plan_ok = true;
        }
    }
    if (!plan_ok) {
        return ST_BAD_ARG;
    }
    if (baseline < 0 || baseline > 800) {
        return ST_RANGE;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->pid, pid);
    strcpy(out->name, name);
    strcpy(out->plan, plan);
    strcpy(out->status, kStatusActive);
    out->baseline = baseline;
    return ST_OK;
}

StatusCode dom_add_milestone(Patient *patient, const char *kind, int64_t points) {
    if (strcmp(patient->status, kStatusDischarged) == 0) {
        return ST_LOCKED;
    }
    bool kind_ok = false;
    for (int i = 0; i < 3; ++i) {
        if (strcmp(kind, kKinds[i]) == 0) {
            kind_ok = true;
        }
    }
    if (!kind_ok) {
        return ST_BAD_ARG;
    }
    if (points < 0 || points > 200) {
        return ST_BAD_ARG;
    }
    if (patient->milestone_count >= patient->milestone_cap) {
        int next_cap = patient->milestone_cap == 0 ? 4 : patient->milestone_cap * 2;
        Milestone *grown = realloc(patient->milestones, sizeof(Milestone) * (size_t)next_cap);
        if (grown == NULL) {
            return ST_EMPTY;
        }
        patient->milestones = grown;
        patient->milestone_cap = next_cap;
    }
    Milestone *item = &patient->milestones[patient->milestone_count];
    item->seq = patient->milestone_count + 1;
    strcpy(item->kind, kind);
    item->points = points;
    patient->milestone_count += 1;
    return ST_OK;
}

StatusCode dom_change_status(Patient *patient, const char *status) {
    if (strcmp(patient->status, kStatusDischarged) == 0) {
        return ST_LOCKED;
    }
    bool valid = false;
    for (int i = 0; i < 3; ++i) {
        if (strcmp(status, kStatuses[i]) == 0) {
            valid = true;
        }
    }
    if (!valid) {
        return ST_BAD_ARG;
    }
    if (strcmp(status, patient->status) == 0) {
        return ST_BAD_ARG;
    }
    strcpy(patient->status, status);
    return ST_OK;
}
