#include "app.h"

static int compare_eid(const void *left, const void *right) {
    const Employee *a = (const Employee *)left;
    const Employee *b = (const Employee *)right;
    return strcmp(a->eid, b->eid);
}

int filter_employees(const State *state, const char *role_token,
                     const char *min_skill_token, const char *min_morale_token,
                     Employee *found) {
    char upper[MAX_TOKEN];
    char role[MAX_TOKEN];
    normalize_upper(role_token, upper);
    if (strcmp(upper, "ALL") == 0) {
        snprintf(role, sizeof(role), "%s", "ALL");
    } else if (!parse_role(role_token, role)) {
        return -1;
    }
    int min_skill = 0;
    int min_morale = 0;
    if (!parse_int(min_skill_token, 0, 100, &min_skill)
        || !parse_int(min_morale_token, 0, 100, &min_morale)) {
        return -1;
    }
    int count = 0;
    int i = 0;
    while (i < state->count) {
        const Employee *employee = &state->employees[i];
        bool role_ok = strcmp(role, "ALL") == 0 || strcmp(role, employee->role) == 0;
        bool skill_ok = employee->skill >= min_skill;
        bool morale_ok = employee->morale >= min_morale;
        if (role_ok && skill_ok && morale_ok) {
            found[count] = *employee;
            count += 1;
        }
        i += 1;
    }
    qsort(found, (size_t)count, sizeof(Employee), compare_eid);
    return count;
}
