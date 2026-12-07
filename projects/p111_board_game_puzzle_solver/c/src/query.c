#include "app.h"

void query_count_report(const Board *b, char *out) {
    int on = 0;
    int total = b->rows * b->cols;
    int r;
    int c;
    for (r = 0; r < b->rows; r += 1) {
        for (c = 0; c < b->cols; c += 1) {
            if (b->cell[r][c] == 1) {
                on += 1;
            }
        }
    }
    snprintf(out, OUT_SIZE, "COUNT on=%d off=%d total=%d", on, total - on, total);
}

void query_render_state(const Board *b) {
    int r;
    int c;
    printf("STATE %d %d\n", b->rows, b->cols);
    for (r = 0; r < b->rows; r += 1) {
        for (c = 0; c < b->cols; c += 1) {
            printf("%d", b->cell[r][c]);
        }
        printf("\n");
    }
}
