#include "app.h"

static void copy_text(char *dest, size_t cap, const char *src) {
    size_t length = strlen(src);
    if (length >= cap) {
        length = cap - 1;
    }
    memcpy(dest, src, length);
    dest[length] = '\0';
}

bool kind_valid(const char *kind) {
    return strcmp(kind, "W") == 0 || strcmp(kind, "H") == 0 ||
           strcmp(kind, "SYS") == 0 || strcmp(kind, "DIA") == 0;
}

bool value_in_range(const char *kind, int value) {
    if (strcmp(kind, "W") == 0) {
        return value >= 200 && value <= 3000;
    }
    if (strcmp(kind, "H") == 0) {
        return value >= 50 && value <= 250;
    }
    if (strcmp(kind, "SYS") == 0) {
        return value >= 60 && value <= 260;
    }
    return value >= 30 && value <= 160;
}

static bool event_type_valid(const char *type) {
    return strcmp(type, "M") == 0 || strcmp(type, "R") == 0 ||
           strcmp(type, "X") == 0;
}

void member_add(Store *st, char tokens[][TOKEN_MAX], int count) {
    int age = 0;
    int slot = 0;
    HistoryEntry entry;
    if (count != 5) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!is_member_id(tokens[2])) {
        printf("ERR E_ID\n");
        return;
    }
    if (!is_person_name(tokens[3])) {
        printf("ERR E_NAME\n");
        return;
    }
    if (!parse_int_text(tokens[4], &age)) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (age < 0 || age > 120) {
        printf("ERR E_AGE\n");
        return;
    }
    if (find_member(st, tokens[2]) != NULL) {
        printf("ERR E_DUP\n");
        return;
    }
    if (st->member_count >= MEMBER_LIMIT) {
        printf("ERR E_FULL\n");
        return;
    }
    while (slot < MEMBER_LIMIT && st->members[slot].used) {
        slot += 1;
    }
    copy_text(st->members[slot].id, 17, tokens[2]);
    copy_text(st->members[slot].name, 17, tokens[3]);
    st->members[slot].age = age;
    st->members[slot].used = true;
    st->member_count += 1;
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.type, 8, "M_ADD");
    copy_text(entry.mid, 17, tokens[2]);
    push_history(st, &entry);
    printf("OK MEMBER %s\n", tokens[2]);
}

void member_set(Store *st, char tokens[][TOKEN_MAX], int count) {
    int age = 0;
    Member *current = NULL;
    HistoryEntry entry;
    if (count != 5) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!is_member_id(tokens[2])) {
        printf("ERR E_ID\n");
        return;
    }
    if (!is_person_name(tokens[3])) {
        printf("ERR E_NAME\n");
        return;
    }
    if (!parse_int_text(tokens[4], &age)) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (age < 0 || age > 120) {
        printf("ERR E_AGE\n");
        return;
    }
    current = find_member(st, tokens[2]);
    if (current == NULL) {
        printf("ERR E_NOENT\n");
        return;
    }
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.type, 8, "M_SET");
    copy_text(entry.mid, 17, tokens[2]);
    copy_text(entry.name, 17, current->name);
    entry.old_age = current->age;
    push_history(st, &entry);
    copy_text(current->name, 17, tokens[3]);
    current->age = age;
    printf("OK MEMBER %s\n", tokens[2]);
}

void member_del(Store *st, char tokens[][TOKEN_MAX], int count) {
    Member *current = NULL;
    HistoryEntry entry;
    if (count != 3) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!is_member_id(tokens[2])) {
        printf("ERR E_ID\n");
        return;
    }
    current = find_member(st, tokens[2]);
    if (current == NULL) {
        printf("ERR E_NOENT\n");
        return;
    }
    if (member_has_data(st, tokens[2])) {
        printf("ERR E_NOTEMPTY\n");
        return;
    }
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.type, 8, "M_DEL");
    copy_text(entry.mid, 17, tokens[2]);
    copy_text(entry.name, 17, current->name);
    entry.age = current->age;
    push_history(st, &entry);
    current->used = false;
    st->member_count -= 1;
    printf("OK MEMBER %s\n", tokens[2]);
}

void vital_add(Store *st, char tokens[][TOKEN_MAX], int count) {
    int value = 0;
    int slot = 0;
    HistoryEntry entry;
    if (count != 4) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!is_member_id(tokens[1])) {
        printf("ERR E_ID\n");
        return;
    }
    if (find_member(st, tokens[1]) == NULL) {
        printf("ERR E_NOENT\n");
        return;
    }
    if (!kind_valid(tokens[2])) {
        printf("ERR E_KIND\n");
        return;
    }
    if (!parse_int_text(tokens[3], &value)) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!value_in_range(tokens[2], value)) {
        printf("ERR E_VALUE\n");
        return;
    }
    if (st->vital_count >= VITAL_LIMIT) {
        printf("ERR E_FULL\n");
        return;
    }
    while (slot < VITAL_LIMIT && st->vitals[slot].used) {
        slot += 1;
    }
    copy_text(st->vitals[slot].mid, 17, tokens[1]);
    copy_text(st->vitals[slot].kind, 4, tokens[2]);
    st->vitals[slot].value = value;
    st->vitals[slot].seq = next_sequence(st);
    st->vitals[slot].used = true;
    st->vital_count += 1;
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.type, 8, "V_ADD");
    entry.seq = st->vitals[slot].seq;
    push_history(st, &entry);
    printf("OK VITAL %s %s %d\n", tokens[1], tokens[2], value);
}

void goal_set(Store *st, char tokens[][TOKEN_MAX], int count) {
    int target = 0;
    int deadline = 0;
    int slot = 0;
    Goal *old = NULL;
    HistoryEntry entry;
    if (count != 5) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!is_member_id(tokens[1])) {
        printf("ERR E_ID\n");
        return;
    }
    if (find_member(st, tokens[1]) == NULL) {
        printf("ERR E_NOENT\n");
        return;
    }
    if (!kind_valid(tokens[2])) {
        printf("ERR E_KIND\n");
        return;
    }
    if (!parse_int_text(tokens[3], &target) || !parse_int_text(tokens[4], &deadline)) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!value_in_range(tokens[2], target)) {
        printf("ERR E_VALUE\n");
        return;
    }
    if (deadline < 0 || deadline > 1000) {
        printf("ERR E_DAY\n");
        return;
    }
    old = find_goal(st, tokens[1], tokens[2]);
    if (old == NULL && st->goal_count >= GOAL_LIMIT) {
        printf("ERR E_FULL\n");
        return;
    }
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.type, 8, "G_SET");
    copy_text(entry.mid, 17, tokens[1]);
    copy_text(entry.kind, 4, tokens[2]);
    entry.had_old = old != NULL;
    if (old != NULL) {
        entry.old_target = old->target;
        entry.old_deadline = old->deadline;
        old->target = target;
        old->deadline = deadline;
    } else {
        while (slot < GOAL_LIMIT && st->goals[slot].used) {
            slot += 1;
        }
        copy_text(st->goals[slot].mid, 17, tokens[1]);
        copy_text(st->goals[slot].kind, 4, tokens[2]);
        st->goals[slot].target = target;
        st->goals[slot].deadline = deadline;
        st->goals[slot].used = true;
        st->goal_count += 1;
    }
    push_history(st, &entry);
    printf("OK GOAL %s %s\n", tokens[1], tokens[2]);
}

void event_add(Store *st, char tokens[][TOKEN_MAX], int count) {
    int day = 0;
    int duration = 0;
    int slot = 0;
    HistoryEntry entry;
    if (count != 6) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!is_event_id(tokens[1])) {
        printf("ERR E_ID\n");
        return;
    }
    if (!is_member_id(tokens[2])) {
        printf("ERR E_ID\n");
        return;
    }
    if (!parse_int_text(tokens[3], &day) || !parse_int_text(tokens[5], &duration)) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (find_member(st, tokens[2]) == NULL) {
        printf("ERR E_NOENT\n");
        return;
    }
    if (day < 0 || day > 1000) {
        printf("ERR E_DAY\n");
        return;
    }
    if (!event_type_valid(tokens[4])) {
        printf("ERR E_TYPE\n");
        return;
    }
    if (duration < 5 || duration > 240) {
        printf("ERR E_VALUE\n");
        return;
    }
    if (find_event(st, tokens[1]) != NULL) {
        printf("ERR E_DUP\n");
        return;
    }
    if (st->event_count >= EVENT_LIMIT) {
        printf("ERR E_FULL\n");
        return;
    }
    while (slot < EVENT_LIMIT && st->events[slot].used) {
        slot += 1;
    }
    copy_text(st->events[slot].eid, 13, tokens[1]);
    copy_text(st->events[slot].mid, 17, tokens[2]);
    st->events[slot].day = day;
    copy_text(st->events[slot].type, 2, tokens[4]);
    st->events[slot].duration = duration;
    st->events[slot].done = false;
    st->events[slot].done_day = -1;
    st->events[slot].used = true;
    st->event_count += 1;
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.type, 8, "E_ADD");
    copy_text(entry.eid, 13, tokens[1]);
    push_history(st, &entry);
    printf("OK EVENT %s\n", tokens[1]);
}

void event_complete(Store *st, char tokens[][TOKEN_MAX], int count) {
    int day = 0;
    Event *current = NULL;
    HistoryEntry entry;
    if (count != 3) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!is_event_id(tokens[1])) {
        printf("ERR E_ID\n");
        return;
    }
    if (!parse_int_text(tokens[2], &day)) {
        printf("ERR E_ARGS\n");
        return;
    }
    current = find_event(st, tokens[1]);
    if (current == NULL) {
        printf("ERR E_NOENT\n");
        return;
    }
    if (current->done) {
        printf("ERR E_DONE\n");
        return;
    }
    if (day < 0 || day > 1000 || day < current->day) {
        printf("ERR E_DAY\n");
        return;
    }
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.type, 8, "E_DONE");
    copy_text(entry.eid, 13, tokens[1]);
    push_history(st, &entry);
    current->done = true;
    current->done_day = day;
    printf("OK DONE %s %d\n", tokens[1], day);
}
