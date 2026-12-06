#include "app.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

static Store store;
static History history;

static const char *handle_add_member(char **tokens, int count) {
    if (count != 4) {
        return "SYNTAX";
    }
    char ident[ID_LEN];
    char skill[ID_LEN];
    int rate = 0;
    if (!parse_ident(tokens[1], ident) || !parse_ident(tokens[2], skill) || !parse_positive(tokens[3], &rate)) {
        return "ARG";
    }
    const char *err = mut_add_member(&store, ident, skill, rate);
    if (err != NULL) {
        return err;
    }
    history_add_member(&history, ident);
    printf("OK %s\n", ident);
    return NULL;
}

static const char *handle_add_task(char **tokens, int count) {
    if (count != 6) {
        return "SYNTAX";
    }
    char ident[ID_LEN];
    char skill[ID_LEN];
    char dep[ID_LEN];
    int duration = 0;
    int priority = 0;
    if (!parse_ident(tokens[1], ident) || !parse_ident(tokens[2], skill)) {
        return "ARG";
    }
    if (!parse_positive(tokens[3], &duration) || !parse_priority(tokens[4], &priority)) {
        return "ARG";
    }
    if (strcmp(tokens[5], "-") == 0) {
        snprintf(dep, ID_LEN, "-");
    } else if (!parse_ident(tokens[5], dep)) {
        return "ARG";
    }
    const char *err = mut_add_task(&store, ident, skill, duration, priority, dep);
    if (err != NULL) {
        return err;
    }
    history_add_task(&history, ident);
    printf("OK %s\n", ident);
    return NULL;
}

static const char *handle_assign(char **tokens, int count) {
    if (count != 3) {
        return "SYNTAX";
    }
    char task_id[ID_LEN];
    char member_id[ID_LEN];
    if (!parse_ident(tokens[1], task_id) || !parse_ident(tokens[2], member_id)) {
        return "ARG";
    }
    const char *err = mut_assign(&store, task_id, member_id);
    if (err != NULL) {
        return err;
    }
    history_assign(&history, task_id, member_id);
    printf("OK\n");
    return NULL;
}

static const char *handle_start(char **tokens, int count) {
    if (count != 2) {
        return "SYNTAX";
    }
    char task_id[ID_LEN];
    if (!parse_ident(tokens[1], task_id)) {
        return "ARG";
    }
    const char *err = mut_start(&store, task_id);
    if (err != NULL) {
        return err;
    }
    Task *task = store_find_task(&store, task_id);
    history_start(&history, task_id, task->member, task->cost, task->duration);
    printf("OK\n");
    return NULL;
}

static const char *handle_complete(char **tokens, int count) {
    if (count != 2) {
        return "SYNTAX";
    }
    char task_id[ID_LEN];
    if (!parse_ident(tokens[1], task_id)) {
        return "ARG";
    }
    const char *err = mut_complete(&store, task_id);
    if (err != NULL) {
        return err;
    }
    Task *task = store_find_task(&store, task_id);
    history_complete(&history, task_id, task->member);
    printf("OK\n");
    return NULL;
}

static const char *handle(char **tokens, int count) {
    if (strcmp(tokens[0], "INIT") == 0) {
        if (count != 2) {
            return "SYNTAX";
        }
        long long budget = 0;
        if (!parse_non_negative(tokens[1], &budget)) {
            return "ARG";
        }
        store_reset(&store, budget);
        history_clear(&history);
        printf("OK\n");
        return NULL;
    }
    if (strcmp(tokens[0], "ADD_MEMBER") == 0) {
        return handle_add_member(tokens, count);
    }
    if (strcmp(tokens[0], "ADD_TASK") == 0) {
        return handle_add_task(tokens, count);
    }
    if (strcmp(tokens[0], "ASSIGN") == 0) {
        return handle_assign(tokens, count);
    }
    if (strcmp(tokens[0], "START") == 0) {
        return handle_start(tokens, count);
    }
    if (strcmp(tokens[0], "COMPLETE") == 0) {
        return handle_complete(tokens, count);
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            return "SYNTAX";
        }
        const char *err = history_undo(&store, &history);
        if (err == NULL) {
            printf("OK\n");
        }
        return err;
    }
    if (strcmp(tokens[0], "QUERY") == 0) {
        return query_dispatch(&store, &tokens[1], count - 1);
    }
    if (strcmp(tokens[0], "RANK") == 0) {
        if (count != 3) {
            return "SYNTAX";
        }
        long long limit = 0;
        if (!parse_non_negative(tokens[2], &limit)) {
            return "ARG";
        }
        return rank_dispatch(&store, tokens[1], (int)limit);
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        if (count != 1) {
            return "SYNTAX";
        }
        return stats_report(&store);
    }
    return "UNKNOWN";
}

int main(void) {
    char line[4096];
    char *tokens[TOKEN_MAX];
    store_reset(&store, 0);
    history_clear(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        const char *err = handle(tokens, count);
        if (err != NULL) {
            printf("ERR %s\n", err);
        }
    }
    return 0;
}
