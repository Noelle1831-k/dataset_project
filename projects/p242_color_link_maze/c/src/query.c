#include "app.h"

static void print_pairs(const Coord cells[], int count) {
    int i;
    for (i = 0; i < count; i += 1) {
        printf(" %d,%d", cells[i].r, cells[i].c);
    }
}

void handle_query(Store *store, char tokens[][MAX_TOKEN], int n) {
    if (n < 2) {
        printf("ERR ARGS\n");
        return;
    }
    const char *sub = tokens[1];
    if (strcmp(sub, "BOARD") == 0) {
        if (n != 2) {
            printf("ERR ARGS\n");
            return;
        }
        printf("BOARD %d %d\n", store->rows, store->cols);
        int r;
        for (r = 1; r <= store->rows; r += 1) {
            int c;
            for (c = 1; c <= store->cols; c += 1) {
                int value = store_get(store, r, c);
                if (value == 0) {
                    printf(".");
                } else {
                    printf("%d", value);
                }
            }
            printf("\n");
        }
        return;
    }
    if (strcmp(sub, "CELL") == 0) {
        if (n != 4) {
            printf("ERR ARGS\n");
            return;
        }
        long long r = 0;
        long long c = 0;
        if (!parse_int(tokens[2], &r) || !parse_int(tokens[3], &c)) {
            printf("ERR ARGS\n");
            return;
        }
        if (!cell_ok(store->rows, store->cols, r, c)) {
            printf("ERR RANGE\n");
            return;
        }
        int value = store_get(store, (int)r, (int)c);
        if (value == 0) {
            printf("CELL %lld %lld .\n", r, c);
        } else {
            printf("CELL %lld %lld %d\n", r, c, value);
        }
        return;
    }
    if (strcmp(sub, "COLOR") == 0 || strcmp(sub, "ANCHORS") == 0) {
        if (n != 3) {
            printf("ERR ARGS\n");
            return;
        }
        long long color = 0;
        if (!parse_int(tokens[2], &color)) {
            printf("ERR ARGS\n");
            return;
        }
        if (!color_ok(color)) {
            printf("ERR COLOR\n");
            return;
        }
        int hue = (int)color;
        Coord cells[MAX_DIM * MAX_DIM];
        int count = 0;
        if (strcmp(sub, "COLOR") == 0) {
            count = store_color_cells(store, hue, cells);
            printf("COLOR %d %d", hue, count);
        } else {
            count = store_anchors_of(store, hue, cells);
            printf("ANCHORS %d %d", hue, count);
        }
        print_pairs(cells, count);
        printf("\n");
        return;
    }
    printf("ERR ARGS\n");
}
