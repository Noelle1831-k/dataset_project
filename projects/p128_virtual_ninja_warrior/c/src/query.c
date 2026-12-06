#include "app.h"

static void enemy_detail(GameState *state, int enemy_id, LineBuf *out) {
    Enemy *enemy = find_enemy(state, enemy_id);
    if (enemy == NULL) {
        lb_push(out, "ERR NO_TARGET");
        return;
    }
    char line[LINE_LEN];
    snprintf(line, sizeof(line), "ENEMY %d hp=%d/%d armor=%d threat=%d alive=%d",
             enemy->id, enemy->hp, enemy->max_hp, enemy->armor, enemy->threat, enemy->alive);
    lb_push(out, line);
}

static void top_report(GameState *state, int k, LineBuf *out) {
    Enemy picked[MAX_ENEMIES];
    int count = top_k(state, k, picked);
    if (count < 0) {
        lb_push(out, "ERR RANGE");
        return;
    }
    for (int index = 0; index < count; index += 1) {
        char line[LINE_LEN];
        snprintf(line, sizeof(line), "TOP %d %d %d", index + 1, picked[index].id, picked[index].threat);
        lb_push(out, line);
    }
    char tail[LINE_LEN];
    snprintf(tail, sizeof(tail), "END TOP %d", count);
    lb_push(out, tail);
}

static int compare_id(const void *left, const void *right) {
    const Enemy *a = (const Enemy *)left;
    const Enemy *b = (const Enemy *)right;
    return a->id - b->id;
}

static void range_report(GameState *state, int low, int high, LineBuf *out) {
    if (low > high) {
        lb_push(out, "ERR RANGE");
        return;
    }
    Enemy living[MAX_ENEMIES];
    int living_count = 0;
    collect_alive(state, living, &living_count);
    Enemy hits[MAX_ENEMIES];
    int hit_count = 0;
    for (int index = 0; index < living_count; index += 1) {
        if (low <= living[index].threat && living[index].threat <= high) {
            hits[hit_count] = living[index];
            hit_count += 1;
        }
    }
    qsort(hits, (size_t)hit_count, sizeof(Enemy), compare_id);
    for (int index = 0; index < hit_count; index += 1) {
        char line[LINE_LEN];
        snprintf(line, sizeof(line), "RANGE %d %d", hits[index].id, hits[index].threat);
        lb_push(out, line);
    }
    char tail[LINE_LEN];
    snprintf(tail, sizeof(tail), "END RANGE %d", hit_count);
    lb_push(out, tail);
}

void query_dispatch(GameState *state, const Tokens *tokens, LineBuf *out) {
    if (tokens->count < 2) {
        lb_push(out, "ERR ARGS");
        return;
    }
    const char *verb = tokens->tokens[1];
    if (strcmp(verb, "TOP") == 0) {
        if (tokens->count != 3) {
            lb_push(out, "ERR ARGS");
            return;
        }
        int k = 0;
        if (!parse_int(tokens->tokens[2], &k)) {
            lb_push(out, "ERR ARGS");
            return;
        }
        top_report(state, k, out);
        return;
    }
    if (strcmp(verb, "RANGE") == 0) {
        if (tokens->count != 4) {
            lb_push(out, "ERR ARGS");
            return;
        }
        int low = 0;
        int high = 0;
        if (!parse_int(tokens->tokens[2], &low) || !parse_int(tokens->tokens[3], &high)) {
            lb_push(out, "ERR ARGS");
            return;
        }
        range_report(state, low, high, out);
        return;
    }
    if (tokens->count == 2) {
        int enemy_id = 0;
        if (!parse_int(tokens->tokens[1], &enemy_id)) {
            lb_push(out, "ERR ARGS");
            return;
        }
        enemy_detail(state, enemy_id, out);
        return;
    }
    lb_push(out, "ERR QUERY");
}
