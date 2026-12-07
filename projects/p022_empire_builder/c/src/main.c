#include "app.h"

static void upper_copy(const char *src, char *dst) {
    int i = 0;
    while (src[i] != '\0' && i < TOKEN_MAX - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dst[i] = ch;
        i++;
    }
    dst[i] = '\0';
}

static bool cmd_init(Empire *emp, History *hist, const TokenList *toks,
                     LineList *out) {
    char line[LINE_MAX];
    long long gold = 0;
    long long food = 0;
    long long wood = 0;
    if (toks->count != 4) {
        lines_add(out, "ERR SYNTAX");
        return true;
    }
    if (!parse_bounded_token(toks->tokens[1], 0, MAX_RESOURCE, &gold)
        || !parse_bounded_token(toks->tokens[2], 0, MAX_RESOURCE, &food)
        || !parse_bounded_token(toks->tokens[3], 0, MAX_RESOURCE, &wood)) {
        lines_add(out, "ERR ARG");
        return true;
    }
    history_clear(hist);
    empire_init(emp, gold, food, wood);
    snprintf(line, sizeof(line), "INIT ok gold=%lld food=%lld wood=%lld",
             emp->gold, emp->food, emp->wood);
    lines_add(out, line);
    return true;
}

static bool cmd_build(Empire *emp, History *hist, const TokenList *toks,
                      LineList *out) {
    char name[TOKEN_MAX];
    long long count = 0;
    if (toks->count != 3) {
        lines_add(out, "ERR SYNTAX");
        return true;
    }
    upper_copy(toks->tokens[1], name);
    int index = building_index(name);
    if (index < 0) {
        lines_add(out, "ERR DOMAIN");
        return true;
    }
    if (!parse_bounded_token(toks->tokens[2], 1, MAX_COUNT, &count)) {
        lines_add(out, "ERR ARG");
        return true;
    }
    if (!affordable_build(emp, index, count)) {
        lines_add(out, "ERR RESOURCE");
        return true;
    }
    history_push(hist, emp);
    apply_build(emp, index, count, out);
    return true;
}

static bool cmd_train(Empire *emp, History *hist, const TokenList *toks,
                      LineList *out) {
    char name[TOKEN_MAX];
    long long count = 0;
    if (toks->count != 3) {
        lines_add(out, "ERR SYNTAX");
        return true;
    }
    upper_copy(toks->tokens[1], name);
    int index = unit_index(name);
    if (index < 0) {
        lines_add(out, "ERR DOMAIN");
        return true;
    }
    if (!parse_bounded_token(toks->tokens[2], 1, MAX_COUNT, &count)) {
        lines_add(out, "ERR ARG");
        return true;
    }
    if (!affordable_train(emp, index, count)) {
        lines_add(out, "ERR RESOURCE");
        return true;
    }
    history_push(hist, emp);
    apply_train(emp, index, count, out);
    return true;
}

static bool cmd_raid(Empire *emp, History *hist, const TokenList *toks,
                     LineList *out) {
    char target[TOKEN_MAX];
    long long garrison = 0;
    if (toks->count != 3) {
        lines_add(out, "ERR SYNTAX");
        return true;
    }
    if (!parse_name_token(toks->tokens[1], target, sizeof(target))) {
        lines_add(out, "ERR DOMAIN");
        return true;
    }
    if (!parse_bounded_token(toks->tokens[2], 1, MAX_GARRISON, &garrison)) {
        lines_add(out, "ERR ARG");
        return true;
    }
    history_push(hist, emp);
    apply_raid(emp, target, garrison, out);
    return true;
}

static bool cmd_tick(Empire *emp, History *hist, const TokenList *toks,
                     LineList *out) {
    long long ticks = 0;
    if (toks->count != 2) {
        lines_add(out, "ERR SYNTAX");
        return true;
    }
    if (!parse_bounded_token(toks->tokens[1], 1, MAX_TICKS, &ticks)) {
        lines_add(out, "ERR ARG");
        return true;
    }
    history_push(hist, emp);
    apply_tick(emp, ticks, out);
    return true;
}

static bool cmd_undo(Empire *emp, History *hist, const TokenList *toks,
                     LineList *out) {
    char line[LINE_MAX];
    int remaining = 0;
    if (toks->count != 1) {
        lines_add(out, "ERR SYNTAX");
        return true;
    }
    remaining = history_undo(hist, emp);
    if (remaining < 0) {
        lines_add(out, "ERR EMPTY_HISTORY");
        return true;
    }
    snprintf(line, sizeof(line), "UNDO ok depth=%d", remaining);
    lines_add(out, line);
    return true;
}

static bool cmd_query(Empire *emp, History *hist, const TokenList *toks,
                      LineList *out) {
    char sub[TOKEN_MAX];
    long long k = 0;
    long long low = 0;
    long long high = 0;
    if (toks->count < 2) {
        lines_add(out, "ERR SYNTAX");
        return true;
    }
    upper_copy(toks->tokens[1], sub);
    if (strcmp(sub, "BUILDINGS") == 0 && toks->count == 2) {
        query_buildings(emp, out);
        return true;
    }
    if (strcmp(sub, "UNITS") == 0 && toks->count == 2) {
        query_units(emp, out);
        return true;
    }
    if (strcmp(sub, "RES") == 0 && toks->count == 2) {
        query_resources(emp, history_depth(hist), out);
        return true;
    }
    if (strcmp(sub, "TOP") == 0 && toks->count == 3) {
        if (!parse_bounded_token(toks->tokens[2], 1, 50, &k)) {
            lines_add(out, "ERR ARG");
            return true;
        }
        query_top(emp, k, out);
        return true;
    }
    if (strcmp(sub, "RANGE") == 0 && toks->count == 4) {
        if (!parse_bounded_token(toks->tokens[2], 0, MAX_COUNT, &low)
            || !parse_bounded_token(toks->tokens[3], 0, MAX_COUNT, &high)) {
            lines_add(out, "ERR ARG");
            return true;
        }
        if (low > high) {
            lines_add(out, "ERR ARG");
            return true;
        }
        query_range(emp, low, high, out);
        return true;
    }
    lines_add(out, "ERR SYNTAX");
    return true;
}

static bool cmd_stats(Empire *emp, History *hist, const TokenList *toks,
                      LineList *out) {
    if (toks->count != 1) {
        lines_add(out, "ERR SYNTAX");
        return true;
    }
    analytics_stats(emp, history_depth(hist), out);
    return true;
}

static bool dispatch(Empire *emp, History *hist, const TokenList *toks,
                     LineList *out) {
    char cmd[TOKEN_MAX];
    lines_clear(out);
    upper_copy(toks->tokens[0], cmd);
    if (strcmp(cmd, "QUIT") == 0) {
        return false;
    }
    if (strcmp(cmd, "INIT") == 0) {
        return cmd_init(emp, hist, toks, out);
    }
    if (strcmp(cmd, "BUILD") == 0) {
        return cmd_build(emp, hist, toks, out);
    }
    if (strcmp(cmd, "TRAIN") == 0) {
        return cmd_train(emp, hist, toks, out);
    }
    if (strcmp(cmd, "RAID") == 0) {
        return cmd_raid(emp, hist, toks, out);
    }
    if (strcmp(cmd, "TICK") == 0) {
        return cmd_tick(emp, hist, toks, out);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        return cmd_undo(emp, hist, toks, out);
    }
    if (strcmp(cmd, "QUERY") == 0) {
        return cmd_query(emp, hist, toks, out);
    }
    if (strcmp(cmd, "STATS") == 0) {
        return cmd_stats(emp, hist, toks, out);
    }
    lines_add(out, "ERR SYNTAX");
    return true;
}

int main(void) {
    Empire emp;
    History hist;
    char line[1024];
    empire_init(&emp, 0, 0, 0);
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList toks;
        LineList out;
        tokenize_line(line, &toks);
        if (toks.count == 0) {
            continue;
        }
        if (!dispatch(&emp, &hist, &toks, &out)) {
            break;
        }
        for (int i = 0; i < out.count; i++) {
            printf("%s\n", out.lines[i]);
        }
    }
    return 0;
}
