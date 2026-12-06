#include "app.h"

int bmi_value(bool has_weight, int weight, bool has_height, int height) {
    if (!has_weight || !has_height || height <= 0) {
        return -1;
    }
    return weight * 100000 / (height * height);
}

static void print_optional(bool present, int value) {
    if (present) {
        printf("%d", value);
    } else {
        printf("NA");
    }
}

void report_member(Store *st, const char *mid) {
    Member *member = find_member(st, mid);
    int weight = 0;
    int height = 0;
    int sys_value = 0;
    int dia_value = 0;
    bool has_weight = false;
    bool has_height = false;
    bool has_sys = false;
    bool has_dia = false;
    int bmi = 0;
    int goal_total = 0;
    int goal_index = 0;
    const char *kinds[4] = {"DIA", "H", "SYS", "W"};
    Event *events[EVENT_LIMIT];
    EventStats stats;
    if (member == NULL) {
        printf("ERR E_NOENT\n");
        return;
    }
    has_weight = latest_vital(st, mid, "W", &weight);
    has_height = latest_vital(st, mid, "H", &height);
    has_sys = latest_vital(st, mid, "SYS", &sys_value);
    has_dia = latest_vital(st, mid, "DIA", &dia_value);
    printf("MEMBER %s %s %d\n", mid, member->name, member->age);
    printf("VITALS W ");
    print_optional(has_weight, weight);
    printf(" H ");
    print_optional(has_height, height);
    printf(" SYS ");
    print_optional(has_sys, sys_value);
    printf(" DIA ");
    print_optional(has_dia, dia_value);
    printf("\n");
    bmi = bmi_value(has_weight, weight, has_height, height);
    printf("BMI ");
    if (bmi < 0) {
        printf("NA\n");
    } else {
        printf("%d\n", bmi);
    }
    printf("BP %s\n", bp_category(has_sys, sys_value, has_dia, dia_value));
    while (goal_index < 4) {
        if (find_goal(st, mid, kinds[goal_index]) != NULL) {
            goal_total += 1;
        }
        goal_index += 1;
    }
    printf("GOALS %d\n", goal_total);
    goal_index = 0;
    while (goal_index < 4) {
        Goal *goal = find_goal(st, mid, kinds[goal_index]);
        if (goal != NULL) {
            int latest = 0;
            bool has_latest = latest_vital(st, mid, goal->kind, &latest);
            const char *state = goal_state(goal->kind, has_latest, latest, goal->target);
            printf("GOAL %s %d %d %s\n", goal->kind, goal->target,
                   goal->deadline, state);
        }
        goal_index += 1;
    }
    stats = event_stats(events, events_for_member(st, mid, events, EVENT_LIMIT));
    printf("EVENTS %d %d %d\n", stats.total, stats.done, stats.open);
    if (stats.next == NULL) {
        printf("NEXT NONE\n");
    } else {
        printf("NEXT %s %d %s\n", stats.next->eid, stats.next->day, stats.next->type);
    }
}

void report_all(Store *st) {
    Member *members[MEMBER_LIMIT];
    int member_total = members_sorted(st, members, MEMBER_LIMIT);
    int total_age = 0;
    int average = 0;
    int i = 0;
    GoalCounts goals;
    EventStats events;
    BpCounts bp;
    int completion = 0;
    while (i < member_total) {
        total_age += members[i]->age;
        i += 1;
    }
    if (member_total > 0) {
        average = total_age / member_total;
    }
    goals = goal_counts(st);
    events = event_totals(st);
    if (events.total > 0) {
        completion = events.done * 100 / events.total;
    }
    bp = bp_counts(st);
    printf("MEMBERS %d\n", member_total);
    printf("AVG_AGE %d\n", average);
    printf("VITALS %d\n", st->vital_count);
    printf("GOALS %d %d %d %d\n", goals.total, goals.met,
           goals.pending, goals.nodata);
    printf("EVENTS %d %d %d\n", events.total, events.done, events.open);
    printf("COMPLETION %d\n", completion);
    printf("BP NORMAL %d\n", bp.normal);
    printf("BP ELEVATED %d\n", bp.elevated);
    printf("BP HYPERTENSION %d\n", bp.hypertension);
    printf("BP NA %d\n", bp.na);
}
