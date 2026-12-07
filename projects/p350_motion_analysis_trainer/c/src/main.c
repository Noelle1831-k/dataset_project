#include "app.h"

static void upper_word(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

static void handle_add(char tokens[][TOKEN_LEN], int n, Store *store, History *history,
                       char *out, size_t cap) {
    if (n != 6) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    ParseResult id = parse_id(tokens[1]);
    if (id.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", id.code);
        return;
    }
    if (!valid_athlete(tokens[2])) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    ParseResult sport = parse_sport(tokens[3]);
    if (sport.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", sport.code);
        return;
    }
    ParseResult score = parse_score(tokens[4]);
    if (score.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", score.code);
        return;
    }
    ParseResult frames = parse_frames(tokens[5]);
    if (frames.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", frames.code);
        return;
    }
    mutation_add(store, history, id.value, tokens[2], sport_at(sport.value),
                 score.value, frames.value, out, cap);
}

static void handle_update(char tokens[][TOKEN_LEN], int n, Store *store, History *history,
                          char *out, size_t cap) {
    if (n != 4) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    ParseResult id = parse_id(tokens[1]);
    if (id.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", id.code);
        return;
    }
    ParseResult score = parse_score(tokens[2]);
    if (score.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", score.code);
        return;
    }
    ParseResult frames = parse_frames(tokens[3]);
    if (frames.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", frames.code);
        return;
    }
    mutation_update(store, history, id.value, score.value, frames.value, out, cap);
}

static void handle_del(char tokens[][TOKEN_LEN], int n, Store *store, History *history,
                       char *out, size_t cap) {
    if (n != 2) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    ParseResult id = parse_id(tokens[1]);
    if (id.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", id.code);
        return;
    }
    mutation_delete(store, history, id.value, out, cap);
}

static void handle_query(char tokens[][TOKEN_LEN], int n, Store *store,
                         char *out, size_t cap) {
    if (n != 4) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    ParseResult sport = parse_sport(tokens[1]);
    if (sport.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", sport.code);
        return;
    }
    ParseResult lo = parse_score(tokens[2]);
    if (lo.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", lo.code);
        return;
    }
    ParseResult hi = parse_score(tokens[3]);
    if (hi.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", hi.code);
        return;
    }
    if (lo.value > hi.value) {
        buf_add(out, cap, "ERR RANGE");
        return;
    }
    Record hits[MAX_RECORDS];
    int count = scan_range(store, sport_at(sport.value), lo.value, hi.value, hits, MAX_RECORDS);
    format_listing(hits, count, out, cap);
}

static void handle_rank(char tokens[][TOKEN_LEN], int n, Store *store,
                        char *out, size_t cap) {
    if (n < 2 || n > 3) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    int k = 0;
    if (!parse_integer(tokens[1], &k)) {
        buf_add(out, cap, "ERR SYNTAX");
        return;
    }
    if (k < 1 || k > MAX_RECORDS) {
        buf_add(out, cap, "ERR RANGE");
        return;
    }
    bool filter_sport = (n == 3);
    const char *sport = "";
    if (filter_sport) {
        ParseResult parsed = parse_sport(tokens[2]);
        if (parsed.code[0] != '\0') {
            buf_add(out, cap, "ERR %s", parsed.code);
            return;
        }
        sport = sport_at(parsed.value);
    }
    Record rows[MAX_RECORDS];
    int count = top_k(store, k, sport, filter_sport, rows, MAX_RECORDS);
    format_ranking(rows, count, out, cap);
}

static void handle_stats(char tokens[][TOKEN_LEN], int n, Store *store,
                         char *out, size_t cap) {
    if (n > 2) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    Record pool[MAX_RECORDS];
    int count;
    if (n == 2) {
        ParseResult sport = parse_sport(tokens[1]);
        if (sport.code[0] != '\0') {
            buf_add(out, cap, "ERR %s", sport.code);
            return;
        }
        count = store_by_sport(store, sport_at(sport.value), pool, MAX_RECORDS);
    } else {
        count = store_all(store, pool, MAX_RECORDS);
    }
    Stats stats;
    summarize(pool, count, &stats);
    format_stats(&stats, out, cap);
}

static void handle_drill(char tokens[][TOKEN_LEN], int n, Store *store,
                         char *out, size_t cap) {
    if (n != 3) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    ParseResult sport = parse_sport(tokens[1]);
    if (sport.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", sport.code);
        return;
    }
    ParseResult budget = parse_budget(tokens[2]);
    if (budget.code[0] != '\0') {
        buf_add(out, cap, "ERR %s", budget.code);
        return;
    }
    Record pool[MAX_RECORDS];
    int count = store_by_sport(store, sport_at(sport.value), pool, MAX_RECORDS);
    DrillPlan plan;
    plan_drill(pool, count, budget.value, &plan);
    format_drill(&plan, out, cap);
}

static void handle(const char *cmd, char tokens[][TOKEN_LEN], int n, Store *store,
                   History *history, char *out, size_t cap) {
    if (strcmp(cmd, "ADD") == 0) {
        handle_add(tokens, n, store, history, out, cap);
    } else if (strcmp(cmd, "UPDATE") == 0) {
        handle_update(tokens, n, store, history, out, cap);
    } else if (strcmp(cmd, "DEL") == 0) {
        handle_del(tokens, n, store, history, out, cap);
    } else if (strcmp(cmd, "UNDO") == 0) {
        if (n != 1) {
            buf_add(out, cap, "ERR ARGS");
        } else {
            history_undo(history, store, out, cap);
        }
    } else if (strcmp(cmd, "QUERY") == 0) {
        handle_query(tokens, n, store, out, cap);
    } else if (strcmp(cmd, "RANK") == 0) {
        handle_rank(tokens, n, store, out, cap);
    } else if (strcmp(cmd, "STATS") == 0) {
        handle_stats(tokens, n, store, out, cap);
    } else if (strcmp(cmd, "DRILL") == 0) {
        handle_drill(tokens, n, store, out, cap);
    } else {
        buf_add(out, cap, "ERR UNKNOWN_CMD");
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[4096];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    char out[BUF_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int n = tokenize_line(line, tokens, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        char cmd[TOKEN_LEN];
        upper_word(tokens[0], cmd, sizeof(cmd));
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        buf_reset(out, sizeof(out));
        handle(cmd, tokens, n, &store, &history, out, sizeof(out));
        fputs(out, stdout);
    }
    return 0;
}
