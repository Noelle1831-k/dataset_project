#include "app.h"

static int listing_compare(const void *left, const void *right) {
    const Listing *a = *(const Listing *const *)left;
    const Listing *b = *(const Listing *const *)right;
    if (a->price < b->price) {
        return -1;
    }
    if (a->price > b->price) {
        return 1;
    }
    int order = strcmp(a->item_id, b->item_id);
    if (order < 0) {
        return -1;
    }
    if (order > 0) {
        return 1;
    }
    return 0;
}

void cmd_search(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
                char *out, size_t cap) {
    if (argc != 3) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    ll max_price = 0;
    if (!valid_word(tokens[1]) ||
        !bounded_int(tokens[2], 0, 1000000000LL, &max_price)) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    char keyword[WORD_LEN + 1];
    lower_ascii(tokens[1], keyword);
    const Listing *rows[MAX_LISTINGS];
    int count = 0;
    int i = 0;
    while (i < board->state.listing_count) {
        const Listing *listing = &board->state.listings[i];
        if (listing_active(listing) && listing->price <= max_price) {
            char name[WORD_LEN + 1];
            char category[WORD_LEN + 1];
            lower_ascii(listing->name, name);
            lower_ascii(listing->category, category);
            if (strstr(name, keyword) != NULL ||
                strstr(category, keyword) != NULL) {
                rows[count] = listing;
                count++;
            }
        }
        i++;
    }
    qsort(rows, (size_t)count, sizeof(const Listing *), listing_compare);
    snprintf(out, cap, "RESULT %d", count);
    i = 0;
    while (i < count) {
        char line[400];
        const Listing *item = rows[i];
        snprintf(line, sizeof(line), "\n%s %s %lld %lld %s %s",
                 item->item_id, item->owner, item->price, item->qty,
                 item->name, item->category);
        output_append(out, cap, line);
        i++;
    }
}
