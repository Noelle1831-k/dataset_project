#include "common.h"

static int met_compare(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    return left > right ? 1 : 0;
}

int64_t met_mean_bp(const int64_t *values, int count) {
    int64_t total = 0;
    if (count == 0) return 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return (total * 100) / count;
}

int64_t met_median(int64_t *values, int count) {
    int middle;
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), met_compare);
    middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_percentile90(int64_t *values, int count) {
    int index;
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), met_compare);
    index = ((90 * count + 99) / 100) - 1;
    return values[index];
}

void met_search_summary(int64_t matched, int64_t returned, const int64_t *scores,
                        int score_count, const int64_t *yoe, int yoe_count,
                        char *out, size_t cap) {
    int64_t yoe_copy[SB_MAX_USERS];
    int limit = yoe_count > SB_MAX_USERS ? SB_MAX_USERS : yoe_count;
    for (int i = 0; i < limit; ++i) {
        yoe_copy[i] = yoe[i];
    }
    snprintf(out, cap,
             "SUMMARY matched=%" PRId64 " returned=%" PRId64 " avgscore_bp=%" PRId64
             " median_yoe=%" PRId64 " p90_yoe=%" PRId64,
             matched, returned, met_mean_bp(scores, score_count),
             met_median(yoe_copy, limit), met_percentile90(yoe_copy, limit));
}

void met_render_report(const Registry *registry, OutputBlock *out) {
    int active_count = 0;
    int students = 0;
    int pros = 0;
    int64_t pending = reg_status_count(registry, REQUEST_PENDING);
    int64_t accepted = reg_status_count(registry, REQUEST_ACCEPTED);
    int64_t declined = reg_status_count(registry, REQUEST_DECLINED);
    int64_t resolved = accepted + declined;
    int64_t accept_bp = resolved == 0 ? 0 : (accepted * 10000) / resolved;
    int64_t yoe_values[SB_MAX_USERS];
    int yoe_count = 0;
    char fields[SB_MAX_USERS][SB_TOKEN_CAP];
    int field_counts[SB_MAX_USERS];
    int field_count = 0;
    int64_t maximum = 0;
    char top_field[SB_TOKEN_CAP] = "none";
    int top_count = 0;
    out->count = 0;
    for (int i = 0; i < registry->user_count; ++i) {
        const Profile *profile = &registry->users[i];
        if (!profile->active) continue;
        active_count += 1;
        if (strcmp(profile->role, ROLE_STUDENT) == 0) students += 1;
        if (strcmp(profile->role, ROLE_PRO) == 0) {
            int slot = -1;
            pros += 1;
            yoe_values[yoe_count] = profile->yoe;
            yoe_count += 1;
            for (int j = 0; j < field_count; ++j) {
                if (strcmp(fields[j], profile->field) == 0) {
                    slot = j;
                    break;
                }
            }
            if (slot < 0) {
                slot = field_count;
                field_count += 1;
                snprintf(fields[slot], sizeof(fields[slot]), "%s", profile->field);
                field_counts[slot] = 0;
            }
            field_counts[slot] += 1;
        }
    }
    for (int i = 0; i < field_count; ++i) {
        if (field_counts[i] > top_count ||
            (field_counts[i] == top_count && strcmp(fields[i], top_field) < 0)) {
            top_count = field_counts[i];
            snprintf(top_field, sizeof(top_field), "%s", fields[i]);
        }
    }
    for (int i = 0; i < yoe_count; ++i) {
        if (yoe_values[i] > maximum) maximum = yoe_values[i];
    }
    snprintf(out->lines[0], SB_OUT_CAP,
             "REPORT users=%d active=%d students=%d pros=%d",
             registry->user_count, active_count, students, pros);
    snprintf(out->lines[1], SB_OUT_CAP,
             "REQUESTS total=%d pending=%" PRId64 " accepted=%" PRId64
             " declined=%" PRId64 " accept_bp=%" PRId64,
             registry->request_count, pending, accepted, declined, accept_bp);
    snprintf(out->lines[2], SB_OUT_CAP,
             "YOE count=%d avg_bp=%" PRId64 " median=%" PRId64 " p90=%" PRId64
             " max=%" PRId64,
             yoe_count, met_mean_bp(yoe_values, yoe_count),
             met_median(yoe_values, yoe_count), met_percentile90(yoe_values, yoe_count),
             maximum);
    snprintf(out->lines[3], SB_OUT_CAP,
             "FIELDS distinct=%d top=%s:%d", field_count, top_field, top_count);
    out->count = 4;
}
