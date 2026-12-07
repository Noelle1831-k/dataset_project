#include "app.h"

void copy_string(char *dst, size_t size, const char *src) {
    if (size == 0) {
        return;
    }
    snprintf(dst, size, "%s", src);
}

void init_state(State *state) {
    memset(state, 0, sizeof(*state));
    state->card_count = 0;
    state->history_count = 0;
}

Card *find_card(State *state, int id) {
    for (int index = 0; index < state->card_count; index += 1) {
        if (state->cards[index].id == id) {
            return &state->cards[index];
        }
    }
    return NULL;
}

int put_card(State *state, const Card *card) {
    Card *existing = find_card(state, card->id);
    if (existing != NULL) {
        *existing = *card;
        return 1;
    }
    if (state->card_count >= MAX_CARDS) {
        return 0;
    }
    state->cards[state->card_count] = *card;
    state->card_count += 1;
    return 1;
}

int delete_card(State *state, int id) {
    for (int index = 0; index < state->card_count; index += 1) {
        if (state->cards[index].id == id) {
            for (int pos = index; pos + 1 < state->card_count; pos += 1) {
                state->cards[pos] = state->cards[pos + 1];
            }
            state->card_count -= 1;
            return 1;
        }
    }
    return 0;
}

long long card_value(const Card *card) {
    return (long long)card->qty * condition_score(card->cond);
}

void tags_text(const Card *card, char *out, int out_size) {
    if (card->tag_count == 0) {
        copy_string(out, (size_t)out_size, "-");
        return;
    }
    char text[64];
    int used = 0;
    for (int index = 0; index < card->tag_count; index += 1) {
        if (index > 0) {
            text[used] = ',';
            used += 1;
        }
        int length = (int)strlen(card->tags[index]);
        memcpy(text + used, card->tags[index], (size_t)length);
        used += length;
    }
    text[used] = '\0';
    copy_string(out, (size_t)out_size, text);
}
