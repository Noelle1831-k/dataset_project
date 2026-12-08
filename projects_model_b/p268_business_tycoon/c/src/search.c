#include "common.h"

static int compare_employees(const Employee *left, const Employee *right,
                             const char *sort_key) {
    if (strcmp(sort_key, "id") == 0) {
        return strcmp(left->id, right->id);
    }
    if (strcmp(sort_key, "salary") == 0) {
        if (left->salary != right->salary) {
            return left->salary < right->salary ? 1 : -1;
        }
        if (left->skill != right->skill) {
            return left->skill < right->skill ? 1 : -1;
        }
        return strcmp(left->id, right->id);
    }
    if (left->skill != right->skill) {
        return left->skill < right->skill ? 1 : -1;
    }
    if (left->salary != right->salary) {
        return left->salary < right->salary ? 1 : -1;
    }
    return strcmp(left->id, right->id);
}

int srch_filter(const Employee *employees, int count, const char *role,
                Employee *out) {
    int selected = 0;
    for (int index = 0; index < count; ++index) {
        if (role[0] == '\0' || strcmp(dom_role_name(employees[index].role), role) == 0) {
            out[selected] = employees[index];
            ++selected;
        }
    }
    return selected;
}

void srch_sort(Employee *employees, int count, const char *sort_key) {
    for (int index = 1; index < count; ++index) {
        Employee key = employees[index];
        int position = index;
        while (position > 0 &&
               compare_employees(&employees[position - 1], &key, sort_key) > 0) {
            employees[position] = employees[position - 1];
            --position;
        }
        employees[position] = key;
    }
}

int srch_leaderboard(const Employee *employees, int count, const char *role,
                     const char *sort_key, int64_t top, Employee *out) {
    Employee selected[STAFF_LIMIT];
    int selected_count = srch_filter(employees, count, role, selected);
    srch_sort(selected, selected_count, sort_key);
    int result = selected_count;
    if (top < (int64_t)result) {
        result = (int)top;
    }
    for (int index = 0; index < result; ++index) {
        out[index] = selected[index];
    }
    return result;
}
