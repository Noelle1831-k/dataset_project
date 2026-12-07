#include "app.h"

static int rank_compare(const void *left, const void *right) {
    const Sniper *a = *(const Sniper *const *)left;
    const Sniper *b = *(const Sniper *const *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->kills != b->kills) {
        return a->kills > b->kills ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int ranked_rows(const State *state, const Sniper **rows) {
    int count = 0;
    int i = 0;
    while (i < state->sniper_count) {
        rows[count] = &state->snipers[i];
        count += 1;
        i += 1;
    }
    if (count > 1) {
        qsort((void *)rows, (size_t)count, sizeof(const Sniper *), rank_compare);
    }
    return count;
}

const char *ranking_leader(const State *state) {
    const Sniper *rows[MAX_SNIPERS];
    int count = ranked_rows(state, rows);
    if (count == 0) {
        return "NONE";
    }
    return rows[0]->id;
}

void ranking_rank(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out) {
    if (count != 3) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int limit = 0;
    if (!parser_parse_range(toks[2], 0, 24, &limit)) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    const Sniper *rows[MAX_SNIPERS];
    int size = ranked_rows(state, rows);
    if (limit == 0 || size == 0) {
        out_add(out, "RANK EMPTY");
        return;
    }
    int position = 1;
    while (position <= limit && position <= size) {
        const Sniper *rec = rows[position - 1];
        char line[OUT_LINE];
        snprintf(line, sizeof(line), "RANK %d %s %d %d", position, rec->id, rec->score, rec->kills);
        out_add(out, line);
        position += 1;
    }
}
