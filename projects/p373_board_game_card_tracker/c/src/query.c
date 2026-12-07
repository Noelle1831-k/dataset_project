#include "app.h"

static int card_matches(const Card *card, const SearchFilter *filter) {
    if (!filter->any_folder && strcmp(card->folder, filter->folder) != 0) {
        return 0;
    }
    if (!filter->any_tag) {
        int found = 0;
        for (int index = 0; index < card->tag_count; index += 1) {
            if (strcmp(card->tags[index], filter->tag) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    if (!filter->any_condition &&
        condition_score(card->cond) < condition_score(filter->minimum)) {
        return 0;
    }
    if (card->qty < filter->min_qty) {
        return 0;
    }
    return 1;
}

void search_and_print(State *state, const SearchFilter *filter) {
    Card *items[MAX_CARDS];
    int count = 0;
    for (int index = 0; index < state->card_count; index += 1) {
        if (card_matches(&state->cards[index], filter)) {
            items[count] = &state->cards[index];
            count += 1;
        }
    }
    for (int index = 1; index < count; index += 1) {
        Card *held = items[index];
        int pos = index;
        while (pos > 0 && items[pos - 1]->id > held->id) {
            items[pos] = items[pos - 1];
            pos -= 1;
        }
        items[pos] = held;
    }
    printf("RESULT %d\n", count);
    for (int index = 0; index < count; index += 1) {
        Card *card = items[index];
        char tags[64];
        tags_text(card, tags, sizeof(tags));
        printf("CARD %d %s %d %s %s %s %lld\n", card->id, card->name,
               card->qty, card->cond, card->folder, tags, card_value(card));
    }
}
