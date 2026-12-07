#include "app.h"

void analytics_stats(State *state, char **args, int count) {
    (void)args;
    if (count != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (state->count == 0) {
        printf("STATS 0 0 0 0 0 0 0\n");
        return;
    }
    long long total_area = 0;
    long long total_opacity = 0;
    long long min_x = state->shapes[0].x;
    long long min_y = state->shapes[0].y;
    long long max_right = state->shapes[0].x + state->shapes[0].w;
    long long max_bottom = state->shapes[0].y + state->shapes[0].h;
    for (size_t index = 0; index < state->count; index += 1) {
        Shape shape = state->shapes[index];
        total_area += shape.w * shape.h;
        total_opacity += shape.opacity;
        long long left = shape.x;
        long long top = shape.y;
        long long right = left + shape.w;
        long long bottom = top + shape.h;
        if (left < min_x) {
            min_x = left;
        }
        if (top < min_y) {
            min_y = top;
        }
        if (right > max_right) {
            max_right = right;
        }
        if (bottom > max_bottom) {
            max_bottom = bottom;
        }
    }
    long long bbox_w = max_right - min_x;
    long long bbox_h = max_bottom - min_y;
    long long mean_opacity = total_opacity / (long long)state->count;
    printf("STATS %zu %lld %lld %lld %lld %lld %lld\n", state->count,
        total_area, min_x, min_y, bbox_w, bbox_h, mean_opacity);
}
