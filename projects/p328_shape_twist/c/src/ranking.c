#include "app.h"

int count_fits(const Engine *engine, const Piece *piece, int *first_x, int *first_y) {
    int fits = 0;
    *first_x = -1;
    *first_y = -1;
    for (int y = 0; y < engine->height; y++) {
        for (int x = 0; x < engine->width; x++) {
            if (placement_error(engine, piece->cells, piece->cell_count, x, y) == ERR_NONE) {
                fits++;
                if (*first_x < 0) {
                    *first_x = x;
                    *first_y = y;
                }
            }
        }
    }
    return fits;
}

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->fits != b->fits) {
        return a->fits > b->fits ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_candidates(Engine *engine, int limit, RankRow **rows_out) {
    *rows_out = NULL;
    if (engine->piece_count < 1) {
        return 0;
    }
    RankRow *rows = (RankRow *)calloc((size_t)engine->piece_count, sizeof(RankRow));
    if (rows == NULL) {
        return 0;
    }
    int candidates = 0;
    for (int i = 0; i < engine->piece_count; i++) {
        Piece *piece = &engine->pieces[i];
        if (piece->placed) {
            continue;
        }
        int best_x = -1;
        int best_y = -1;
        int fits = count_fits(engine, piece, &best_x, &best_y);
        RankRow *row = &rows[candidates];
        strcpy(row->id, piece->id);
        row->kind = piece->kind;
        row->fits = fits;
        row->x = best_x;
        row->y = best_y;
        candidates++;
    }
    qsort(rows, (size_t)candidates, sizeof(RankRow), compare_rows);
    int shown = limit;
    if (shown > candidates) {
        shown = candidates;
    }
    if (shown > 0) {
        RankRow *selected = (RankRow *)calloc((size_t)shown, sizeof(RankRow));
        if (selected == NULL) {
            free(rows);
            return 0;
        }
        for (int i = 0; i < shown; i++) {
            selected[i] = rows[i];
        }
        *rows_out = selected;
    }
    free(rows);
    return candidates;
}
