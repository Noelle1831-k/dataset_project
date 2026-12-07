#include "app.h"

static void print_class_line(const ClassRecord *record) {
    int average = 0;
    if (record->sessions > 0) {
        average = record->quality_sum / record->sessions;
    }
    printf("CLASS %s %s %s price=%d cap=%d booked=%d sessions=%d revenue=%d avg=%d\n",
           record->id, record->title, record->instructor_id, record->price,
           record->capacity, booked_count(record), record->sessions,
           record->revenue, average);
}

static void print_instructor_line(const Instructor *record) {
    int average = 0;
    if (record->sessions > 0) {
        average = record->quality_sum / record->sessions;
    }
    printf("INSTRUCTOR %s %s skill=%d rate=%d sessions=%d revenue=%d avg=%d\n",
           record->id, record->name, record->skill, record->rate,
           record->sessions, record->revenue, average);
}

static void sort_class_rows(ClassRecord *rows[], int count) {
    for (int index = 1; index < count; index += 1) {
        ClassRecord *key = rows[index];
        int position = index - 1;
        while (position >= 0 && strcmp(rows[position]->id, key->id) > 0) {
            rows[position + 1] = rows[position];
            position -= 1;
        }
        rows[position + 1] = key;
    }
}

static void sort_instructor_rows(Instructor *rows[], int count) {
    for (int index = 1; index < count; index += 1) {
        Instructor *key = rows[index];
        int position = index - 1;
        while (position >= 0 && strcmp(rows[position]->id, key->id) > 0) {
            rows[position + 1] = rows[position];
            position -= 1;
        }
        rows[position + 1] = key;
    }
}

static void list_classes(State *state, const char *mode) {
    int valid = strcmp(mode, "ALL") == 0 || strcmp(mode, "AVAILABLE") == 0 ||
                strcmp(mode, "FULL") == 0;
    if (!valid) {
        printf("ERR SYNTAX\n");
        return;
    }
    ClassRecord *rows[MAX_CLASSES];
    int total = 0;
    for (int index = 0; index < state->class_count; index += 1) {
        rows[total] = &state->classes[index];
        total += 1;
    }
    sort_class_rows(rows, total);
    int shown = 0;
    for (int index = 0; index < total; index += 1) {
        ClassRecord *record = rows[index];
        int used = booked_count(record);
        if (strcmp(mode, "AVAILABLE") == 0 && used >= record->capacity) {
            continue;
        }
        if (strcmp(mode, "FULL") == 0 && used < record->capacity) {
            continue;
        }
        shown += 1;
    }
    printf("LIST CLASSES %s count=%d\n", mode, shown);
    for (int index = 0; index < total; index += 1) {
        ClassRecord *record = rows[index];
        int used = booked_count(record);
        if (strcmp(mode, "AVAILABLE") == 0 && used >= record->capacity) {
            continue;
        }
        if (strcmp(mode, "FULL") == 0 && used < record->capacity) {
            continue;
        }
        print_class_line(record);
    }
}

static void list_instructors(State *state, const char *mode) {
    int valid = strcmp(mode, "ALL") == 0 || strcmp(mode, "IDLE") == 0 ||
                strcmp(mode, "ACTIVE") == 0;
    if (!valid) {
        printf("ERR SYNTAX\n");
        return;
    }
    Instructor *rows[MAX_INSTRUCTORS];
    int total = 0;
    for (int index = 0; index < state->instructor_count; index += 1) {
        rows[total] = &state->instructors[index];
        total += 1;
    }
    sort_instructor_rows(rows, total);
    int shown = 0;
    for (int index = 0; index < total; index += 1) {
        Instructor *record = rows[index];
        if (strcmp(mode, "IDLE") == 0 && record->sessions != 0) {
            continue;
        }
        if (strcmp(mode, "ACTIVE") == 0 && record->sessions == 0) {
            continue;
        }
        shown += 1;
    }
    printf("LIST INSTRUCTORS %s count=%d\n", mode, shown);
    for (int index = 0; index < total; index += 1) {
        Instructor *record = rows[index];
        if (strcmp(mode, "IDLE") == 0 && record->sessions != 0) {
            continue;
        }
        if (strcmp(mode, "ACTIVE") == 0 && record->sessions == 0) {
            continue;
        }
        print_instructor_line(record);
    }
}

void handle_query(State *state, int argc, char tokens[][TOKEN_LEN]) {
    if (argc < 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *sub = tokens[1];
    if (strcmp(sub, "STATS") == 0 && argc == 2) {
        print_stats(state);
        return;
    }
    if (strcmp(sub, "SHOW") == 0 && argc == 4) {
        if (strcmp(tokens[2], "CLASS") == 0) {
            ClassRecord *record = find_class(state, tokens[3]);
            if (record == NULL) {
                printf("ERR NOT_FOUND\n");
                return;
            }
            print_class_line(record);
            return;
        }
        if (strcmp(tokens[2], "INSTRUCTOR") == 0) {
            Instructor *record = find_instructor(state, tokens[3]);
            if (record == NULL) {
                printf("ERR NOT_FOUND\n");
                return;
            }
            print_instructor_line(record);
            return;
        }
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(sub, "LIST") == 0 && (argc == 3 || argc == 4)) {
        const char *mode = argc == 3 ? "ALL" : tokens[3];
        if (strcmp(tokens[2], "CLASSES") == 0) {
            list_classes(state, mode);
            return;
        }
        if (strcmp(tokens[2], "INSTRUCTORS") == 0) {
            list_instructors(state, mode);
            return;
        }
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(sub, "TOP") == 0 && argc == 4) {
        int count = 0;
        if (!parse_int(tokens[3], 1, 20, &count)) {
            printf("ERR RANGE\n");
            return;
        }
        if (strcmp(tokens[2], "CLASSES") == 0) {
            top_classes(state, count);
            return;
        }
        if (strcmp(tokens[2], "INSTRUCTORS") == 0) {
            top_instructors(state, count);
            return;
        }
        printf("ERR SYNTAX\n");
        return;
    }
    printf("ERR SYNTAX\n");
}
