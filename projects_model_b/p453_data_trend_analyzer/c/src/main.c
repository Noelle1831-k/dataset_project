#include "common.h"

static void lower_text(char *text) {
    for (int index = 0; text[index] != '\0'; index += 1) {
        text[index] = (char)tolower((unsigned char)text[index]);
    }
}

static bool known_metric(const char *metric) {
    return strcmp(metric, "growth") == 0 || strcmp(metric, "volatility") == 0
        || strcmp(metric, "mean") == 0;
}

static void dispatch(Engine *engine, const Tokens *tokens, char *out, size_t cap) {
    const char *command = tokens->words[0];
    if (strcmp(command, "REGISTER") == 0) {
        ops_register(engine, tokens->words[1], tokens->words[2], out, cap);
        return;
    }
    if (strcmp(command, "APPEND") == 0) {
        int64_t period = 0;
        int64_t value = 0;
        if (!lex_parse_i64(tokens->words[2], 1, 1000000000, &period)
            || !lex_parse_i64(tokens->words[3], -1000000000, 1000000000, &value)) {
            snprintf(out, cap, "%s", "ERR BADINT");
            return;
        }
        ops_append(engine, tokens->words[1], period, value, out, cap);
        return;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (tokens->count == 2) {
            ops_remove(engine, tokens->words[1], false, 0, out, cap);
            return;
        }
        int64_t period = 0;
        if (!lex_parse_i64(tokens->words[2], 1, 1000000000, &period)) {
            snprintf(out, cap, "%s", "ERR BADINT");
            return;
        }
        ops_remove(engine, tokens->words[1], true, period, out, cap);
        return;
    }
    if (strcmp(command, "TREND") == 0) {
        int64_t window = 0;
        if (tokens->count == 3
            && !lex_parse_i64(tokens->words[2], 2, 64, &window)) {
            snprintf(out, cap, "%s", "ERR BADINT");
            return;
        }
        ops_trend(engine, tokens->words[1], window, out, cap);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        char metric[TOKEN_SIZE];
        snprintf(metric, sizeof(metric), "%s", tokens->words[1]);
        lower_text(metric);
        if (!known_metric(metric)) {
            snprintf(out, cap, "%s", "ERR ARG");
            return;
        }
        int64_t topk = 5;
        if (tokens->count == 3
            && !lex_parse_i64(tokens->words[2], 1, 20, &topk)) {
            snprintf(out, cap, "%s", "ERR BADINT");
            return;
        }
        Ranked rows[MAX_SERIES];
        int count = srch_rank(&engine->reg, metric, topk, rows, MAX_SERIES);
        srch_render(rows, count, metric, out, cap);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        Series *series = reg_find(&engine->reg, tokens->words[1]);
        if (series == NULL) {
            snprintf(out, cap, "%s", "ERR NOTFOUND");
            return;
        }
        met_render(series, out, cap);
        return;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps = 0;
        if (!lex_parse_i64(tokens->words[1], 0, 1000000, &steps)) {
            snprintf(out, cap, "%s", "ERR BADINT");
            return;
        }
        ops_rollback(engine, steps, out, cap);
        return;
    }
    snprintf(out, cap, "%s", "ERR CMD");
}

int main(void) {
    Engine engine;
    reg_init(&engine.reg);
    engine.journal.count = 0;
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        Tokens tokens;
        lex_split(line, &tokens);
        if (!tokens.valid) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.empty) { continue; }
        const char *error = lex_shape_error(&tokens);
        if (error[0] != '\0') {
            printf("%s\n", error);
            continue;
        }
        if (strcmp(tokens.words[0], "EXIT") == 0
            || strcmp(tokens.words[0], "QUIT") == 0) {
            break;
        }
        char out[OUT_SIZE];
        dispatch(&engine, &tokens, out, sizeof(out));
        printf("%s\n", out);
    }
    return 0;
}
