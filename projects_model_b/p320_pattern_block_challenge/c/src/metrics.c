#include "common.h"

static void append(char *out, size_t cap, int *used, const char *format, ...) {
    if (*used >= (int)cap) return;
    {
        va_list args;
        int written;
        va_start(args, format);
        written = vsnprintf(out + *used, cap - (size_t)*used, format, args);
        va_end(args);
        if (written > 0) *used += written;
    }
}

int met_scaled_mean(const Block *blocks, int count) {
    int total = 0;
    int i;
    if (count == 0) return 0;
    for (i = 0; i < count; i++) total += blocks[i].area;
    return total * 100 / count;
}

int met_scaled_median(const Block *blocks, int count) {
    int values[256];
    int i, j, middle;
    if (count == 0) return 0;
    for (i = 0; i < count; i++) {
        int key = blocks[i].area;
        j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = key;
    }
    middle = count / 2;
    if (count % 2 == 1) return values[middle] * 100;
    return (values[middle - 1] + values[middle]) * 50;
}

int met_outliers(const Block *blocks, int count, int mean_scaled) {
    int total = 0;
    int i;
    for (i = 0; i < count; i++) if (blocks[i].area * 100 > 2 * mean_scaled) total++;
    return total;
}

bool met_render(const Game *game, const Block *blocks, int count, int hint, int empty_row, int empty_col, char *out, size_t cap) {
    int target = game->rows * game->cols;
    int coverage = reg_coverage(&game->registry);
    int pct = target > 0 ? coverage * 10000 / target : 0;
    int complete = coverage == target ? 1 : 0;
    int total = 0;
    int mean, median, outliers, used = 0;
    int i;
    for (i = 0; i < count; i++) total += blocks[i].area;
    mean = met_scaled_mean(blocks, count);
    median = met_scaled_median(blocks, count);
    outliers = met_outliers(blocks, count, mean);
    append(out, cap, &used,
           "REPORT level=%d rows=%d cols=%d target=%d coverage=%d pct_bps=%d complete=%d placed=%d removed=%d",
           game->level, game->rows, game->cols, target, coverage, pct, complete,
           reg_placed_count(&game->registry), reg_removed_count(&game->registry));
    append(out, cap, &used, "\nSTAT filtered=%d area_total=%d mean_x100=%d median_x100=%d outliers=%d",
           count, total, mean, median, outliers);
    if (hint != 0) {
        if (empty_row < 0) append(out, cap, &used, "\nHINT complete=1");
        else append(out, cap, &used, "\nHINT row=%d col=%d kind=tri rot=0", empty_row, empty_col);
    }
    for (i = 0; i < count; i++) {
        append(out, cap, &used, "\nBLOCK id=%d kind=%s status=%s rot=%d row=%d col=%d area=%d",
               blocks[i].id, blocks[i].kind, blocks[i].status, blocks[i].rot,
               blocks[i].row, blocks[i].col, blocks[i].area);
    }
    return used < (int)cap;
}
