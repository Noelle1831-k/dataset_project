#include "app.h"

int rank_less(const Card *left, const Card *right, const char *key) {
    long long left_value = card_value(left);
    long long right_value = card_value(right);
    int left_score = condition_score(left->cond);
    int right_score = condition_score(right->cond);
    if (strcmp(key, "VALUE") == 0) {
        if (left_value != right_value) {
            return left_value > right_value;
        }
        if (left->qty != right->qty) {
            return left->qty > right->qty;
        }
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left->id < right->id;
    }
    if (strcmp(key, "QTY") == 0) {
        if (left->qty != right->qty) {
            return left->qty > right->qty;
        }
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left->id < right->id;
    }
    if (strcmp(key, "COND") == 0) {
        if (left_score != right_score) {
            return left_score > right_score;
        }
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left->id < right->id;
    }
    int name_cmp = strcmp(left->name, right->name);
    if (name_cmp != 0) {
        return name_cmp < 0;
    }
    return left->id < right->id;
}

void rank_and_print(State *state, int count, const char *key) {
    Card *items[MAX_CARDS];
    int total = state->card_count;
    for (int index = 0; index < total; index += 1) {
        items[index] = &state->cards[index];
    }
    for (int index = 1; index < total; index += 1) {
        Card *held = items[index];
        int pos = index;
        while (pos > 0 && rank_less(held, items[pos - 1], key)) {
            items[pos] = items[pos - 1];
            pos -= 1;
        }
        items[pos] = held;
    }
    if (count > total) {
        count = total;
    }
    printf("RANK %d\n", count);
    for (int index = 0; index < count; index += 1) {
        Card *card = items[index];
        printf("%d %d %s ", index + 1, card->id, card->name);
        if (strcmp(key, "VALUE") == 0) {
            printf("%lld\n", card_value(card));
        } else if (strcmp(key, "QTY") == 0) {
            printf("%d\n", card->qty);
        } else if (strcmp(key, "COND") == 0) {
            printf("%d\n", condition_score(card->cond));
        } else {
            printf("%s\n", card->name);
        }
    }
}
