#include "app.h"

static void append_line(char *out, size_t capacity, const char *line) {
    size_t used = strlen(out);
    size_t length = strlen(line);
    if (used + length + 2 > capacity) {
        return;
    }
    memcpy(out + used, line, length);
    out[used + length] = '\n';
    out[used + length + 1] = '\0';
}

int execute(State *state, History *history, const Tokens *tokens,
            char *output, size_t capacity) {
    output[0] = '\0';
    const char *command = tokens->items[0];
    if (strcmp(command, "DEVICE") == 0) {
        if (tokens->count != 3) {
            append_line(output, capacity, "ERR SYNTAX");
            return 0;
        }
        const char *id = tokens->items[1];
        int trust = 0;
        if (!parse_is_id(id) ||
            !parse_ranged(tokens->items[2], 0, 1000, &trust, false)) {
            append_line(output, capacity, "ERR ARG");
            return 0;
        }
        State saved;
        store_snapshot(&saved, state);
        Outcome outcome = mutations_create(state, id, trust);
        if (outcome.ok) {
            history_push(history, &saved);
        }
        append_line(output, capacity, outcome.line);
        return 0;
    }
    if (strcmp(command, "SCAN") == 0) {
        if (tokens->count != 4) {
            append_line(output, capacity, "ERR SYNTAX");
            return 0;
        }
        const char *id = tokens->items[1];
        int severity = 0;
        int duration = 0;
        bool valid = parse_is_id(id);
        if (!parse_ranged(tokens->items[2], 1, 100, &severity, false)) {
            valid = false;
        }
        if (!parse_ranged(tokens->items[3], 0, 10000, &duration, false)) {
            valid = false;
        }
        if (!valid) {
            append_line(output, capacity, "ERR ARG");
            return 0;
        }
        State saved;
        store_snapshot(&saved, state);
        Outcome outcome = mutations_scan(state, id, severity, duration);
        if (outcome.ok) {
            history_push(history, &saved);
        }
        append_line(output, capacity, outcome.line);
        return 0;
    }
    if (strcmp(command, "PATCH") == 0) {
        if (tokens->count != 3) {
            append_line(output, capacity, "ERR SYNTAX");
            return 0;
        }
        const char *id = tokens->items[1];
        int delta = 0;
        if (!parse_is_id(id) ||
            !parse_ranged(tokens->items[2], -500, 500, &delta, true)) {
            append_line(output, capacity, "ERR ARG");
            return 0;
        }
        State saved;
        store_snapshot(&saved, state);
        Outcome outcome = mutations_patch(state, id, delta);
        if (outcome.ok) {
            history_push(history, &saved);
        }
        append_line(output, capacity, outcome.line);
        return 0;
    }
    if (strcmp(command, "LIST") == 0) {
        if (tokens->count != 2) {
            append_line(output, capacity, "ERR SYNTAX");
            return 0;
        }
        int minimum = 0;
        if (!parse_ranged(tokens->items[1], 0, 1000, &minimum, false)) {
            append_line(output, capacity, "ERR ARG");
            return 0;
        }
        Device *chosen[MAX_DEVICES];
        int chosen_count = query_at_risk(state, minimum, chosen, MAX_DEVICES);
        ranking_sort(chosen, chosen_count);
        char line_buffer[128];
        for (int i = 0; i < chosen_count; i += 1) {
            store_format(chosen[i], line_buffer, sizeof(line_buffer));
            append_line(output, capacity, line_buffer);
        }
        snprintf(line_buffer, sizeof(line_buffer), "END %d", chosen_count);
        append_line(output, capacity, line_buffer);
        return 0;
    }
    if (strcmp(command, "TOP") == 0) {
        if (tokens->count != 2) {
            append_line(output, capacity, "ERR SYNTAX");
            return 0;
        }
        int limit = 0;
        if (!parse_ranged(tokens->items[1], 1, 256, &limit, false)) {
            append_line(output, capacity, "ERR ARG");
            return 0;
        }
        Device *chosen[MAX_DEVICES];
        int chosen_count = query_all(state, chosen, MAX_DEVICES);
        chosen_count = ranking_top(chosen, chosen_count, limit);
        char line_buffer[128];
        for (int i = 0; i < chosen_count; i += 1) {
            store_format(chosen[i], line_buffer, sizeof(line_buffer));
            append_line(output, capacity, line_buffer);
        }
        snprintf(line_buffer, sizeof(line_buffer), "END %d", chosen_count);
        append_line(output, capacity, line_buffer);
        return 0;
    }
    if (strcmp(command, "STATS") == 0) {
        if (tokens->count != 1) {
            append_line(output, capacity, "ERR SYNTAX");
            return 0;
        }
        char stats[256];
        analytics_stats(state, stats, sizeof(stats));
        append_line(output, capacity, stats);
        return 0;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (tokens->count != 1) {
            append_line(output, capacity, "ERR SYNTAX");
            return 0;
        }
        if (!history_has_undo(history)) {
            append_line(output, capacity, "ERR NO_UNDO");
            return 0;
        }
        int remaining = history_undo(history, state);
        snprintf(output, capacity, "OK UNDO %d\n", remaining);
        return 0;
    }
    if (strcmp(command, "QUIT") == 0) {
        if (tokens->count != 1) {
            append_line(output, capacity, "ERR SYNTAX");
            return 0;
        }
        return 1;
    }
    append_line(output, capacity, "ERR UNKNOWN");
    return 0;
}

int app_run(void) {
    State state;
    History history;
    Tokens tokens;
    char line[2048];
    char output[32768];
    store_init(&state);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        parse_tokens(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        int quit = execute(&state, &history, &tokens, output, sizeof(output));
        if (output[0] != '\0') {
            fputs(output, stdout);
        }
        if (quit != 0) {
            break;
        }
    }
    return 0;
}

int main(void) {
    return app_run();
}
