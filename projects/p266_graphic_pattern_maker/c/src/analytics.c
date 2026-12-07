#include "app.h"

static long long filled_pixels(const Canvas *canvas, long long *sum)
{
    long long filled = 0;
    long long total = 0;
    int cells = canvas->width * canvas->height;
    for (int i = 0; i < cells; i += 1) {
        int value = canvas->cells[i];
        if (value == 0) {
            continue;
        }
        filled += 1;
        total += (long long)value;
    }
    *sum = total;
    return filled;
}

void stats_print(const Canvas *canvas)
{
    if (canvas == NULL) {
        printf("ERR NOINIT\n");
        return;
    }
    long long sum = 0;
    long long filled = filled_pixels(canvas, &sum);
    long long cells = (long long)canvas->width * (long long)canvas->height;
    long long empty = cells - filled;
    long long mean = 0;
    if (filled > 0) {
        mean = sum / filled;
    }
    int counts[COLOR_SLOTS];
    int colors = histogram_counts(canvas, counts);
    printf("STATS filled=%lld empty=%lld colors=%d sum=%lld mean=%lld\n",
           filled, empty, colors, sum, mean);
    char buffer[128];
    rank_line(counts, buffer, (int)sizeof(buffer));
    printf("%s\n", buffer);
    printf("GRID\n");
    for (int y = 0; y < canvas->height; y += 1) {
        for (int x = 0; x < canvas->width; x += 1) {
            printf("%d", canvas_get(canvas, x, y));
            if (((x + 1) % canvas->width) == 0) {
                printf("\n");
            }
        }
    }
}
