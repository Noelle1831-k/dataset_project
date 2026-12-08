#include "common.h"

void ops_init(Engine *engine, int rows, int cols,
              const int mask[MAX_ROWS][MAX_COLS]) {
    engine->initialized = 1;
    engine->state.rows = rows;
    engine->state.cols = cols;
    engine->state.turn = 0;
    engine->state.count = 0;
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            engine->state.mask[y][x] = mask[y][x];
        }
    }
    jrn_clear(&engine->journal);
}

void ops_place(Engine *engine, const char *id, char kind, int rot, int flip,
               int x, int y, char out[MAX_LINE]) {
    if (!dom_is_kind(kind)) {
        strcpy(out, "ERR KIND");
        return;
    }
    int cells[MAX_CELLS][2];
    int n = dom_shape_cells(kind, rot, flip, x, y, cells);
    if (!dom_cells_in_bounds(cells, n, engine->state.rows, engine->state.cols)) {
        strcpy(out, "ERR BOUNDS");
        return;
    }
    if (reg_find(&engine->state, id) >= 0) {
        strcpy(out, "ERR DUP_ID");
        return;
    }
    if (reg_collides(&engine->state, cells, n, NULL)) {
        strcpy(out, "ERR COLLISION");
        return;
    }
    if (!jrn_record(&engine->journal, &engine->state)) {
        strcpy(out, "ERR ARG");
        return;
    }
    Shape shape;
    memset(&shape, 0, sizeof(shape));
    strcpy(shape.id, id);
    shape.kind = kind;
    shape.rot = rot;
    shape.flip = flip;
    shape.x = x;
    shape.y = y;
    shape.n = n;
    for (int index = 0; index < n; index++) {
        shape.cells[index][0] = cells[index][0];
        shape.cells[index][1] = cells[index][1];
    }
    if (!reg_add(&engine->state, &shape)) {
        strcpy(out, "ERR ARG");
        return;
    }
    engine->state.turn++;
    snprintf(out, MAX_LINE, "OK PLACE id=%s cells=%d used=%d turn=%d",
        id, n, reg_used_cells(&engine->state), engine->state.turn);
}

void ops_twist(Engine *engine, const char *id, int has_rot, int rot,
               int has_flip, int flip, char out[MAX_LINE]) {
    int index = reg_find(&engine->state, id);
    if (index < 0) {
        strcpy(out, "ERR NOT_FOUND");
        return;
    }
    Shape *shape = &engine->state.shapes[index];
    int next_rot = has_rot ? rot : shape->rot;
    int next_flip = has_flip ? flip : shape->flip;
    int cells[MAX_CELLS][2];
    int n = dom_shape_cells(shape->kind, next_rot, next_flip, shape->x, shape->y, cells);
    if (!dom_cells_in_bounds(cells, n, engine->state.rows, engine->state.cols)) {
        strcpy(out, "ERR BOUNDS");
        return;
    }
    if (reg_collides(&engine->state, cells, n, id)) {
        strcpy(out, "ERR COLLISION");
        return;
    }
    if (!jrn_record(&engine->journal, &engine->state)) {
        strcpy(out, "ERR ARG");
        return;
    }
    shape->rot = next_rot;
    shape->flip = next_flip;
    shape->n = n;
    for (int cell = 0; cell < n; cell++) {
        shape->cells[cell][0] = cells[cell][0];
        shape->cells[cell][1] = cells[cell][1];
    }
    engine->state.turn++;
    snprintf(out, MAX_LINE, "OK TWIST id=%s rot=%d flip=%d cells=%d used=%d turn=%d",
        id, next_rot, next_flip, n, reg_used_cells(&engine->state),
        engine->state.turn);
}

void ops_remove(Engine *engine, const char *id, char out[MAX_LINE]) {
    int index = reg_find(&engine->state, id);
    if (index < 0) {
        strcpy(out, "ERR NOT_FOUND");
        return;
    }
    int freed = engine->state.shapes[index].n;
    if (!jrn_record(&engine->journal, &engine->state)) {
        strcpy(out, "ERR ARG");
        return;
    }
    reg_remove(&engine->state, id);
    engine->state.turn++;
    snprintf(out, MAX_LINE, "OK REMOVE id=%s freed=%d placed=%d turn=%d",
        id, freed, reg_count(&engine->state), engine->state.turn);
}

void ops_evaluate(const Engine *engine, char out[MAX_LINE]) {
    met_evaluate(&engine->state, out);
}

void ops_undo(Engine *engine, int steps, char out[MAX_LINE]) {
    State chosen;
    int applied = 0;
    if (!jrn_rollback(&engine->journal, steps, &chosen, &applied)) {
        strcpy(out, "ERR EMPTY");
        return;
    }
    engine->state = chosen;
    snprintf(out, MAX_LINE, "OK UNDO applied=%d turn=%d placed=%d",
        applied, engine->state.turn, reg_count(&engine->state));
}

int ops_state(const Engine *engine, char lines[][MAX_LINE], int max_lines) {
    return met_render_state(&engine->state, jrn_depth(&engine->journal),
        lines, max_lines);
}
