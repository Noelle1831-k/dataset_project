#include "app.h"

int select_structures(State *state, const char *kind, long long min_income,
                      Structure *rows_out) {
    char ids[MAX_STRUCTURES][SID_MAX + 1];
    int ordered = 0;
    ordered_ids(state, ids, &ordered);
    int selected = 0;
    for (int index = 0; index < ordered; index += 1) {
        Structure *structure = find_structure(state, ids[index]);
        if (structure == NULL) {
            continue;
        }
        if (strcmp(kind, "ALL") != 0 && strcmp(structure->kind, kind) != 0) {
            continue;
        }
        if (structure->income < min_income) {
            continue;
        }
        rows_out[selected] = *structure;
        selected += 1;
    }
    return selected;
}

long long income_total(const State *state, const char *kind) {
    long long total = 0;
    for (int index = 0; index < state->count; index += 1) {
        const Structure *structure = &state->items[index];
        if (strcmp(kind, "ALL") != 0 && strcmp(structure->kind, kind) != 0) {
            continue;
        }
        total += structure->income;
    }
    return total;
}

void build_row(const Structure *structure, long long turn, char *out) {
    long long points = structure_score(structure, turn);
    snprintf(out, OUT_MAX, "ROW %s %s %lld %lld",
             structure->sid, structure->kind, structure->income, points);
}

const char *parse_filter(char tokens[][TOKEN_MAX], int nargs, char *kind_out,
                         long long *floor_out) {
    *floor_out = 0;
    strcpy(kind_out, "ALL");
    if (nargs != 2) {
        return "ERR ARGS";
    }
    if (strcmp(tokens[0], "ALL") != 0 && !valid_kind(tokens[0])) {
        return "ERR RANGE";
    }
    long long floor = 0;
    const char *code = parse_int_code(tokens[1], 0, 1000000, &floor);
    if (code[0] != '\0') {
        return code;
    }
    strcpy(kind_out, tokens[0]);
    *floor_out = floor;
    return "";
}
