#include "common.h"
static int cmp_match(const void *left, const void *right) {
    const MatchRow *a = (const MatchRow *)left;
    const MatchRow *b = (const MatchRow *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    if (a->shared != b->shared) return a->shared > b->shared ? -1 : 1;
    return strcmp(a->pid, b->pid);
}
static int cmp_profile(const void *left, const void *right) {
    const Profile *a = (const Profile *)left;
    const Profile *b = (const Profile *)right;
    if (a->age != b->age) return a->age < b->age ? -1 : 1;
    return strcmp(a->pid, b->pid);
}
int srch_rank(const Registry *reg, const char *pid, MatchRow *rows, int capacity) {
    const Profile *subject = reg_find_const(reg, pid);
    if (subject == NULL) return 0;
    Profile active[FM_MAX_PROFILES];
    int active_count = reg_active(reg, active, FM_MAX_PROFILES);
    int count = 0;
    for (int index = 0; index < active_count && count < capacity; index++) {
        if (strcmp(active[index].pid, pid) == 0) continue;
        int shared = 0;
        rows[count].score = dom_compatibility(subject, &active[index], &shared);
        rows[count].shared = shared;
        dom_set_text(rows[count].pid, FM_MAX_PID, active[index].pid);
        count++;
    }
    qsort(rows, (size_t)count, sizeof(MatchRow), cmp_match);
    return count;
}
int srch_filter(const Registry *reg, int low, int high, const char *city, const char *interest, Profile *out, int capacity) {
    Profile active[FM_MAX_PROFILES];
    int active_count = reg_active(reg, active, FM_MAX_PROFILES);
    int count = 0;
    for (int index = 0; index < active_count && count < capacity; index++) {
        if (active[index].age < low || active[index].age > high) continue;
        if (city[0] != '\0' && strcmp(active[index].city, city) != 0) continue;
        if (interest[0] != '\0') {
            int found = 0;
            for (int item = 0; item < active[index].interest_count; item++) {
                if (strcmp(active[index].interests[item], interest) == 0) { found = 1; break; }
            }
            if (!found) continue;
        }
        out[count++] = active[index];
    }
    qsort(out, (size_t)count, sizeof(Profile), cmp_profile);
    return count;
}
