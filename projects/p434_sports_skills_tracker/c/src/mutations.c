#include "app.h"

void do_add(Store *store, char tokens[][TOKEN_BUF], int count) {
    long long difficulty = 0;
    long long target = 0;
    Skill skill;
    if (count != 6) {
        puts("ERR ARGS");
        return;
    }
    if (!is_ident(tokens[1], MAX_ID_LEN)) {
        puts("ERR ARGS");
        return;
    }
    if (!is_ident(tokens[2], MAX_NAME_LEN)) {
        puts("ERR ARGS");
        return;
    }
    if (!is_ident(tokens[3], MAX_CATEGORY_LEN)) {
        puts("ERR ARGS");
        return;
    }
    if (!parse_int(tokens[4], &difficulty) || !parse_int(tokens[5], &target)) {
        puts("ERR ARGS");
        return;
    }
    if (difficulty < 1 || difficulty > 10) {
        puts("ERR RANGE");
        return;
    }
    if (target < 1 || target > 1000000) {
        puts("ERR RANGE");
        return;
    }
    if (store_get(store, tokens[1]) != NULL) {
        puts("ERR DUP_ID");
        return;
    }
    if (store_count(store) >= MAX_SKILLS) {
        puts("ERR FULL");
        return;
    }
    skill_init(&skill, tokens[1], tokens[2], tokens[3], (int)difficulty, (int)target);
    store_add(store, &skill);
    history_record(store, 0, &skill);
    printf("OK ADD %s\n", tokens[1]);
}

void do_log(Store *store, char tokens[][TOKEN_BUF], int count) {
    long long reps = 0;
    long long points = 0;
    Skill *skill;
    if (count != 4) {
        puts("ERR ARGS");
        return;
    }
    if (!parse_int(tokens[2], &reps) || !parse_int(tokens[3], &points)) {
        puts("ERR ARGS");
        return;
    }
    if (reps < 1 || reps > 1000 || points < 0 || points > 1000) {
        puts("ERR RANGE");
        return;
    }
    skill = store_get(store, tokens[1]);
    if (skill == NULL) {
        puts("ERR NO_ID");
        return;
    }
    history_record(store, 1, skill);
    skill->total_reps += reps;
    skill->total_points += points;
    if (points > skill->best) {
        skill->best = points;
    }
    skill->log_count += 1;
    printf("OK LOG %s %d\n", skill->sid, progress_of(skill));
}

void do_set(Store *store, char tokens[][TOKEN_BUF], int count) {
    long long value = 0;
    Skill *skill;
    const char *field;
    if (count != 4) {
        puts("ERR ARGS");
        return;
    }
    skill = store_get(store, tokens[1]);
    if (skill == NULL) {
        puts("ERR NO_ID");
        return;
    }
    field = tokens[2];
    if (strcmp(field, "difficulty") == 0) {
        if (!parse_int(tokens[3], &value)) {
            puts("ERR ARGS");
            return;
        }
        if (value < 1 || value > 10) {
            puts("ERR RANGE");
            return;
        }
        history_record(store, 1, skill);
        skill->difficulty = (int)value;
    } else if (strcmp(field, "target") == 0) {
        if (!parse_int(tokens[3], &value)) {
            puts("ERR ARGS");
            return;
        }
        if (value < 1 || value > 1000000) {
            puts("ERR RANGE");
            return;
        }
        history_record(store, 1, skill);
        skill->target = (int)value;
    } else if (strcmp(field, "status") == 0) {
        int idx = status_index(tokens[3]);
        if (idx < 0) {
            puts("ERR STATUS");
            return;
        }
        history_record(store, 1, skill);
        skill->status = idx;
    } else {
        puts("ERR FIELD");
        return;
    }
    printf("OK SET %s %s %s\n", skill->sid, field, tokens[3]);
}

void do_del(Store *store, char tokens[][TOKEN_BUF], int count) {
    int idx;
    if (count != 2) {
        puts("ERR ARGS");
        return;
    }
    if (!is_ident(tokens[1], MAX_ID_LEN)) {
        puts("ERR ARGS");
        return;
    }
    idx = store_find(store, tokens[1]);
    if (idx < 0) {
        puts("ERR NO_ID");
        return;
    }
    history_record(store, 1, &store->skills[idx]);
    store_remove_at(store, idx);
    printf("OK DEL %s\n", tokens[1]);
}
