#include "app.h"

static void order_by_id(Buffer **items, int count) {
    int i = 1;
    while (i < count) {
        Buffer *held = items[i];
        int j = i - 1;
        while (j >= 0 && strcmp(items[j]->bid, held->bid) > 0) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = held;
        i += 1;
    }
}

void select_lang(Engine *e, const char *lang, Buffer **out, int *count) {
    int n = 0;
    int i = 0;
    while (i < e->buffer_count && n < MAX_BUFFERS) {
        Buffer *b = &e->buffers[i];
        bool wanted = strcmp(lang, "*") == 0 || strcmp(b->lang, lang) == 0;
        if (wanted) {
            out[n] = b;
            n += 1;
        }
        i += 1;
    }
    order_by_id(out, n);
    *count = n;
}

int valid_filter(const char *lang) {
    if (strcmp(lang, "*") == 0) {
        return 1;
    }
    return valid_lang(lang);
}

long long revision_span(Engine *e) {
    long long total = 0;
    for (int i = 0; i < e->buffer_count; i += 1) {
        total += e->buffers[i].rev;
    }
    return total;
}
