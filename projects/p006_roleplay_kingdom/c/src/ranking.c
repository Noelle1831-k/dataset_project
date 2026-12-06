#include "app.h"

long long structure_score(const Structure *structure, long long turn) {
    long long points = structure->income * 100;
    points += total_cost(structure) * 10;
    long long age = turn - structure->build_turn;
    if (age < 0) {
        age = 0;
    }
    return points - age;
}

static bool ranks_before(const RankRow *left, const RankRow *right) {
    if (left->points != right->points) {
        return left->points > right->points;
    }
    return strcmp(left->sid, right->sid) < 0;
}

int rank_structures(const State *state, long long limit, RankRow *rows_out) {
    int count = 0;
    for (int index = 0; index < state->count; index += 1) {
        const Structure *structure = &state->items[index];
        rows_out[count].points = structure_score(structure, state->turn);
        strcpy(rows_out[count].sid, structure->sid);
        strcpy(rows_out[count].kind, structure->kind);
        count += 1;
    }
    for (int index = 1; index < count; index += 1) {
        RankRow key = rows_out[index];
        int position = index - 1;
        while (position >= 0 && ranks_before(&key, &rows_out[position])) {
            rows_out[position + 1] = rows_out[position];
            position -= 1;
        }
        rows_out[position + 1] = key;
    }
    long long wanted = limit;
    if (wanted < 0) {
        wanted = 0;
    }
    if (wanted > count) {
        wanted = count;
    }
    return (int)wanted;
}

void render_ranking(const State *state, long long limit, char *out) {
    RankRow rows[MAX_STRUCTURES];
    int visible = rank_structures(state, limit, rows);
    if (visible == 0) {
        strcpy(out, "TOP_EMPTY");
        return;
    }
    size_t used = 0;
    for (int index = 0; index < visible; index += 1) {
        if (used >= OUT_MAX) {
            break;
        }
        int written = snprintf(out + used, (size_t)(OUT_MAX - (int)used),
                               "TOP %d %s %s %lld\n",
                               index + 1, rows[index].sid,
                               rows[index].kind, rows[index].points);
        if (written <= 0) {
            break;
        }
        used += (size_t)written;
    }
    if (used > 0 && out[used - 1] == '\n') {
        out[used - 1] = '\0';
    }
}

long long top_income(const State *state) {
    long long best = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (best < state->items[index].income) {
            best = state->items[index].income;
        }
    }
    return best;
}
