#include "common.h"

static const char *FILTER_KEYS[] = {"row", "col", "state", "minfit", "sort", "order", "limit"};
static const char *STATES[] = {"placed", "idle", "any"};
static const char *SORTS[] = {"fit", "id", "slot", "rot"};
static const char *ORDERS[] = {"asc", "desc"};

static bool matches(const Piece *piece, const FilterSpec *spec) {
    if (spec->has_row && piece->row != spec->row) {
        return false;
    }
    if (spec->has_col && piece->col != spec->col) {
        return false;
    }
    const char *state = piece->placed ? "placed" : "idle";
    if (strcmp(spec->state, "any") != 0 && strcmp(state, spec->state) != 0) {
        return false;
    }
    if (spec->has_minfit && piece->fit < spec->minfit) {
        return false;
    }
    return true;
}

static bool comes_before(const Piece *left, const Piece *right, const FilterSpec *spec) {
    const bool descending = strcmp(spec->order, "desc") == 0;
    if (strcmp(spec->sort, "slot") == 0) {
        if (left->row != right->row) {
            return descending ? left->row > right->row : left->row < right->row;
        }
        if (left->col != right->col) {
            return descending ? left->col > right->col : left->col < right->col;
        }
    } else {
        int64_t a = left->id;
        int64_t b = right->id;
        if (strcmp(spec->sort, "fit") == 0) {
            a = left->fit;
            b = right->fit;
        } else if (strcmp(spec->sort, "rot") == 0) {
            a = left->rot;
            b = right->rot;
        }
        if (a != b) {
            return descending ? a > b : a < b;
        }
    }
    return left->id < right->id;
}

StatusCode srch_parse(const Command *cmd, FilterSpec *spec) {
    memset(spec, 0, sizeof(*spec));
    spec->state = "any";
    spec->sort = "fit";
    spec->order = "desc";
    spec->limit = 0;
    if (lex_stray_key(cmd, FILTER_KEYS, 7)) {
        return ST_BAD_ARG;
    }
    if (lex_has(cmd, "row")) {
        if (lex_arg_int(cmd, "row", 0, 49, &spec->row) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec->has_row = true;
    }
    if (lex_has(cmd, "col")) {
        if (lex_arg_int(cmd, "col", 0, 49, &spec->col) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec->has_col = true;
    }
    StatusCode status = lex_arg_choice_default(cmd, "state", STATES, 3, "any", &spec->state);
    if (status != ST_OK) {
        return status;
    }
    if (lex_has(cmd, "minfit")) {
        if (lex_arg_int(cmd, "minfit", 0, 100, &spec->minfit) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec->has_minfit = true;
    }
    status = lex_arg_choice_default(cmd, "sort", SORTS, 4, "fit", &spec->sort);
    if (status != ST_OK) {
        return status;
    }
    const char *chosen = "";
    status = lex_arg_choice_default(cmd, "order", ORDERS, 2, "", &chosen);
    if (status != ST_OK) {
        return status;
    }
    if (chosen[0] != '\0') {
        spec->order = chosen;
    } else if (strcmp(spec->sort, "fit") == 0 || strcmp(spec->sort, "rot") == 0) {
        spec->order = "desc";
    } else {
        spec->order = "asc";
    }
    return lex_arg_int_default(cmd, "limit", 0, 9999, 0, &spec->limit);
}

int srch_filter(Registry *reg, const FilterSpec *spec, Piece **out, int capacity) {
    int count = 0;
    for (int id = 1; id < ID_LIMIT; ++id) {
        Piece *piece = reg->by_id[id];
        if (piece == NULL || !matches(piece, spec)) {
            continue;
        }
        if (count >= capacity) {
            break;
        }
        int index = count;
        while (index > 0 && comes_before(piece, out[index - 1], spec)) {
            out[index] = out[index - 1];
            index -= 1;
        }
        out[index] = piece;
        count += 1;
    }
    if (spec->limit > 0 && (int64_t)count > spec->limit) {
        count = (int)spec->limit;
    }
    return count;
}
