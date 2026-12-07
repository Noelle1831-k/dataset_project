#include "app.h"

static void print_line(const char *line) {
    printf("%s\n", line);
}

static void handle_command(char tokens[][MAX_TOKEN], int count, Store *store, Mutations *mutations) {
    char out[OUTPUT_CAP];
    if (strcmp(tokens[0], "SCAN") == 0) {
        if (count != 5) {
            print_line("ERR SYNTAX");
            return;
        }
        if (!valid_id(tokens[1])) {
            print_line("ERR ID");
            return;
        }
        if (!valid_name(tokens[2])) {
            print_line("ERR NAME");
            return;
        }
        int severity = 0;
        if (!parse_severity(tokens[3], &severity)) {
            print_line("ERR SEVERITY");
            return;
        }
        long long size = 0;
        if (!parse_size(tokens[4], &size)) {
            print_line("ERR SIZE");
            return;
        }
        mutations_scan(mutations, tokens[1], tokens[2], severity, size, out, sizeof(out));
        print_line(out);
        return;
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        if (count != 4) {
            print_line("ERR SYNTAX");
            return;
        }
        if (!valid_id(tokens[1])) {
            print_line("ERR ID");
            return;
        }
        int severity = 0;
        if (!parse_severity(tokens[2], &severity)) {
            print_line("ERR SEVERITY");
            return;
        }
        long long size = 0;
        if (!parse_size(tokens[3], &size)) {
            print_line("ERR SIZE");
            return;
        }
        mutations_update(mutations, tokens[1], severity, size, out, sizeof(out));
        print_line(out);
        return;
    }
    if (strcmp(tokens[0], "ISOLATE") == 0 || strcmp(tokens[0], "PURGE") == 0) {
        if (count != 2) {
            print_line("ERR SYNTAX");
            return;
        }
        if (!valid_id(tokens[1])) {
            print_line("ERR ID");
            return;
        }
        if (strcmp(tokens[0], "ISOLATE") == 0) {
            mutations_isolate(mutations, tokens[1], out, sizeof(out));
        } else {
            mutations_purge(mutations, tokens[1], out, sizeof(out));
        }
        print_line(out);
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        if (count > 2) {
            print_line("ERR SYNTAX");
            return;
        }
        int steps = 1;
        if (count == 2) {
            long long parsed = 0;
            if (!parse_int_strict(tokens[1], &parsed) || parsed < 1 || parsed > 100) {
                print_line("ERR UNDO_RANGE");
                return;
            }
            steps = (int)parsed;
        }
        mutations_undo(mutations, steps, out, sizeof(out));
        print_line(out);
        return;
    }
    if (strcmp(tokens[0], "AUDIT") == 0) {
        if (count < 2 || count > 3) {
            print_line("ERR SYNTAX");
            return;
        }
        int status = parse_status(tokens[1]);
        if (status < 0) {
            print_line("ERR STATUS");
            return;
        }
        int limit = 20;
        if (count == 3 && !parse_limit(tokens[2], &limit)) {
            print_line("ERR LIMIT");
            return;
        }
        query_audit(store, status, limit, out, sizeof(out));
        fputs(out, stdout);
        return;
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        if (count != 1) {
            print_line("ERR SYNTAX");
            return;
        }
        analytics_summary(store, out, sizeof(out));
        print_line(out);
        return;
    }
    print_line("ERR SYNTAX");
}

int main(void) {
    Store store;
    History history;
    Mutations mutations;
    store_init(&store);
    history_init(&history);
    mutations_init(&mutations, &store, &history);
    char raw[512];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        int count = tokenize_line(raw, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (count == 1 && strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        handle_command(tokens, count, &store, &mutations);
    }
    return 0;
}
