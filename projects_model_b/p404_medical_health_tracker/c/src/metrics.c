#include "common.h"

void ob_init(OutBuf *out) {
    out->len = 0;
    out->data[0] = '\0';
}

bool ob_append(OutBuf *out, const char *text) {
    size_t length = strlen(text);
    if (out->len + length + 1 >= P404_OUT_CAP) {
        return false;
    }
    memcpy(out->data + out->len, text, length);
    out->len += length;
    out->data[out->len] = '\0';
    return true;
}

int64_t met_average(const User *user, MetricId metric) {
    int64_t total = 0;
    int64_t count = 0;
    for (int index = 0; index < user->nrecords; ++index) {
        if (user->records[index].metric == metric) {
            total += user->records[index].value;
            count += 1;
        }
    }
    return count > 0 ? total / count : 0;
}

int met_risk(const User *user) {
    int counts[MET_COUNT] = {0};
    for (int index = 0; index < user->nrecords; ++index) {
        counts[user->records[index].metric] += 1;
    }
    int64_t stress = counts[MET_STRESS] > 0 ? met_average(user, MET_STRESS) : 0;
    int64_t sleep = counts[MET_SLEEP] > 0 ? met_average(user, MET_SLEEP) : 480;
    int64_t steps = counts[MET_STEPS] > 0 ? met_average(user, MET_STEPS) : 8000;
    int64_t sleep_penalty = llabs(sleep - 480) / 60 * 5;
    int64_t steps_penalty = (8000 - steps > 0 ? 8000 - steps : 0) / 400;
    int64_t total = stress + sleep_penalty + steps_penalty;
    return (int)(total > 100 ? 100 : total);
}

void met_report(const User *user, OutBuf *out) {
    char buffer[512];
    int risk = met_risk(user);
    snprintf(buffer, sizeof(buffer),
             "REPORT id=%s name=%s age=%d logs=%d risk=%d "
             "steps=%" PRId64 " sleep=%" PRId64 " nutrition=%" PRId64
             " stress=%" PRId64 " exercise=%" PRId64 "\n",
             user->id, user->name, user->age, user->nrecords, risk,
             met_average(user, MET_STEPS), met_average(user, MET_SLEEP),
             met_average(user, MET_NUTRITION), met_average(user, MET_STRESS),
             met_average(user, MET_EXERCISE));
    ob_append(out, buffer);
}

void met_format_rank(int rank, const User *user, int64_t average, OutBuf *out) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "RANK rank=%d id=%s name=%s avg=%" PRId64 "\n",
             rank, user->id, user->name, average);
    ob_append(out, buffer);
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t ordered[P404_MAX_RECORDS];
    int usable = count < P404_MAX_RECORDS ? count : P404_MAX_RECORDS;
    memcpy(ordered, values, (size_t)usable * sizeof(int64_t));
    for (int left = 0; left < usable; ++left) {
        for (int right = left + 1; right < usable; ++right) {
            if (ordered[right] < ordered[left]) {
                int64_t swap = ordered[left];
                ordered[left] = ordered[right];
                ordered[right] = swap;
            }
        }
    }
    int middle = usable / 2;
    if (usable % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int basis_points) {
    if (count <= 0) {
        return 0;
    }
    int usable = count < P404_MAX_RECORDS ? count : P404_MAX_RECORDS;
    int index = (usable - 1) * basis_points / 10000;
    int64_t best = values[0];
    for (int outer = 1; outer < usable; ++outer) {
        int rank = 0;
        for (int inner = 0; inner < usable; ++inner) {
            if (values[inner] < values[outer]) {
                rank += 1;
            }
        }
        if (rank == index) {
            best = values[outer];
        }
    }
    return best;
}
