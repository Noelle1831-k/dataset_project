#define _POSIX_C_SOURCE 200809L

#include <sys/types.h>

#include "app.h"

void cmd_stat(State *st, char args[][TOKEN_LEN], int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int fid = 0;
    if (!parse_id(args[0], &fid)) {
        printf("ERR ARG\n");
        return;
    }
    StatReport report;
    if (!stat_report(st, fid, &report)) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    printf("OK %d %s %lld %lld %lld %lld %d %d %d\n", report.id, report.path, report.own,
           report.files, report.total, report.total_files, report.depth, report.children,
           report.descendants);
    free(report.path);
}

void cmd_top(State *st, char args[][TOKEN_LEN], int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long count = 0;
    if (!parse_int(args[0], &count) || count <= 0) {
        printf("ERR ARG\n");
        return;
    }
    RankRow rows[MAX_FOLDERS];
    int found = build_ranked(st, rows);
    int limit = found;
    if (count < (long long)found) {
        limit = (int)count;
    }
    printf("OK %d\n", limit);
    for (int i = 0; i < limit; i += 1) {
        printf("%d %s %lld %lld\n", rows[i].id, rows[i].path, rows[i].total, rows[i].files);
    }
    free_ranked_rows(rows, found);
}

void cmd_range(State *st, char args[][TOKEN_LEN], int argc) {
    if (argc != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long low = 0;
    long long high = 0;
    if (!parse_nonneg(args[0], &low) || !parse_nonneg(args[1], &high)) {
        printf("ERR ARG\n");
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    RangeRow rows[MAX_FOLDERS];
    int found = build_range_rows(st, low, high, rows);
    printf("OK %d\n", found);
    for (int i = 0; i < found; i += 1) {
        printf("%d %s %lld %lld\n", rows[i].id, rows[i].path, rows[i].size, rows[i].files);
    }
    free_range_rows(rows, found);
}

void dispatch(State *st, char tokens[][TOKEN_LEN], int count) {
    char command[TOKEN_LEN];
    command_of(tokens, count, command);
    int argc = count - 1;
    if (strcmp(command, "ADD") == 0) {
        cmd_add(st, tokens + 1, argc);
        return;
    }
    if (strcmp(command, "UPD") == 0) {
        cmd_update(st, tokens + 1, argc);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        cmd_delete(st, tokens + 1, argc);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (argc != 0) {
            printf("ERR SYNTAX\n");
        } else {
            cmd_undo(st);
        }
        return;
    }
    if (strcmp(command, "STAT") == 0) {
        cmd_stat(st, tokens + 1, argc);
        return;
    }
    if (strcmp(command, "TOP") == 0) {
        cmd_top(st, tokens + 1, argc);
        return;
    }
    if (strcmp(command, "RANGE") == 0) {
        cmd_range(st, tokens + 1, argc);
        return;
    }
    if (strcmp(command, "AGG") == 0) {
        if (argc != 0) {
            printf("ERR SYNTAX\n");
        } else {
            print_aggregate(st);
        }
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    State st;
    state_init(&st);
    char *line = NULL;
    size_t cap = 0;
    ssize_t nread = 0;
    while ((nread = getline(&line, &cap, stdin)) != -1) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[TOKEN_LEN];
        command_of(tokens, count, command);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&st, tokens, count);
    }
    free(line);
    state_free(&st);
    return 0;
}
