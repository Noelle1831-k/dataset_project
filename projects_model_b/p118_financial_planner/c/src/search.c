#include "common.h"

StatusCode srch_parse_period(const char *text, Period *out)
{
    memset(out, 0, sizeof(*out));
    if (strcmp(text, "all") == 0) {
        out->mode = PERIOD_ALL;
        out->lo = 0;
        out->hi = MAX_DAY;
        return ST_OK;
    }
    if (strncmp(text, "range:", 6) == 0) {
        const char *body = text + 6;
        const char *colon = strchr(body, ':');
        if (colon == NULL || colon == body || colon[1] == '\0' ||
            strchr(colon + 1, ':') != NULL) {
            return ST_BAD_ARG;
        }
        size_t low_len = (size_t)(colon - body);
        if (low_len >= TOKEN_MAX) {
            return ST_BAD_ARG;
        }
        char low_text[TOKEN_MAX];
        memcpy(low_text, body, low_len);
        low_text[low_len] = '\0';
        long long low = 0;
        long long high = 0;
        if (lex_decode_int(low_text, 0, MAX_DAY, &low) != ST_OK ||
            lex_decode_int(colon + 1, 0, MAX_DAY, &high) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (low > high) {
            return ST_BAD_ARG;
        }
        out->mode = PERIOD_RANGE;
        out->lo = low;
        out->hi = high;
        return ST_OK;
    }
    if (strncmp(text, "tail:", 5) == 0) {
        long long count = 0;
        if (lex_decode_int(text + 5, 1, MAX_DAY, &count) != ST_OK) {
            return ST_BAD_ARG;
        }
        out->mode = PERIOD_TAIL;
        out->lo = 0;
        out->hi = MAX_DAY;
        out->n = (int)count;
        return ST_OK;
    }
    return ST_BAD_ARG;
}

int srch_select(Registry *reg, const Period *spec, const Entry **out, int cap)
{
    long long low = spec->lo;
    long long high = spec->hi;
    if (spec->mode == PERIOD_TAIL) {
        if (reg->entry_count == 0) {
            return 0;
        }
        long long newest = reg->entries[0].day;
        for (int index = 1; index < reg->entry_count; index++) {
            if (reg->entries[index].day > newest) {
                newest = reg->entries[index].day;
            }
        }
        low = newest - (long long)spec->n + 1;
        if (low < 0) {
            low = 0;
        }
        high = newest;
    }
    int count = 0;
    for (int index = 0; index < reg->entry_count && count < cap; index++) {
        Entry *entry = &reg->entries[index];
        if (entry->day >= low && entry->day <= high) {
            out[count++] = entry;
        }
    }
    return count;
}

void srch_rows_init(RowList *list)
{
    list->rows = NULL;
    list->count = 0;
    list->cap = 0;
}

void srch_rows_free(RowList *list)
{
    free(list->rows);
    list->rows = NULL;
    list->count = 0;
    list->cap = 0;
}

static void row_push(RowList *list, const char *key, long long value)
{
    if (list->count == list->cap) {
        int next = list->cap == 0 ? 16 : list->cap * 2;
        Row *fresh = realloc(list->rows, (size_t)next * sizeof(Row));
        if (fresh == NULL) {
            return;
        }
        list->rows = fresh;
        list->cap = next;
    }
    Row *row = &list->rows[list->count];
    memset(row, 0, sizeof(*row));
    strncpy(row->key, key, DOM_NAME_MAX);
    row->value = value;
    list->count++;
}

static int compare_rows(const void *left, const void *right)
{
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    if (a->value != b->value) {
        return a->value < b->value ? 1 : -1;
    }
    return strcmp(a->key, b->key);
}

void srch_spend_rows(Registry *reg, RowList *out)
{
    for (int index = 0; index < reg->entry_count; index++) {
        Entry *entry = &reg->entries[index];
        if (entry->kind != DOM_EXPENSE) {
            continue;
        }
        Row *found = NULL;
        for (int slot = 0; slot < out->count; slot++) {
            if (strcmp(out->rows[slot].key, entry->cat) == 0) {
                found = &out->rows[slot];
                break;
            }
        }
        if (found != NULL) {
            found->value += entry->amt;
        } else {
            row_push(out, entry->cat, entry->amt);
        }
    }
    qsort(out->rows, (size_t)out->count, sizeof(Row), compare_rows);
}

void srch_util_rows(Registry *reg, RowList *out)
{
    for (int index = 0; index < reg->budget_count; index++) {
        Budget *budget = &reg->budgets[index];
        row_push(out, budget->cat,
                 dom_util_bp(reg_category_spend(reg, budget->cat), budget->limit));
    }
    qsort(out->rows, (size_t)out->count, sizeof(Row), compare_rows);
}

void srch_funded_rows(Registry *reg, RowList *out)
{
    for (int index = 0; index < reg->goal_count; index++) {
        Goal *goal = &reg->goals[index];
        row_push(out, goal->id, goal->funded);
    }
    qsort(out->rows, (size_t)out->count, sizeof(Row), compare_rows);
}

void srch_top_k(RowList *list, int requested)
{
    if (requested < list->count) {
        list->count = requested;
    }
}
