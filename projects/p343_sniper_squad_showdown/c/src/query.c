#include "app.h"

static int find_compare(const void *left, const void *right) {
    const Sniper *a = *(const Sniper *const *)left;
    const Sniper *b = *(const Sniper *const *)right;
    if (a->skill != b->skill) {
        return a->skill > b->skill ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void query_snipers(const State *state, Out *out) {
    int i = 0;
    while (i < state->sniper_count) {
        const Sniper *s = &state->snipers[i];
        char line[OUT_LINE];
        snprintf(line, sizeof(line), "SNIPER %s %d %s %d %d %d %d %s",
                 s->id, s->skill, s->rifle, s->ammo, s->kills, s->misses, s->score, s->status);
        out_add(out, line);
        i += 1;
    }
    if (out->count == 0) {
        out_add(out, "SNIPER EMPTY");
    }
}

void query_targets(const State *state, Out *out) {
    int i = 0;
    while (i < state->target_count) {
        const Target *t = &state->targets[i];
        char line[OUT_LINE];
        snprintf(line, sizeof(line), "TARGET %s %d %d %d %d %s",
                 t->id, t->x, t->y, t->value, t->armor, t->state);
        out_add(out, line);
        i += 1;
    }
    if (out->count == 0) {
        out_add(out, "TARGET EMPTY");
    }
}

void query_find(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out) {
    if (count != 3) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int floor = 0;
    if (!parser_parse_range(toks[2], 0, 100, &floor)) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    Sniper *matched[MAX_SNIPERS];
    int size = 0;
    int i = 0;
    while (i < state->sniper_count) {
        if (state->snipers[i].skill >= floor) {
            matched[size] = &state->snipers[i];
            size += 1;
        }
        i += 1;
    }
    if (size == 0) {
        out_add(out, "FIND EMPTY");
        return;
    }
    qsort((void *)matched, (size_t)size, sizeof(Sniper *), find_compare);
    i = 0;
    while (i < size) {
        const Sniper *rec = matched[i];
        char line[OUT_LINE];
        snprintf(line, sizeof(line), "FIND %s %d %s", rec->id, rec->skill, rec->rifle);
        out_add(out, line);
        i += 1;
    }
}

void query_state(const State *state, Out *out) {
    int active = store_count_targets(state, "ACTIVE");
    int eliminated = store_count_targets(state, "ELIMINATED");
    int escaped = store_count_targets(state, "ESCAPED");
    char line[OUT_LINE];
    snprintf(line, sizeof(line), "STATE mission %s difficulty %d tick %d limit %d status %s alert %d",
             state->mission, state->difficulty, state->tick, state->tick_limit,
             state->status, state->alert);
    out_add(out, line);
    snprintf(line, sizeof(line), "STATE snipers %d targets %d active %d eliminated %d escaped %d",
             state->sniper_count, state->target_count, active, eliminated, escaped);
    out_add(out, line);
}

void query_dispatch(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out) {
    if (count < 2) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    char sub[TOKEN_MAX];
    snprintf(sub, sizeof(sub), "%s", toks[1]);
    size_t i = 0;
    while (sub[i] != '\0') {
        if (sub[i] >= 'a' && sub[i] <= 'z') {
            sub[i] = (char)(sub[i] - 32);
        }
        i += 1;
    }
    if (strcmp(sub, "SNIPERS") == 0) {
        if (count != 2) {
            out_add(out, "ERR SYNTAX");
            return;
        }
        query_snipers(state, out);
        return;
    }
    if (strcmp(sub, "TARGETS") == 0) {
        if (count != 2) {
            out_add(out, "ERR SYNTAX");
            return;
        }
        query_targets(state, out);
        return;
    }
    if (strcmp(sub, "RANK") == 0) {
        ranking_rank(state, toks, count, out);
        return;
    }
    if (strcmp(sub, "FIND") == 0) {
        query_find(state, toks, count, out);
        return;
    }
    if (strcmp(sub, "STATE") == 0) {
        if (count != 2) {
            out_add(out, "ERR SYNTAX");
            return;
        }
        query_state(state, out);
        return;
    }
    if (strcmp(sub, "STATS") == 0) {
        if (count != 2) {
            out_add(out, "ERR SYNTAX");
            return;
        }
        analytics_stats(state, out);
        return;
    }
    out_add(out, "ERR UNKNOWN");
}
