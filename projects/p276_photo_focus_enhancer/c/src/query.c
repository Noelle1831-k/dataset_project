#include "app.h"

void command_scan(Store *store, const char *ident, long long low, long long high) {
    Image *image = store_get(store, ident);
    if (image == NULL) {
        printf("ERR NO_IMAGE\n");
        return;
    }
    if (low < 0 || low > 255 || high < 0 || high > 255 || low > high) {
        printf("ERR RANGE\n");
        return;
    }
    int count = 0;
    for (int y = 0; y < image->h; y += 1) {
        for (int x = 0; x < image->w; x += 1) {
            int value = image->pixels[y * image->w + x];
            if (value < (int)low) {
                continue;
            }
            if (value > (int)high) {
                continue;
            }
            printf("P %d %d %d\n", x, y, value);
            count += 1;
        }
    }
    printf("END %d\n", count);
}
