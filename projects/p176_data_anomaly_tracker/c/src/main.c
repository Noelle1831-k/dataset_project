#include "app.h"
#include <ctype.h>

static void route_query(State *state, const TokenList *tokens, char *out, int cap) {
    if (tokens->count != 4) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    if (!valid_id(tokens->items[1])) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    long long low = 0;
    long long high = 0;
    if (!parse_bounds(tokens, 2, &low, &high)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    int index = find_series(state, tokens->items[1]);
    if (index < 0) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    query_range(state, &state->series[index], low, high, out, cap);
}

static void execute(State *state, const char *line, char *out, int cap) {
    TokenList tokens;
    tokenize(line, &tokens);
    out[0] = '\0';
    if (tokens.count == 0) {
        return;
    }
    char command[32];
    snprintf(command, sizeof(command), "%s", tokens.items[0]);
    for (int i = 0; command[i] != '\0'; i += 1) {
        command[i] = (char)toupper((unsigned char)command[i]);
    }
    if (strcmp(command, "QUIT") == 0) {
        return;
    } else if (strcmp(command, "SERIES") == 0) {
        create_series(state, &tokens, out, cap);
    } else if (strcmp(command, "DELETE") == 0) {
        delete_series(state, &tokens, out, cap);
    } else if (strcmp(command, "OBSERVE") == 0) {
        observe(state, &tokens, out, cap);
    } else if (strcmp(command, "ANALYZE") == 0) {
        analyze(state, &tokens, out, cap);
    } else if (strcmp(command, "ACK") == 0) {
        acknowledge(state, &tokens, out, cap);
    } else if (strcmp(command, "QUERY") == 0) {
        route_query(state, &tokens, out, cap);
    } else if (strcmp(command, "RANK") == 0) {
        rank_series(state, &tokens, out, cap);
    } else if (strcmp(command, "STATS") == 0) {
        if (tokens.count == 1) {
            global_stats(state, out, cap);
        } else {
            snprintf(out, (size_t)cap, "ERR SYNTAX");
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (tokens.count == 1) {
            undo(state, out, cap);
        } else {
            snprintf(out, (size_t)cap, "ERR SYNTAX");
        }
    } else {
        snprintf(out, (size_t)cap, "ERR UNKNOWN");
    }
}

int main(void) {
    State state;
    state_init(&state);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char output[OUT_SIZE];
        execute(&state, line, output, OUT_SIZE);
        if (output[0] != '\0') {
            printf("%s\n", output);
        }
        char marker[512];
        snprintf(marker, sizeof(marker), "%s", line);
        size_t length = strlen(marker);
        while (length > 0) {
            char last = marker[length - 1];
            if (last != ' ' && last != '\t' && last != '\r' && last != '\n') {
                break;
            }
            length -= 1;
        }
        marker[length] = '\0';
        for (int i = 0; marker[i] != '\0'; i += 1) {
            marker[i] = (char)toupper((unsigned char)marker[i]);
        }
        if (strcmp(marker, "QUIT") == 0) {
            break;
        }
    }
    state_free(&state);
    return 0;
}
