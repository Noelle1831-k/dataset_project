#include "app.h"

int mutate_add(State *state, int id, const char *name, int qty, const char *cond,
               const char *folder, char tags[][TAG_LEN], int tag_count,
               long long *value, const char **error) {
    if (find_card(state, id) != NULL) {
        *error = "DUPLICATE";
        return 0;
    }
    if (state->card_count >= MAX_CARDS) {
        *error = "CAPACITY";
        return 0;
    }
    Card card;
    memset(&card, 0, sizeof(card));
    card.id = id;
    copy_string(card.name, NAME_LEN, name);
    card.qty = qty;
    copy_string(card.cond, COND_LEN, cond);
    copy_string(card.folder, FOLDER_LEN, folder);
    card.tag_count = tag_count;
    for (int index = 0; index < tag_count; index += 1) {
        copy_string(card.tags[index], TAG_LEN, tags[index]);
    }
    if (!put_card(state, &card)) {
        *error = "CAPACITY";
        return 0;
    }
    push_history(state, "ADD", &card, 0);
    *value = card_value(&card);
    return 1;
}

int mutate_update(State *state, int id, const char *field, const char *value,
                  const char **error) {
    Card *card = find_card(state, id);
    if (card == NULL) {
        *error = "NOTFOUND";
        return 0;
    }
    Card old = *card;
    if (strcmp(field, "TAG") == 0) {
        char sign = value[0];
        const char *tag = value + 1;
        if (sign == '+') {
            for (int index = 0; index < card->tag_count; index += 1) {
                if (strcmp(card->tags[index], tag) == 0) {
                    *error = "DUPLICATE";
                    return 0;
                }
            }
            if (card->tag_count >= MAX_TAGS) {
                *error = "LIMIT";
                return 0;
            }
            int pos = card->tag_count;
            while (pos > 0 && strcmp(card->tags[pos - 1], tag) > 0) {
                copy_string(card->tags[pos], TAG_LEN, card->tags[pos - 1]);
                pos -= 1;
            }
            copy_string(card->tags[pos], TAG_LEN, tag);
            card->tag_count += 1;
        } else {
            int pos = -1;
            for (int index = 0; index < card->tag_count; index += 1) {
                if (strcmp(card->tags[index], tag) == 0) {
                    pos = index;
                    break;
                }
            }
            if (pos < 0) {
                *error = "NOTFOUND";
                return 0;
            }
            for (int index = pos; index + 1 < card->tag_count; index += 1) {
                copy_string(card->tags[index], TAG_LEN, card->tags[index + 1]);
            }
            card->tag_count -= 1;
        }
    } else if (strcmp(field, "QTY") == 0) {
        int qty = 0;
        if (!parse_integer(value, 0, 99, &qty)) {
            *error = "ARG";
            return 0;
        }
        card->qty = qty;
    } else if (strcmp(field, "COND") == 0) {
        copy_string(card->cond, COND_LEN, value);
    } else if (strcmp(field, "FOLDER") == 0) {
        copy_string(card->folder, FOLDER_LEN, value);
    } else if (strcmp(field, "NAME") == 0) {
        copy_string(card->name, NAME_LEN, value);
    } else {
        *error = "DOMAIN";
        return 0;
    }
    push_history(state, "UPDATE", &old, 1);
    return 1;
}

int mutate_remove(State *state, int id, const char **error) {
    Card *card = find_card(state, id);
    if (card == NULL) {
        *error = "NOTFOUND";
        return 0;
    }
    Card old = *card;
    delete_card(state, id);
    push_history(state, "REMOVE", &old, 1);
    return 1;
}
