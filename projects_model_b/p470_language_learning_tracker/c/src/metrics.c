#include "common.h"

int64_t met_percentile90(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t *copy = malloc(count * sizeof(int64_t));
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, values, count * sizeof(int64_t));
    for (size_t index = 1; index < count; ++index) {
        int64_t item = copy[index];
        size_t position = index;
        while (position > 0 && copy[position - 1] > item) {
            copy[position] = copy[position - 1];
            position -= 1;
        }
        copy[position] = item;
    }
    int64_t size = (int64_t)count;
    int64_t rank = (90 * size + 99) / 100 - 1;
    if (rank < 0) {
        rank = 0;
    }
    if (rank >= size) {
        rank = size - 1;
    }
    int64_t result = copy[rank];
    free(copy);
    return result;
}

void met_calculate(Learner **rows, size_t count, Stats *stats) {
    memset(stats, 0, sizeof(*stats));
    stats->learners = (int64_t)count;
    int64_t *minutes = count == 0 ? NULL : malloc(count * sizeof(int64_t));
    for (size_t index = 0; index < count; ++index) {
        Learner *learner = rows[index];
        if (learner->status == DOM_ACTIVE) {
            stats->active += 1;
        } else {
            stats->paused += 1;
        }
        stats->minutes += learner->minutes;
        stats->sessions += learner->sessions;
        stats->vocab += learner->vocab;
        stats->grammar += learner->grammar;
        if (minutes != NULL) {
            minutes[index] = learner->minutes;
        }
    }
    if (count > 0) {
        stats->mean_minutes = stats->minutes / (int64_t)count;
        if (minutes != NULL) {
            for (size_t index = 1; index < count; ++index) {
                int64_t item = minutes[index];
                size_t position = index;
                while (position > 0 && minutes[position - 1] > item) {
                    minutes[position] = minutes[position - 1];
                    position -= 1;
                }
                minutes[position] = item;
            }
            if (count % 2 == 1) {
                stats->median_minutes = minutes[count / 2];
            } else {
                stats->median_minutes = (minutes[count / 2 - 1] + minutes[count / 2]) / 2;
            }
            stats->p90_minutes = met_percentile90(minutes, count);
        }
    }
    free(minutes);
}

void met_render_detail(char *buffer, size_t capacity, const char *prefix,
                       const Learner *learner) {
    snprintf(buffer, capacity, "%s id=%s name=%s status=%s sessions=%" PRId64
             " minutes=%" PRId64 " vocab=%" PRId64 " grammar=%" PRId64
             " target=%" PRId64 " progress_bps=%" PRId64 " mastery_bps=%" PRId64
             " alert=%s", prefix, learner->id, learner->name,
             dom_status_text(learner->status), learner->sessions,
             learner->minutes, learner->vocab, learner->grammar, learner->target,
             dom_progress_bps(learner), dom_mastery_bps(learner),
             dom_alert(learner));
}

void met_render_summary(char *buffer, size_t capacity, const Stats *stats) {
    snprintf(buffer, capacity, "SUMMARY learners=%" PRId64 " active=%" PRId64
             " paused=%" PRId64 " minutes=%" PRId64 " sessions=%" PRId64
             " vocab=%" PRId64 " grammar=%" PRId64 " mean_minutes=%" PRId64
             " median_minutes=%" PRId64 " p90_minutes=%" PRId64,
             stats->learners, stats->active, stats->paused, stats->minutes,
             stats->sessions, stats->vocab, stats->grammar, stats->mean_minutes,
             stats->median_minutes, stats->p90_minutes);
}

void met_render_rank(char *buffer, size_t capacity, int64_t position,
                     const Learner *learner, const char *metric, int64_t value) {
    snprintf(buffer, capacity, "RANK rank=%" PRId64 " id=%s metric=%s value=%" PRId64,
             position, learner->id, metric, value);
}
