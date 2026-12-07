#include "app.h"

static bool better(const int *lum, int left, int right) {
    if (lum[left] > lum[right]) {
        return true;
    }
    if (lum[left] == lum[right] && left < right) {
        return true;
    }
    return false;
}

void render_top(const Image *img, int k) {
    int lum[MAX_PIXELS];
    int idxs[100];
    int count = 0;
    for (int i = 0; i < img->n; i += 1) {
        int base = i * 3;
        lum[i] = luma(img->px[base], img->px[base + 1], img->px[base + 2]);
    }
    for (int idx = 0; idx < img->n; idx += 1) {
        if (count < k) {
            idxs[count] = idx;
            count += 1;
            int j = count - 1;
            while (j > 0) {
                int a = idxs[j - 1];
                int b = idxs[j];
                if (!better(lum, a, b)) {
                    break;
                }
                idxs[j - 1] = b;
                idxs[j] = a;
                j -= 1;
            }
            continue;
        }
        int last = idxs[count - 1];
        if (!better(lum, idx, last)) {
            continue;
        }
        idxs[count - 1] = idx;
        int j = k - 1;
        while (j > 0) {
            int a = idxs[j - 1];
            int b = idxs[j];
            if (!better(lum, a, b)) {
                break;
            }
            idxs[j - 1] = b;
            idxs[j] = a;
            j -= 1;
        }
    }
    printf("TOP %s k=%d\n", img->id, k);
    for (int rank = 0; rank < count; rank += 1) {
        int idx = idxs[rank];
        int base = idx * 3;
        printf("PIX %d %d %d %d %d %d\n", rank + 1, idx, lum[idx],
               img->px[base], img->px[base + 1], img->px[base + 2]);
    }
}
