#include "app.h"

static void dispatch(Festival *state, History *hist, char tokens[MAX_TOKENS][MAX_TOKEN_LEN],
                     int count, Out *out) {
    char command[24];
    upper_text(tokens[0], command, 24);
    int argc = count - 1;
    if (strcmp(command, "INIT") == 0) {
        if (argc != 1) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        ll budget = 0;
        if (!parse_int(tokens[1], &budget) || budget < 0 || budget > MAX_BUDGET) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        festival_reset(state, budget);
        history_clear(hist);
        out_add(out, "OK init budget=%lld", budget);
    } else if (strcmp(command, "BOOK") == 0) {
        if (argc != 5 || !valid_id(tokens[1]) || !valid_genre(tokens[2])) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        OptInt fee;
        OptInt draw;
        OptInt slot;
        fee.ok = parse_int(tokens[3], &fee.value);
        draw.ok = parse_int(tokens[4], &draw.value);
        slot.ok = parse_int(tokens[5], &slot.value);
        out_add(out, "%s", book_artist(state, hist, tokens[1], tokens[2], fee, draw, slot));
    } else if (strcmp(command, "CANCEL") == 0) {
        if (argc != 1 || !valid_id(tokens[1])) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        out_add(out, "%s", cancel_artist(state, hist, tokens[1]));
    } else if (strcmp(command, "PRICE") == 0) {
        if (argc != 1) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        OptInt cents;
        cents.ok = parse_int(tokens[1], &cents.value);
        out_add(out, "%s", set_price(state, hist, cents));
    } else if (strcmp(command, "STEP") == 0) {
        if (argc != 1) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        OptInt days;
        days.ok = parse_int(tokens[1], &days.value);
        step_days(state, hist, days, out);
    } else if (strcmp(command, "UNDO") == 0) {
        if (argc != 0) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        char line[MAX_LINE_TEXT];
        history_undo(hist, state, line, MAX_LINE_TEXT);
        out_add(out, "%s", line);
    } else if (strcmp(command, "LIST") == 0) {
        if (argc == 0) {
            list_lines(state, NULL, out);
        } else if (argc == 1 && valid_genre(tokens[1])) {
            list_lines(state, tokens[1], out);
        } else {
            out_add(out, "ERR E_ARGS");
        }
    } else if (strcmp(command, "TOP") == 0) {
        if (argc != 1) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        ll limit = 0;
        if (!parse_int(tokens[1], &limit) || limit < 1 || limit > SLOT_COUNT) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        top_lines(state, limit, out);
    } else if (strcmp(command, "STATS") == 0) {
        if (argc != 0) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        stats_lines(state, out);
    } else if (strcmp(command, "STATE") == 0) {
        if (argc != 0) {
            out_add(out, "ERR E_ARGS");
            return;
        }
        char line[MAX_LINE_TEXT];
        state_line(state, line, MAX_LINE_TEXT);
        out_add(out, "%s", line);
    } else {
        out_add(out, "ERR E_CMD");
    }
}

int main(void) {
    Festival state;
    History hist;
    festival_reset(&state, 0);
    history_clear(&hist);
    char line[MAX_LINE_TEXT];
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    Out out;
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[24];
        upper_text(tokens[0], command, 24);
        if (strcmp(command, "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR E_ARGS\n");
            continue;
        }
        out_reset(&out);
        dispatch(&state, &hist, tokens, count, &out);
        for (int i = 0; i < out.count; ++i) {
            printf("%s\n", out.lines[i]);
        }
    }
    return 0;
}
