#include "app.h"

int board_covered(const AppState *state) {
    int covered = 0;
    for (int i = 0; i < state->width * state->height; i++) {
        if (state->board[i] != 0) {
            covered++;
        }
    }
    return covered;
}

static int median_of(const int values[], int count) {
    if (count == 0) {
        return 0;
    }
    int sorted[MAX_PIECES];
    for (int i = 0; i < count; i++) {
        sorted[i] = values[i];
    }
    for (int i = 1; i < count; i++) {
        int key = sorted[i];
        int j = i - 1;
        while (j >= 0 && sorted[j] > key) {
            sorted[j + 1] = sorted[j];
            j--;
        }
        sorted[j + 1] = key;
    }
    return sorted[(count - 1) / 2];
}

void cmd_stats(const AppState *state) {
    int pieces = state->piece_count;
    int placed = 0;
    int total_cells = 0;
    int counts[MAX_PIECES];
    for (int i = 0; i < state->piece_count; i++) {
        if (state->pieces[i].placed) {
            counts[placed] = cell_count(&state->pieces[i]);
            total_cells += counts[placed];
            placed++;
        }
    }
    int covered = board_covered(state);
    int area = state->width * state->height;
    int free_cells = area - covered;
    int fill_bp = covered * 10000 / area;
    int mean_x100 = 0;
    if (placed > 0) {
        mean_x100 = total_cells * 100 / placed;
    }
    int median = median_of(counts, placed);
    printf("STATS pieces=%d placed=%d covered=%d free=%d fill_bp=%d "
           "mean_cells_x100=%d median_cells=%d\n",
           pieces, placed, covered, free_cells, fill_bp, mean_x100, median);
}
