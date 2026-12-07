#include "common.h"

static int compare_id(const Task *left, const Task *right)
{
    int result = strcmp(left->id, right->id);
    return result < 0 ? -1 : (result > 0 ? 1 : 0);
}

static int cmp_priority(const void *first, const void *second)
{
    const Task *left = (const Task *)first;
    const Task *right = (const Task *)second;
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    return compare_id(left, right);
}

static int cmp_deadline(const void *first, const void *second)
{
    const Task *left = (const Task *)first;
    const Task *right = (const Task *)second;
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline ? -1 : 1;
    }
    return compare_id(left, right);
}

static int cmp_duration(const void *first, const void *second)
{
    const Task *left = (const Task *)first;
    const Task *right = (const Task *)second;
    if (left->duration != right->duration) {
        return left->duration < right->duration ? -1 : 1;
    }
    return compare_id(left, right);
}

static int cmp_id(const void *first, const void *second)
{
    return compare_id((const Task *)first, (const Task *)second);
}

static int cmp_schedule(const void *first, const void *second)
{
    const Task *left = (const Task *)first;
    const Task *right = (const Task *)second;
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline ? -1 : 1;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration ? -1 : 1;
    }
    return compare_id(left, right);
}

void srch_order(Task *tasks, int count, const char *mode)
{
    if (strcmp(mode, "deadline") == 0) {
        qsort(tasks, (size_t)count, sizeof(Task), cmp_deadline);
    } else if (strcmp(mode, "duration") == 0) {
        qsort(tasks, (size_t)count, sizeof(Task), cmp_duration);
    } else if (strcmp(mode, "id") == 0) {
        qsort(tasks, (size_t)count, sizeof(Task), cmp_id);
    } else {
        qsort(tasks, (size_t)count, sizeof(Task), cmp_priority);
    }
}

bool srch_filter(Registry *registry, int64_t min_priority, int64_t max_deadline,
                 const char *mode, int64_t limit, Lines *lines)
{
    int total;
    int index;
    int count = 0;
    const Task *tasks = reg_items(registry, &total);
    Task *selected = NULL;
    char row[320];
    char count_line[64];

    if (total > 0) {
        selected = (Task *)malloc(sizeof(Task) * (size_t)total);
        if (selected == NULL) {
            return false;
        }
    }
    for (index = 0; index < total; ++index) {
        if (tasks[index].priority >= min_priority &&
            tasks[index].deadline <= max_deadline) {
            selected[count++] = tasks[index];
        }
    }
    srch_order(selected, count, mode);
    if ((int64_t)count > limit) {
        count = (int)limit;
    }
    for (index = 0; index < count; ++index) {
        char rendered[192];
        dom_render_task(&selected[index], rendered, sizeof(rendered));
        snprintf(row, sizeof(row), "ROW %s", rendered);
        if (!lines_add(lines, row)) {
            free(selected);
            return false;
        }
    }
    free(selected);
    snprintf(count_line, sizeof(count_line), "COUNT n=%d", count);
    return lines_add(lines, count_line);
}

typedef struct {
    char **ids;
    int count;
    int capacity;
    int64_t used;
} Plan;

static bool plan_push(Plan *plan, const char *id)
{
    if (plan->count == plan->capacity) {
        int next = plan->capacity == 0 ? 4 : plan->capacity * 2;
        char **grown = (char **)realloc(plan->ids, sizeof(char *) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        plan->ids = grown;
        plan->capacity = next;
    }
    plan->ids[plan->count] = (char *)malloc(strlen(id) + 1);
    if (plan->ids[plan->count] == NULL) {
        return false;
    }
    strcpy(plan->ids[plan->count], id);
    ++plan->count;
    return true;
}

static void plans_free(Plan *plans, int64_t days)
{
    int64_t day;
    for (day = 0; day < days; ++day) {
        int index;
        for (index = 0; index < plans[day].count; ++index) {
            free(plans[day].ids[index]);
        }
        free(plans[day].ids);
    }
    free(plans);
}

bool srch_schedule(const Registry *registry, int64_t start, int64_t days,
                   int64_t capacity, Lines *lines)
{
    int total;
    int index;
    int64_t day;
    const Task *source = reg_items(registry, &total);
    Task *ordered = NULL;
    Plan *plans;
    int64_t placed = 0;
    int64_t missed = 0;
    int64_t total_minutes = 0;
    int64_t days_used = 0;

    plans = (Plan *)calloc((size_t)days, sizeof(Plan));
    if (plans == NULL) {
        return false;
    }
    if (total > 0) {
        ordered = (Task *)malloc(sizeof(Task) * (size_t)total);
        if (ordered == NULL) {
            free(plans);
            return false;
        }
        memcpy(ordered, source, sizeof(Task) * (size_t)total);
        qsort(ordered, (size_t)total, sizeof(Task), cmp_schedule);
        for (index = 0; index < total; ++index) {
            bool found = false;
            int64_t last = start + days - 1;
            int64_t current;
            if (ordered[index].deadline < last) {
                last = ordered[index].deadline;
            }
            for (current = start; current <= last; ++current) {
                Plan *plan = &plans[current - start];
                if (plan->used + ordered[index].duration <= capacity) {
                    if (!plan_push(plan, ordered[index].id)) {
                        free(ordered);
                        plans_free(plans, days);
                        return false;
                    }
                    plan->used += ordered[index].duration;
                    ++placed;
                    found = true;
                    break;
                }
            }
            if (!found) {
                ++missed;
            }
        }
    }
    free(ordered);
    for (day = 0; day < days; ++day) {
        size_t length = 1;
        char *joined;
        char *line;
        if (plans[day].count == 0) {
            continue;
        }
        total_minutes += plans[day].used;
        ++days_used;
        for (index = 0; index < plans[day].count; ++index) {
            length += strlen(plans[day].ids[index]) + 1;
        }
        joined = (char *)malloc(length);
        if (joined == NULL) {
            plans_free(plans, days);
            return false;
        }
        joined[0] = '\0';
        for (index = 0; index < plans[day].count; ++index) {
            if (index > 0) {
                strcat(joined, ",");
            }
            strcat(joined, plans[day].ids[index]);
        }
        line = (char *)malloc(strlen(joined) + 80);
        if (line == NULL) {
            free(joined);
            plans_free(plans, days);
            return false;
        }
        snprintf(line, strlen(joined) + 80, "PLAN day=%" PRId64 " used=%" PRId64
                 " tasks=%s", start + day, plans[day].used, joined);
        lines_add(lines, line);
        free(line);
        free(joined);
    }
    {
        char summary[160];
        int64_t utilization = 0;
        if (days_used > 0) {
            utilization = total_minutes * 10000 / (days_used * capacity);
        }
        snprintf(summary, sizeof(summary),
                 "SUMMARY scheduled=%" PRId64 " unscheduled=%" PRId64
                 " days_used=%" PRId64 " utilization=%" PRId64,
                 placed, missed, days_used, utilization);
        lines_add(lines, summary);
    }
    plans_free(plans, days);
    return true;
}
