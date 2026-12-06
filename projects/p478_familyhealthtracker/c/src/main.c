#include "app.h"

static void run_report(Store *st, char tokens[][TOKEN_MAX], int count) {
    int limit = 0;
    if (count < 2) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (strcmp(tokens[1], "TOP") == 0) {
        if (count != 4) {
            printf("ERR E_ARGS\n");
            return;
        }
        if (!kind_valid(tokens[2])) {
            printf("ERR E_KIND\n");
            return;
        }
        if (!parse_int_text(tokens[3], &limit)) {
            printf("ERR E_ARGS\n");
            return;
        }
        if (limit < 1 || limit > 50) {
            printf("ERR E_TOP\n");
            return;
        }
        top_report(st, tokens[2], limit);
        return;
    }
    if (strcmp(tokens[1], "ALL") == 0) {
        if (count != 2) {
            printf("ERR E_ARGS\n");
            return;
        }
        report_all(st);
        return;
    }
    if (count != 2) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!is_member_id(tokens[1])) {
        printf("ERR E_ID\n");
        return;
    }
    report_member(st, tokens[1]);
}

static void dispatch(Store *st, char tokens[][TOKEN_MAX], int count) {
    if (strcmp(tokens[0], "MEMBER") == 0) {
        if (count < 2) {
            printf("ERR E_ARGS\n");
            return;
        }
        if (strcmp(tokens[1], "ADD") == 0) {
            member_add(st, tokens, count);
        } else if (strcmp(tokens[1], "SET") == 0) {
            member_set(st, tokens, count);
        } else if (strcmp(tokens[1], "DEL") == 0) {
            member_del(st, tokens, count);
        } else {
            printf("ERR E_CMD\n");
        }
        return;
    }
    if (strcmp(tokens[0], "VITAL") == 0) {
        vital_add(st, tokens, count);
    } else if (strcmp(tokens[0], "GOAL") == 0) {
        goal_set(st, tokens, count);
    } else if (strcmp(tokens[0], "EVENT") == 0) {
        event_add(st, tokens, count);
    } else if (strcmp(tokens[0], "COMPLETE") == 0) {
        event_complete(st, tokens, count);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR E_ARGS\n");
        } else {
            undo_last(st);
        }
    } else if (strcmp(tokens[0], "REPORT") == 0) {
        run_report(st, tokens, count);
    } else {
        printf("ERR E_CMD\n");
    }
}

int main(void) {
    Store st;
    char line[512];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    int count = 0;
    init_store(&st);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_quit_line(line)) {
            break;
        }
        count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        dispatch(&st, tokens, count);
    }
    return 0;
}
