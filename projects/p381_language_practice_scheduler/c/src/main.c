#include "app.h"

static int is_mutation(const char *command) {
    return strcmp(command, "ADD") == 0 || strcmp(command, "LOG") == 0 ||
           strcmp(command, "UPD") == 0 || strcmp(command, "DEL") == 0;
}

static Command parse_mutation(const char *command, char *tokens[], int n) {
    if (strcmp(command, "ADD") == 0) {
        return parse_add(tokens, n);
    }
    if (strcmp(command, "LOG") == 0) {
        return parse_log(tokens, n);
    }
    if (strcmp(command, "UPD") == 0) {
        return parse_upd(tokens, n);
    }
    return parse_del(tokens, n);
}

static void execute(Store *store, History *history, char *tokens[], int n, Out *out) {
    const char *command = tokens[0];
    char buffer[MAX_LINE_LEN];
    if (is_mutation(command)) {
        Command cmd = parse_mutation(command, tokens, n);
        if (cmd.error != NULL) {
            out_add(out, cmd.error);
            return;
        }
        MutationResult result = dispatch_mutation(store, command, &cmd);
        if (result.error != NULL) {
            out_add(out, result.error);
            return;
        }
        if (result.has_record) {
            history_push(history, &result.record);
        }
        out_add(out, result.message);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (n != 1) {
            out_add(out, "ERR SYNTAX");
            return;
        }
        history_undo(store, history, buffer, sizeof(buffer));
        out_add(out, buffer);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        Command cmd = parse_query(tokens, n);
        if (cmd.error != NULL) {
            out_add(out, cmd.error);
            return;
        }
        run_query(store, &cmd, out);
        return;
    }
    if (strcmp(command, "PLAN") == 0) {
        Command cmd = parse_plan(tokens, n);
        if (cmd.error != NULL) {
            out_add(out, cmd.error);
            return;
        }
        run_plan(store, cmd.value, out);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        Command cmd = parse_rank(tokens, n);
        if (cmd.error != NULL) {
            out_add(out, cmd.error);
            return;
        }
        run_rank(store, cmd.value, out);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (n != 1) {
            out_add(out, "ERR SYNTAX");
            return;
        }
        analytics_stats(store, buffer, sizeof(buffer));
        out_add(out, buffer);
        return;
    }
    out_add(out, "ERR SYNTAX");
}

int main(void) {
    static Store store;
    static History history;
    static Out out;
    static char line[2048];
    char *tokens[MAX_TOKENS];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_blank(line)) {
            continue;
        }
        int n = tokenize(line, tokens, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        out_init(&out);
        execute(&store, &history, tokens, n, &out);
        for (int i = 0; i < out.count; ++i) {
            printf("%s\n", out.lines[i]);
        }
    }
    return 0;
}
