#include "common.h"

static int cmp_piece_ptr(const void *left, const void *right) {
    const Piece *a = *(const Piece *const *)left;
    const Piece *b = *(const Piece *const *)right;
    return strcmp(a->id, b->id);
}

static int cmp_row(const void *left, const void *right) {
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    int cat_cmp;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    if (a->solved != b->solved) return a->solved > b->solved ? -1 : 1;
    cat_cmp = strcmp(a->cat, b->cat);
    return cat_cmp;
}

int srch_state_allowed(const char *value) {
    return strcmp(value, "pending") == 0 || strcmp(value, "placed") == 0 || strcmp(value, "solved") == 0 ||
           strcmp(value, "aligned") == 0 || strcmp(value, "twisted") == 0 ||
           strcmp(value, "misplaced") == 0 || strcmp(value, "any") == 0;
}

int srch_matches(const Piece *piece, const char *wanted) {
    if (strcmp(wanted, "any") == 0) return 1;
    if (strcmp(wanted, "placed") == 0) return piece->slot > 0;
    return strcmp(dom_state(piece), wanted) == 0;
}

int srch_filter(const Registry *registry, const char *cat, const char *state, Piece **out, int max) {
    int i, count = 0;
    for (i = 0; i < registry->count && count < max; ++i) {
        Piece *piece = (Piece *)&registry->pieces[i];
        if (cat[0] != '\0' && strcmp(piece->cat, cat) != 0) continue;
        if (state[0] != '\0' && !srch_matches(piece, state)) continue;
        out[count++] = piece;
    }
    qsort(out, (size_t)count, sizeof(Piece *), cmp_piece_ptr);
    return count;
}

int srch_leaderboard(const Registry *registry, int limit, Row *rows, int max) {
    int i, j, count = 0;
    for (i = 0; i < registry->count; ++i) {
        const Piece *piece = &registry->pieces[i];
        Row *row = NULL;
        for (j = 0; j < count; ++j) {
            if (strcmp(rows[j].cat, piece->cat) == 0) { row = &rows[j]; break; }
        }
        if (row == NULL && count < max) {
            row = &rows[count++];
            memset(row, 0, sizeof(*row));
            strncpy(row->cat, piece->cat, NAME_LEN);
            row->cat[NAME_LEN] = '\0';
        }
        if (row == NULL) continue;
        row->pieces++;
        if (strcmp(dom_state(piece), "solved") == 0) row->solved++;
        row->score += dom_score(piece);
    }
    qsort(rows, (size_t)count, sizeof(Row), cmp_row);
    return count < limit ? count : limit;
}
