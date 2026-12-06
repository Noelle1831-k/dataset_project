#include "app.h"

void stats_handle(State *st, const Tokens *ts) {
    if (ts->n != 1) {
        printf("ERR E_SYNTAX\n");
        return;
    }
    if (!st->ready) {
        printf("ERR E_STATE\n");
        return;
    }
    int count = st->count;
    int total = 0;
    int borders = 0;
    int fx[4] = {0, 0, 0, 0};
    int areas[MAX_PHOTOS];
    int i = 0;
    while (i < count) {
        const Item *it = &st->items[i];
        total += it->w * it->h;
        borders += it->border;
        fx[it->effect] += 1;
        areas[i] = it->w * it->h;
        i += 1;
    }
    int coverage = total * 10000 / (st->cw * st->ch);
    int mean = count ? total / count : 0;
    int median = median_area(areas, count);
    int largest = max_area(st);
    printf("STATS count=%d area=%d coverage=%d mean=%d median=%d max=%d borders=%d fx0=%d fx1=%d fx2=%d fx3=%d\n",
           count, total, coverage, mean, median, largest, borders,
           fx[0], fx[1], fx[2], fx[3]);
}

static char fill_char(const State *st, int px, int py) {
    int i = 0;
    while (i < st->count) {
        const Item *it = &st->items[i];
        if (it->x <= px && px < it->x + it->w && it->y <= py && py < it->y + it->h) {
            char ch = it->id[0];
            if (ch >= 'a' && ch <= 'z') {
                ch = (char)(ch - 'a' + 'A');
            }
            return ch;
        }
        i += 1;
    }
    return '.';
}

void export_handle(State *st, const Tokens *ts) {
    if (ts->n != 1) {
        printf("ERR E_SYNTAX\n");
        return;
    }
    if (!st->ready) {
        printf("ERR E_STATE\n");
        return;
    }
    printf("EXPORT %d %d\n", st->cw, st->ch);
    int yy = 0;
    while (yy < st->ch) {
        int xx = 0;
        while (xx < st->cw) {
            putchar(fill_char(st, xx, yy));
            xx += 1;
        }
        putchar('\n');
        yy += 1;
    }
    printf("END\n");
}
