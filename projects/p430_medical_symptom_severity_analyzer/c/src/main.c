#include "app.h"

static void print_rows(Record *rows, int count) {
    for (int index = 0; index < count; index += 1) {
        printf("ROW %d %s %d %d %d\n", rows[index].id, rows[index].sym,
               rows[index].day, rows[index].severity, rows[index].duration);
    }
    printf("COUNT %d\n", count);
}

void handle_command(char tokens[][TOKEN_LEN], int count, Store *store,
                    History *history) {
    if (strcmp(tokens[0], "LOG") == 0) {
        if (count != 5) {
            printf("ERR SYNTAX\n");
            return;
        }
        int day = 0;
        int severity = 0;
        int duration = 0;
        if (!parse_integer(tokens[2], &day) ||
            !parse_integer(tokens[3], &severity) ||
            !parse_integer(tokens[4], &duration)) {
            printf("ERR SYNTAX\n");
            return;
        }
        MutationResult result = create_record(store, tokens[1], day, severity,
                                               duration);
        if (!result.ok) {
            printf("ERR %s\n", result.error);
            return;
        }
        history_record(history, result.kind, &result.rec);
        printf("OK LOG %d\n", result.rec.id);
        return;
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        if (count != 4) {
            printf("ERR SYNTAX\n");
            return;
        }
        int record_id = 0;
        int severity = 0;
        int duration = 0;
        if (!parse_integer(tokens[1], &record_id) ||
            !parse_integer(tokens[2], &severity) ||
            !parse_integer(tokens[3], &duration)) {
            printf("ERR SYNTAX\n");
            return;
        }
        MutationResult result = update_record(store, record_id, severity,
                                               duration);
        if (!result.ok) {
            printf("ERR %s\n", result.error);
            return;
        }
        history_record(history, result.kind, &result.rec);
        printf("OK UPDATE %d\n", record_id);
        return;
    }
    if (strcmp(tokens[0], "DELETE") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        int record_id = 0;
        if (!parse_integer(tokens[1], &record_id)) {
            printf("ERR SYNTAX\n");
            return;
        }
        MutationResult result = delete_record(store, record_id);
        if (!result.ok) {
            printf("ERR %s\n", result.error);
            return;
        }
        history_record(history, result.kind, &result.rec);
        printf("OK DELETE %d\n", record_id);
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        UndoResult result = history_undo(history, store);
        if (!result.ok) {
            printf("ERR %s\n", result.error);
            return;
        }
        printf("OK UNDO %s %d\n", kind_name(result.kind), result.id);
        return;
    }
    if (strcmp(tokens[0], "LIST") == 0) {
        if (count != 4) {
            printf("ERR SYNTAX\n");
            return;
        }
        int start = 0;
        int end = 0;
        if (!parse_integer(tokens[2], &start) || !parse_integer(tokens[3], &end)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (strcmp(tokens[1], "*") != 0 && !is_sym(tokens[1])) {
            printf("ERR SYM\n");
            return;
        }
        if (start < 1 || end > 10000 || start > end) {
            printf("ERR RANGE\n");
            return;
        }
        Record rows[MAX_RECORDS];
        int total = filter_range(store, tokens[1], start, end, rows, MAX_RECORDS);
        print_rows(rows, total);
        return;
    }
    if (strcmp(tokens[0], "RANK") == 0) {
        if (count != 2 && count != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        int limit = 0;
        if (!parse_integer(tokens[1], &limit)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (limit < 1 || limit > 1000) {
            printf("ERR ARG\n");
            return;
        }
        const char *sym = count == 3 ? tokens[2] : "*";
        if (strcmp(sym, "*") != 0 && !is_sym(sym)) {
            printf("ERR SYM\n");
            return;
        }
        Record rows[MAX_RECORDS];
        int total = rank_records(store, limit, sym, rows, MAX_RECORDS);
        for (int index = 0; index < total; index += 1) {
            printf("RANK %d %d %s %d %d %d\n", index + 1, rows[index].id,
                   rows[index].sym, rows[index].day, rows[index].severity,
                   rows[index].duration);
        }
        printf("COUNT %d\n", total);
        return;
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (strcmp(tokens[1], "*") != 0 && !is_sym(tokens[1])) {
            printf("ERR SYM\n");
            return;
        }
        char line[512];
        compute_stats(store, tokens[1], line, 512);
        printf("%s\n", line);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history.size = 0;
    char line[4096];
    while (fgets(line, 4096, stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "EOF") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        handle_command(tokens, count, &store, &history);
    }
    return 0;
}
