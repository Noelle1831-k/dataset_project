#include "app.h"

static void upper_copy(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 'a' + 'A');
        } else {
            dst[i] = ch;
        }
        i += 1;
    }
    dst[i] = '\0';
}

static void trim_copy(char *dst, size_t cap, const char *src) {
    size_t start = 0;
    size_t end = strlen(src);
    while (start < end && isspace((unsigned char)src[start])) {
        start += 1;
    }
    while (end > start && isspace((unsigned char)src[end - 1])) {
        end -= 1;
    }
    size_t len = end - start;
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src + start, len);
    dst[len] = '\0';
}

static bool bounded(const char *text, int low, int high, int *out, const char **err) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        *err = "ARGS";
        return false;
    }
    if (value < (long long)low || value > (long long)high) {
        *err = "RANGE";
        return false;
    }
    *out = (int)value;
    *err = NULL;
    return true;
}

static void cmd_add(State *state, History *history, char tokens[][TOKEN_MAX], int count) {
    if (count != 6) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_token(tokens[1], ID_LIMIT) || !valid_token(tokens[2], NAME_LIMIT)) {
        printf("ERR ARGS\n");
        return;
    }
    int speed = 0;
    int grip = 0;
    int rel = 0;
    const char *err = NULL;
    if (!bounded(tokens[3], 50, 400, &speed, &err) ||
        !bounded(tokens[4], 10, 100, &grip, &err) ||
        !bounded(tokens[5], 1, 100, &rel, &err)) {
        printf("ERR %s\n", err);
        return;
    }
    if (find_car(state, tokens[1]) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    push_snapshot(history, state);
    const char *bad = add_car(state, tokens[1], tokens[2], speed, grip, rel);
    if (bad != NULL) {
        printf("ERR %s\n", bad);
        return;
    }
    printf("OK ADD %s\n", tokens[1]);
}

static void cmd_upd(State *state, History *history, char tokens[][TOKEN_MAX], int count) {
    if (count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_token(tokens[1], ID_LIMIT)) {
        printf("ERR ARGS\n");
        return;
    }
    int low = 0;
    int high = 0;
    if (!field_bounds(tokens[2], &low, &high)) {
        printf("ERR BAD_FIELD\n");
        return;
    }
    int value = 0;
    const char *err = NULL;
    if (!bounded(tokens[3], low, high, &value, &err)) {
        printf("ERR %s\n", err);
        return;
    }
    if (find_car(state, tokens[1]) == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    push_snapshot(history, state);
    update_car(state, tokens[1], tokens[2], value);
    printf("OK UPD %s %s %d\n", tokens[1], tokens[2], value);
}

static void cmd_del(State *state, History *history, char tokens[][TOKEN_MAX], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_token(tokens[1], ID_LIMIT)) {
        printf("ERR ARGS\n");
        return;
    }
    if (find_car(state, tokens[1]) == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    push_snapshot(history, state);
    delete_car(state, tokens[1]);
    printf("OK DEL %s\n", tokens[1]);
}

static void cmd_race(State *state, History *history, char tokens[][TOKEN_MAX], int count) {
    char track[TRACK_LIMIT + 1];
    if (count != 3 || !parse_track(tokens[1], track) ||
        !valid_token(tokens[2], ID_LIMIT)) {
        printf("ERR ARGS\n");
        return;
    }
    Car *car = find_car(state, tokens[2]);
    if (car == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (state->result_count >= MAX_RESULTS) {
        printf("ERR FULL\n");
        return;
    }
    push_snapshot(history, state);
    int total = 0;
    if (!record_race(state, track, car, &total)) {
        printf("ERR FULL\n");
        return;
    }
    printf("OK RACE %s %s %d\n", track, tokens[2], total);
}

static void cmd_rank(const State *state, char tokens[][TOKEN_MAX], int count) {
    char track[TRACK_LIMIT + 1];
    if (count < 2 || count > 3 || !parse_track(tokens[1], track)) {
        printf("ERR ARGS\n");
        return;
    }
    int limit = DEFAULT_LIMIT;
    const char *err = NULL;
    if (count == 3 && !bounded(tokens[2], 1, MAX_LIMIT, &limit, &err)) {
        printf("ERR %s\n", err);
        return;
    }
    limit = clamp_limit(limit);
    RaceResult rows[MAX_LIMIT];
    int shown = rank_track(state, track, limit, rows, MAX_LIMIT);
    printf("RANK %s %d\n", track, shown);
    int i = 0;
    while (i < shown) {
        printf("%d %s %d\n", i + 1, rows[i].car, rows[i].ms);
        i += 1;
    }
}

static void cmd_list(const State *state, char tokens[][TOKEN_MAX], int count) {
    if (count > 2) {
        printf("ERR ARGS\n");
        return;
    }
    long long min_speed = 0;
    if (count == 2 && !parse_int(tokens[1], &min_speed)) {
        printf("ERR ARGS\n");
        return;
    }
    Car cars[MAX_CARS];
    int shown = list_cars(state, (int)min_speed, cars, MAX_CARS);
    printf("LIST %d\n", shown);
    int i = 0;
    while (i < shown) {
        printf("%s %s %d %d %d\n", cars[i].id, cars[i].name,
               cars[i].speed, cars[i].grip, cars[i].reliability);
        i += 1;
    }
}

static void dispatch(State *state, History *history, const char *line) {
    char tokens[TOKEN_MAX_COUNT][TOKEN_MAX];
    int count = tokenize_line(line, tokens, TOKEN_MAX_COUNT);
    if (count == 0) {
        return;
    }
    char cmd[TOKEN_MAX];
    upper_copy(cmd, sizeof(cmd), tokens[0]);
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(state, history, tokens, count);
    } else if (strcmp(cmd, "UPD") == 0) {
        cmd_upd(state, history, tokens, count);
    } else if (strcmp(cmd, "DEL") == 0) {
        cmd_del(state, history, tokens, count);
    } else if (strcmp(cmd, "RACE") == 0) {
        cmd_race(state, history, tokens, count);
    } else if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(state, tokens, count);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(state, tokens, count);
    } else if (strcmp(cmd, "STATS") == 0) {
        if (count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        Stats stats = compute_stats(state);
        char buffer[256];
        format_stats(&stats, buffer, sizeof(buffer));
        printf("%s\n", buffer);
    } else if (strcmp(cmd, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        if (!rollback_state(history, state)) {
            printf("ERR EMPTY\n");
            return;
        }
        printf("OK UNDO\n");
    } else {
        printf("ERR INVALID_CMD\n");
    }
}

int main(void) {
    static State state;
    static History history;
    char raw[4096];
    char line[4096];
    state_init(&state);
    history_init(&history);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        trim_copy(line, sizeof(line), raw);
        if (line[0] == '\0') {
            continue;
        }
        char upper[TOKEN_MAX];
        upper_copy(upper, sizeof(upper), line);
        if (strcmp(upper, "QUIT") == 0) {
            break;
        }
        dispatch(&state, &history, line);
    }
    return 0;
}
