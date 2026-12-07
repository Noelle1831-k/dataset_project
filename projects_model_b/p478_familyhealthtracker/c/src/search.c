#include "common.h"

int srch_filter(const Member *members, int count, int role, int minimum,
                int maximum, Member *out, int capacity)
{
    int selected = 0;
    for (int i = 0; i < count && selected < capacity; i++) {
        if (role >= 0 && members[i].role != role) continue;
        if (members[i].age < minimum || members[i].age > maximum) continue;
        out[selected++] = members[i];
    }
    return selected;
}

static bool comes_before(const Member *left, const Member *right,
                         const char *metric, bool descending)
{
    int64_t left_value = met_value(left, metric);
    int64_t right_value = met_value(right, metric);
    if (left_value != right_value) {
        return descending ? left_value > right_value : left_value < right_value;
    }
    return strcmp(left->id, right->id) < 0;
}

int srch_leaderboard(const Member *members, int count, const char *metric,
                     int top, Member *out, int capacity)
{
    int copy_count = count < capacity ? count : capacity;
    for (int i = 0; i < copy_count; i++) {
        out[i] = members[i];
    }
    bool descending = strcmp(metric, "score") == 0 ||
                      strcmp(metric, "steps") == 0 ||
                      strcmp(metric, "logs") == 0;
    for (int i = 0; i < copy_count; i++) {
        for (int j = i + 1; j < copy_count; j++) {
            if (comes_before(&out[j], &out[i], metric, descending)) {
                Member swap = out[i];
                out[i] = out[j];
                out[j] = swap;
            }
        }
    }
    return copy_count < top ? copy_count : top;
}

int srch_next_day(const Registry *registry, const char *member_id)
{
    Appointment rows[MAX_APPOINTMENTS];
    int count = reg_appointments_for(registry, member_id, rows, MAX_APPOINTMENTS);
    return count == 0 ? -1 : rows[0].day;
}
