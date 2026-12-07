#include "app.h"

static const char *require_length(int count, int expected) {
    if (count != expected) {
        return "SYNTAX";
    }
    return NULL;
}

static const char *dispatch(State *state, char tokens[][MAX_TOKEN], int count, char *output, size_t size) {
    const char *error = NULL;
    if (strcmp(tokens[0], "INIT") == 0) {
        error = require_length(count, 3);
        if (error != NULL) {
            return error;
        }
        int width = 0;
        int height = 0;
        error = parse_int(tokens[1], &width);
        if (error != NULL) {
            return error;
        }
        error = parse_int(tokens[2], &height);
        if (error != NULL) {
            return error;
        }
        if (width < 1 || width > MAX_DIM || height < 1 || height > MAX_DIM) {
            return "RANGE";
        }
        init_state(state, width, height);
        snprintf(output, size, "OK INIT %d %d", width, height);
        return NULL;
    }
    if (strcmp(tokens[0], "TILE") == 0) {
        if (count < 2) {
            return "SYNTAX";
        }
        if (strcmp(tokens[1], "ADD") == 0) {
            error = require_length(count, 7);
            if (error != NULL) {
                return error;
            }
            if (!valid_id(tokens[2])) {
                return "ID";
            }
            int kind = 0;
            int x = 0;
            int y = 0;
            int value = 0;
            error = parse_kind(tokens[3], &kind);
            if (error != NULL) {
                return error;
            }
            error = parse_int(tokens[4], &x);
            if (error == NULL) {
                error = parse_int(tokens[5], &y);
            }
            if (error == NULL) {
                error = parse_int(tokens[6], &value);
            }
            if (error != NULL) {
                return error;
            }
            error = add_tile(state, tokens[2], kind, x, y, value);
            if (error != NULL) {
                return error;
            }
            snprintf(output, size, "OK ADD %s", tokens[2]);
            return NULL;
        }
        if (strcmp(tokens[1], "EDIT") == 0) {
            error = require_length(count, 6);
            if (error != NULL) {
                return error;
            }
            if (!valid_id(tokens[2])) {
                return "ID";
            }
            int x = 0;
            int y = 0;
            int value = 0;
            error = parse_int(tokens[3], &x);
            if (error == NULL) {
                error = parse_int(tokens[4], &y);
            }
            if (error == NULL) {
                error = parse_int(tokens[5], &value);
            }
            if (error != NULL) {
                return error;
            }
            error = edit_tile(state, tokens[2], x, y, value);
            if (error != NULL) {
                return error;
            }
            snprintf(output, size, "OK EDIT %s", tokens[2]);
            return NULL;
        }
        if (strcmp(tokens[1], "DEL") == 0) {
            error = require_length(count, 3);
            if (error != NULL) {
                return error;
            }
            if (!valid_id(tokens[2])) {
                return "ID";
            }
            error = delete_tile(state, tokens[2]);
            if (error != NULL) {
                return error;
            }
            snprintf(output, size, "OK DEL %s", tokens[2]);
            return NULL;
        }
        return "SYNTAX";
    }
    if (strcmp(tokens[0], "LINK") == 0) {
        error = require_length(count, 3);
        if (error != NULL) {
            return error;
        }
        if (!valid_id(tokens[1]) || !valid_id(tokens[2])) {
            return "ID";
        }
        error = link_tiles(state, tokens[1], tokens[2]);
        if (error != NULL) {
            return error;
        }
        snprintf(output, size, "OK LINK %s %s", tokens[1], tokens[2]);
        return NULL;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        error = require_length(count, 1);
        if (error != NULL) {
            return error;
        }
        error = undo(state);
        if (error != NULL) {
            return error;
        }
        snprintf(output, size, "OK UNDO");
        return NULL;
    }
    if (strcmp(tokens[0], "SCORE") == 0) {
        error = require_length(count, 1);
        if (error != NULL) {
            return error;
        }
        return score_report(state, output, size);
    }
    if (strcmp(tokens[0], "TOP") == 0) {
        if (count != 3 && count != 4) {
            return "SYNTAX";
        }
        int k = 0;
        int kind = 0;
        error = parse_int(tokens[1], &k);
        if (error != NULL) {
            return error;
        }
        if (count == 4) {
            error = parse_kind(tokens[3], &kind);
            if (error != NULL) {
                return error;
            }
        }
        return format_top(state, k, kind, output, size);
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        error = require_length(count, 1);
        if (error != NULL) {
            return error;
        }
        return stats_report(state, output, size);
    }
    if (strcmp(tokens[0], "QUIT") == 0) {
        error = require_length(count, 1);
        if (error != NULL) {
            return error;
        }
        snprintf(output, size, "__QUIT__");
        return NULL;
    }
    return "UNKNOWN";
}

int main(void) {
    State *state = (State *)malloc(sizeof(State));
    if (state == NULL) {
        return 1;
    }
    state_init(state);
    char line[512];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    char output[MAX_OUTPUT];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        output[0] = '\0';
        const char *error = dispatch(state, tokens, count, output, sizeof(output));
        if (error != NULL) {
            printf("ERR %s\n", error);
            continue;
        }
        if (strcmp(output, "__QUIT__") == 0) {
            break;
        }
        printf("%s\n", output);
    }
    free(state);
    return 0;
}
