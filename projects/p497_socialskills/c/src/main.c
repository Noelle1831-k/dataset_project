#include "app.h"

static void handle_user(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_uid(tokens[1]) || !is_name(tokens[2])) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *err = create_user(store, history, tokens[1], tokens[2]);
    if (err != NULL) {
        printf("%s\n", err);
        return;
    }
    printf("OK USER %s\n", tokens[1]);
}

static void handle_score(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_uid(tokens[1])) {
        printf("ERR SYNTAX\n");
        return;
    }
    int skill = skill_index(tokens[2]);
    if (skill < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long delta = 0;
    if (!parse_int(tokens[3], &delta)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!in_range(delta, -100, 100)) {
        printf("ERR RANGE\n");
        return;
    }
    int value = 0;
    const char *err = apply_score(store, history, tokens[1], skill, delta, &value);
    if (err != NULL) {
        printf("%s\n", err);
        return;
    }
    printf("OK SCORE %s %s %d\n", tokens[1], tokens[2], value);
}

static void handle_log(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_uid(tokens[1])) {
        printf("ERR SYNTAX\n");
        return;
    }
    int skill = skill_index(tokens[2]);
    if (skill < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long minutes = 0;
    if (!parse_int(tokens[3], &minutes)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!in_range(minutes, 1, 600)) {
        printf("ERR RANGE\n");
        return;
    }
    int value = 0;
    const char *err = apply_log(store, history, tokens[1], skill, minutes, &value);
    if (err != NULL) {
        printf("%s\n", err);
        return;
    }
    printf("OK LOG %s %s %d\n", tokens[1], tokens[2], value);
}

static void handle_goal(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_uid(tokens[1])) {
        printf("ERR SYNTAX\n");
        return;
    }
    int skill = skill_index(tokens[2]);
    if (skill < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long target = 0;
    if (!parse_int(tokens[3], &target)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!in_range(target, 0, 1000)) {
        printf("ERR RANGE\n");
        return;
    }
    const char *err = set_goal(store, history, tokens[1], skill, target);
    if (err != NULL) {
        printf("%s\n", err);
        return;
    }
    printf("OK GOAL %s %s %lld\n", tokens[1], tokens[2], target);
}

static void handle_del(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_uid(tokens[1])) {
        printf("ERR SYNTAX\n");
        return;
    }
    char name[24];
    const char *err = delete_user(store, history, tokens[1], name, 24);
    if (err != NULL) {
        printf("%s\n", err);
        return;
    }
    printf("OK DEL %s %s\n", tokens[1], name);
}

static void handle_undo(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    long long steps = 0;
    if (!parse_int(tokens[1], &steps)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!in_range(steps, 1, 100)) {
        printf("ERR RANGE\n");
        return;
    }
    int done = history_undo(history, store, (int)steps);
    printf("OK UNDO %d\n", done);
}

static void handle_top(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    long long limit = 0;
    if (!parse_int(tokens[1], &limit)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!in_range(limit, 1, 100)) {
        printf("ERR RANGE\n");
        return;
    }
    int skill = skill_index(tokens[2]);
    if (skill < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (store_count(store) == 0) {
        printf("EMPTY\n");
        return;
    }
    User ranked[MAX_USERS];
    int total = top_users(store, skill, (int)limit, ranked, MAX_USERS);
    for (int pos = 0; pos < total; pos += 1) {
        char line[LINE_LEN];
        format_rank(pos + 1, &ranked[pos], skill, line, LINE_LEN);
        printf("%s\n", line);
    }
}

static void handle_stats(Store *store, History *history, int count) {
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    char lines[8][LINE_LEN];
    int used = 0;
    stats_report(store, history_depth(history), lines, &used);
    for (int pos = 0; pos < used; pos += 1) {
        printf("%s\n", lines[pos]);
    }
}

static void dispatch(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    const char *verb = tokens[0];
    if (strcmp(verb, "USER") == 0) {
        handle_user(store, history, tokens, count);
    } else if (strcmp(verb, "SCORE") == 0) {
        handle_score(store, history, tokens, count);
    } else if (strcmp(verb, "LOG") == 0) {
        handle_log(store, history, tokens, count);
    } else if (strcmp(verb, "GOAL") == 0) {
        handle_goal(store, history, tokens, count);
    } else if (strcmp(verb, "DEL") == 0) {
        handle_del(store, history, tokens, count);
    } else if (strcmp(verb, "UNDO") == 0) {
        handle_undo(store, history, tokens, count);
    } else if (strcmp(verb, "TOP") == 0) {
        handle_top(store, tokens, count);
    } else if (strcmp(verb, "STATS") == 0) {
        handle_stats(store, history, count);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[LINE_LEN];
    while (fgets(line, LINE_LEN, stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "quit") == 0 || strcmp(tokens[0], "EOF") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    return 0;
}
