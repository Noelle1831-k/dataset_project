#include "app.h"

bool card_matches_category(const Card *card, const char *category) {
    if (category == NULL || category[0] == '\0') {
        return true;
    }
    if (strcmp(category, "*") == 0) {
        return true;
    }
    return strcmp(card->category, category) == 0;
}

int query_select(const Store *store, const char *category, int min_score,
                 Card *out, int max_out) {
    int picked = 0;
    int i = 0;
    while (i < store->count) {
        const Card *card = &store->cards[i];
        i += 1;
        if (!card_matches_category(card, category)) {
            continue;
        }
        if (card->score < min_score) {
            continue;
        }
        if (picked >= max_out) {
            break;
        }
        out[picked] = *card;
        picked += 1;
    }
    return picked;
}
