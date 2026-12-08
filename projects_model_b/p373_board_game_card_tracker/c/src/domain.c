#include "common.h"

static const char *COND_NAMES[5] = {"MINT", "NEAR_MINT", "EXCELLENT", "GOOD", "PLAYED"};
static const int64_t COND_WEIGHTS[5] = {1000, 850, 700, 450, 200};

static bool card_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

static StatusCode copy_token(const char *raw, char *out) {
    size_t length = strlen(raw);
    if (length < 1 || length > 31) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        if (!card_char(raw[index])) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

int64_t dom_weight(const char *condition) {
    for (int index = 0; index < 5; index++) {
        if (strcmp(condition, COND_NAMES[index]) == 0) {
            return COND_WEIGHTS[index];
        }
    }
    return -1;
}

int dom_condition_index(const char *condition) {
    for (int index = 0; index < 5; index++) {
        if (strcmp(condition, COND_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int64_t dom_score(const Card *card) {
    int index = dom_condition_index(card->condition);
    if (index < 0) {
        return 0;
    }
    return card->qty * card->value * COND_WEIGHTS[index] / 1000;
}

void dom_line(const Card *card, char *out, size_t cap) {
    snprintf(out, cap,
             "CARD id=%s name=%s qty=%" PRId64 " cond=%s folder=%s tag=%s "
             "value=%" PRId64 " score=%" PRId64,
             card->id, card->name, card->qty, card->condition,
             card->folder, card->tag, card->value, dom_score(card));
}

StatusCode dom_build(const TokenList *tokens, size_t start, Card *card) {
    size_t count = tokens->count - start;
    if (count != 6 && count != 7) {
        return ST_SYNTAX;
    }
    memset(card, 0, sizeof(*card));
    StatusCode status = copy_token(tokens->items[start], card->id);
    if (status != ST_OK) return status;
    status = copy_token(tokens->items[start + 1], card->name);
    if (status != ST_OK) return status;
    status = lex_decode_int(tokens->items[start + 2], 1, 999, &card->qty);
    if (status != ST_OK) return status;
    char cond[COND_TEXT];
    if (strlen(tokens->items[start + 3]) >= sizeof(cond)) {
        return ST_BAD_ARG;
    }
    strcpy(cond, tokens->items[start + 3]);
    lex_upper(cond);
    if (dom_weight(cond) < 0) {
        return ST_BAD_ARG;
    }
    strcpy(card->condition, cond);
    status = copy_token(tokens->items[start + 4], card->folder);
    if (status != ST_OK) return status;
    status = copy_token(tokens->items[start + 5], card->tag);
    if (status != ST_OK) return status;
    const char *value_text = count == 7 ? tokens->items[start + 6] : "10";
    return lex_decode_int(value_text, 0, 9999, &card->value);
}

StatusCode dom_apply(const Card *card, const char *field, const char *raw, Card *out) {
    *out = *card;
    if (strcmp(field, "qty") == 0) {
        return lex_decode_int(raw, 1, 999, &out->qty);
    }
    if (strcmp(field, "value") == 0) {
        return lex_decode_int(raw, 0, 9999, &out->value);
    }
    if (strcmp(field, "condition") == 0) {
        char cond[COND_TEXT];
        if (strlen(raw) >= sizeof(cond)) {
            return ST_BAD_ARG;
        }
        strcpy(cond, raw);
        lex_upper(cond);
        if (dom_weight(cond) < 0) {
            return ST_BAD_ARG;
        }
        strcpy(out->condition, cond);
        return ST_OK;
    }
    if (strcmp(field, "folder") == 0) {
        return copy_token(raw, out->folder);
    }
    if (strcmp(field, "tag") == 0) {
        return copy_token(raw, out->tag);
    }
    return ST_UNKNOWN;
}
