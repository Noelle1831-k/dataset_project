#include "common.h"

static char sort_key[8];
static int sort_descending;

static bool card_matches(const Card *card, const SearchQuery *query) {
    if (query->has_id && strcmp(card->id, query->id) != 0) return false;
    if (query->has_name && strcmp(card->name, query->name) != 0) return false;
    if (query->has_folder && strcmp(card->folder, query->folder) != 0) return false;
    if (query->has_tag && strcmp(card->tag, query->tag) != 0) return false;
    if (query->has_cond && strcmp(card->condition, query->cond) != 0) return false;
    if (card->qty < query->min_qty || card->qty > query->max_qty) return false;
    if (card->value < query->min_value || card->value > query->max_value) return false;
    return true;
}

static int compare_cards(const void *left_ptr, const void *right_ptr) {
    const Card *left = (const Card *)left_ptr;
    const Card *right = (const Card *)right_ptr;
    int comparison = 0;
    if (strcmp(sort_key, "id") == 0) {
        comparison = strcmp(left->id, right->id);
    } else if (strcmp(sort_key, "name") == 0) {
        comparison = strcmp(left->name, right->name);
    } else {
        int64_t a = 0;
        int64_t b = 0;
        if (strcmp(sort_key, "value") == 0) {
            a = left->value;
            b = right->value;
        } else if (strcmp(sort_key, "qty") == 0) {
            a = left->qty;
            b = right->qty;
        } else if (strcmp(sort_key, "cond") == 0) {
            a = dom_weight(left->condition);
            b = dom_weight(right->condition);
        } else {
            a = dom_score(left);
            b = dom_score(right);
        }
        comparison = a < b ? -1 : a > b ? 1 : 0;
    }
    if (comparison == 0) {
        return strcmp(left->id, right->id);
    }
    return sort_descending ? -comparison : comparison;
}

StatusCode srch_run(const Registry *registry, const SearchQuery *query, Lines *lines) {
    if (query->has_cond && dom_weight(query->cond) < 0) {
        return ST_BAD_ARG;
    }
    size_t count = 0;
    const Card *items = reg_items(registry, &count);
    Card *chosen = (Card *)malloc((count == 0 ? 1 : count) * sizeof(Card));
    if (chosen == NULL) {
        return ST_STATE;
    }
    size_t chosen_count = 0;
    for (size_t index = 0; index < count; index++) {
        if (card_matches(&items[index], query)) {
            chosen[chosen_count++] = items[index];
        }
    }
    strcpy(sort_key, query->sort);
    sort_descending = strcmp(query->order, "desc") == 0;
    qsort(chosen, chosen_count, sizeof(Card), compare_cards);
    size_t shown = chosen_count;
    if (shown > (size_t)query->limit) {
        shown = (size_t)query->limit;
    }
    char text[LINE_TEXT];
    snprintf(text, sizeof(text), "SEARCH count=%zu", shown);
    StatusCode status = lines_add(lines, text) ? ST_OK : ST_STATE;
    for (size_t index = 0; status == ST_OK && index < shown; index++) {
        dom_line(&chosen[index], text, sizeof(text));
        if (!lines_add(lines, text)) {
            status = ST_STATE;
        }
    }
    free(chosen);
    return status;
}
