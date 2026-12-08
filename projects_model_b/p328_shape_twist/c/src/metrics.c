#include "common.h"

void met_evaluate(const State *state, char out[MAX_LINE]) {
    int occupied[MAX_ROWS][MAX_COLS];
    memset(occupied, 0, sizeof(occupied));
    int total_occupied = 0;
    for (int index = 0; index < state->count; index++) {
        const Shape *shape = &state->shapes[index];
        for (int cell = 0; cell < shape->n; cell++) {
            int x = shape->cells[cell][0];
            int y = shape->cells[cell][1];
            occupied[y][x] = 1;
            total_occupied++;
        }
    }
    int target = 0;
    int covered = 0;
    for (int y = 0; y < state->rows; y++) {
        for (int x = 0; x < state->cols; x++) {
            if (state->mask[y][x] == 1) {
                target++;
                if (occupied[y][x] == 1) {
                    covered++;
                }
            }
        }
    }
    int overshoot = total_occupied - covered;
    int missing = target - covered;
    int raw = 1000 * covered - 600 * overshoot - 200 * missing;
    int score = 0;
    if (raw > 0) {
        score = raw / target;
        if (score > 1000) {
            score = 1000;
        }
    }
    int solved = covered == target && overshoot == 0 && missing == 0 ? 1 : 0;
    snprintf(out, MAX_LINE,
        "OK EVAL score=%d covered=%d target=%d overshoot=%d missing=%d placed=%d solved=%d",
        score, covered, target, overshoot, missing, state->count, solved);
}

void met_shape_line(const Shape *shape, char out[MAX_LINE]) {
    snprintf(out, MAX_LINE,
        "SHAPE id=%s kind=%c rot=%d flip=%d x=%d y=%d cells=%d",
        shape->id, shape->kind, shape->rot, shape->flip, shape->x, shape->y,
        shape->n);
}

int met_render_state(const State *state, int history,
                     char lines[][MAX_LINE], int max_lines) {
    Shape sorted[MAX_SHAPES];
    int count = srch_sorted(state->shapes, state->count, sorted);
    int target = 0;
    for (int y = 0; y < state->rows; y++) {
        for (int x = 0; x < state->cols; x++) {
            target += state->mask[y][x];
        }
    }
    int used = 0;
    snprintf(lines[used], MAX_LINE,
        "STATE rows=%d cols=%d target=%d placed=%d turn=%d history=%d",
        state->rows, state->cols, target, state->count, state->turn, history);
    used++;
    for (int index = 0; index < count && used < max_lines; index++) {
        met_shape_line(&sorted[index], lines[used]);
        used++;
    }
    return used;
}
