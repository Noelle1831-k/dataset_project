#include "app.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void do_init(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
    if (!arity_ok(count, 2)) {
        push_line(out, "ERR ARGS");
        return;
    }
    int length = 0;
    int energy = 0;
    if (!parse_int(tokens[0], &length)) {
        push_line(out, "ERR ARGS");
        return;
    }
    if (!parse_int(tokens[1], &energy)) {
        push_line(out, "ERR ARGS");
        return;
    }
    if (length < 1 || length > 100000) {
        push_line(out, "ERR RANGE");
        return;
    }
    if (energy < 1 || energy > 100000) {
        push_line(out, "ERR RANGE");
        return;
    }
    reset_state(state, length, energy);
    char buf[LINE_MAX_LEN];
    snprintf(buf, sizeof(buf), "OK INIT %d %d", length, energy);
    push_line(out, buf);
}

static bool is_error(const Lines *out) {
    if (out->count <= 0) {
        return false;
    }
    return strncmp(out->rows[0], "ERR", 3) == 0;
}

static void upper_copy(char *dst, const char *src, int cap) {
    int i = 0;
    while (src[i] != '\0' && i < cap - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

bool dispatch(RaceState *state, const char *line, Lines *out) {
    char tokens[TOKEN_COUNT][TOKEN_MAX];
    char cmd[TOKEN_MAX];
    int total = 0;
    int args = 0;
    char (*rest)[TOKEN_MAX] = tokens + 1;
    lines_clear(out);
    total = tokenize_line(line, tokens, TOKEN_COUNT);
    if (total == 0) {
        return true;
    }
    upper_copy(cmd, tokens[0], TOKEN_MAX);
    args = total - 1;
    if (strcmp(cmd, "QUIT") == 0) {
        return false;
    }
    if (strcmp(cmd, "INIT") == 0) {
        do_init(state, args, rest, out);
        return true;
    }
    if (!state->initialized) {
        push_line(out, "ERR NOINIT");
        return true;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        apply_undo(state, args, rest, out);
        return true;
    }
    if (strcmp(cmd, "ADD") == 0) {
        record(state, cmd);
        apply_add(state, args, rest, out);
        if (is_error(out)) {
            discard(state);
        }
        return true;
    }
    if (strcmp(cmd, "STEP") == 0) {
        record(state, cmd);
        apply_step(state, args, rest, out);
        if (is_error(out)) {
            discard(state);
        }
        return true;
    }
    if (strcmp(cmd, "HAZARD") == 0) {
        record(state, cmd);
        apply_hazard(state, args, rest, out);
        if (is_error(out)) {
            discard(state);
        }
        return true;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        apply_query(state, args, rest, out);
    } else if (strcmp(cmd, "LIST") == 0) {
        apply_list(state, args, rest, out);
    } else if (strcmp(cmd, "RANK") == 0) {
        apply_rank(state, args, rest, out);
    } else if (strcmp(cmd, "SCORE") == 0) {
        apply_score(state, args, rest, out);
    } else if (strcmp(cmd, "STATS") == 0) {
        apply_stats(state, args, rest, out);
    } else if (strcmp(cmd, "TRACK") == 0) {
        apply_track(state, args, rest, out);
    } else {
        push_line(out, "ERR CMD");
    }
    return true;
}

int main(void) {
    static RaceState state;
    char buffer[512];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        Lines out;
        if (!dispatch(&state, buffer, &out)) {
            return 0;
        }
        for (int i = 0; i < out.count; ++i) {
            emit_line(out.rows[i]);
        }
    }
    return 0;
}
