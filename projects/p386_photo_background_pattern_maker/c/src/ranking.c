#include "app.h"

typedef struct {
    int id;
    int opacity;
    long long area;
    long long score;
} RankRow;

static int rank_cmp(const void *a, const void *b) {
    const RankRow *left = (const RankRow *)a;
    const RankRow *right = (const RankRow *)b;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->opacity != right->opacity) {
        return left->opacity > right->opacity ? -1 : 1;
    }
    if (left->id != right->id) {
        return left->id < right->id ? -1 : 1;
    }
    return 0;
}

void handle_rank(App *app, int argc, char **argv, char *out, size_t cap) {
    if (argc != 2) {
        snprintf(out, cap, "ERR SYNTAX\n");
        return;
    }
    if (!app->active) {
        snprintf(out, cap, "ERR STATE\n");
        return;
    }
    long long k = 0;
    if (!parse_int(argv[1], &k)) {
        snprintf(out, cap, "ERR ARG\n");
        return;
    }
    if (k < 1) {
        snprintf(out, cap, "ERR RANGE\n");
        return;
    }
    if (app->layer_count == 0) {
        snprintf(out, cap, "ERR EMPTY\n");
        return;
    }
    RankRow rows[MAX_LAYERS];
    for (int i = 0; i < app->layer_count; i++) {
        rows[i].id = app->layers[i].id;
        rows[i].opacity = app->layers[i].opacity;
        rows[i].area = net_area(app, &app->layers[i]);
        rows[i].score = (rows[i].area * rows[i].opacity) / 10000;
    }
    qsort(rows, (size_t)app->layer_count, sizeof(RankRow), rank_cmp);
    for (int i = 0; i < app->layer_count; i++) {
        if ((long long)i >= k) {
            break;
        }
        out_printf(out, cap, "RANK %d %d %lld %lld\n", i + 1, rows[i].id, rows[i].score, rows[i].area);
    }
}
