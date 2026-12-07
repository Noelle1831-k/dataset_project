#include "common.h"

void dom_init(Learner *learner, const char *id, const char *name, int64_t target) {
    memset(learner, 0, sizeof(*learner));
    snprintf(learner->id, sizeof(learner->id), "%s", id);
    snprintf(learner->name, sizeof(learner->name), "%s", name);
    learner->target = target;
    learner->status = DOM_ACTIVE;
}

const char *dom_status_text(int status) {
    return status == DOM_PAUSED ? "paused" : "active";
}

int64_t dom_progress_bps(const Learner *learner) {
    if (learner->target <= 0) {
        return 10000;
    }
    int64_t value = learner->minutes * 10000 / learner->target;
    return value > 10000 ? 10000 : value;
}

int64_t dom_mastery_bps(const Learner *learner) {
    int64_t raw = (learner->vocab * 30 + learner->grammar * 50
                   + learner->minutes * 8) / 10;
    return raw > 10000 ? 10000 : raw;
}

const char *dom_alert(const Learner *learner) {
    if (learner->status == DOM_PAUSED) {
        return "paused";
    }
    int64_t progress = dom_progress_bps(learner);
    if (progress >= 10000) {
        return "complete";
    }
    if (progress < 5000) {
        return "behind";
    }
    return "ontrack";
}

const char *dom_crossing_alert(const Learner *before, const Learner *after) {
    int64_t old_progress = dom_progress_bps(before);
    int64_t new_progress = dom_progress_bps(after);
    if (new_progress >= 10000 && old_progress < 10000) {
        return "GOAL_MET";
    }
    if (new_progress >= 5000 && old_progress < 5000) {
        return "GOAL_HALF";
    }
    return NULL;
}
