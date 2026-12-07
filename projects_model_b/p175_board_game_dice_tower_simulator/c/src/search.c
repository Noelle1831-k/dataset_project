#include "common.h"

StatusCode srch_parse_filter(LexLine *line, FilterSpec *spec, char error[8])
{
    static const char *const allowed[] = {"player", "min", "max", "order", "limit"};

    if (!lex_check_keys(line, allowed, 5, error)) {
        return ST_BAD_ARG;
    }
    spec->has_player = false;
    spec->player = 0;
    spec->minimum = 0;
    spec->maximum = 1000000;
    spec->descending = false;
    spec->limit = 100;
    for (int i = 0; i < line->count; i++) {
        if (strcmp(line->keys[i], "order") == 0) {
            if (strcmp(line->values[i], "asc") == 0) {
                spec->descending = false;
            } else if (strcmp(line->values[i], "desc") == 0) {
                spec->descending = true;
            } else {
                strcpy(error, "ARG");
                return ST_BAD_ARG;
            }
            continue;
        }
        int64_t number = 0;
        if (!lex_decode_int(line->values[i], &number)) {
            strcpy(error, "ARG");
            return ST_BAD_ARG;
        }
        if (strcmp(line->keys[i], "player") == 0) {
            spec->has_player = true;
            spec->player = number;
        } else if (strcmp(line->keys[i], "min") == 0) {
            spec->minimum = number;
        } else if (strcmp(line->keys[i], "max") == 0) {
            spec->maximum = number;
        } else {
            spec->limit = number;
        }
    }
    return ST_OK;
}

bool srch_validate(const FilterSpec *spec, int players)
{
    if (spec->has_player && (spec->player < 1 || spec->player > players)) {
        return false;
    }
    if (spec->minimum > spec->maximum) {
        return false;
    }
    return spec->limit >= 1 && spec->limit <= 1000;
}

bool srch_match(const DomRoll *roll, const FilterSpec *spec)
{
    if (spec->has_player && roll->player != spec->player) {
        return false;
    }
    return roll->total >= spec->minimum && roll->total <= spec->maximum;
}

static bool srch_before(const DomRoll *left, const DomRoll *right, bool descending)
{
    if (left->total != right->total) {
        return descending ? left->total > right->total : left->total < right->total;
    }
    return left->seq < right->seq;
}

void srch_sort(DomRoll *rows, size_t count, bool descending)
{
    for (size_t i = 1; i < count; i++) {
        DomRoll key = rows[i];
        size_t j = i;
        while (j > 0 && srch_before(&key, &rows[j - 1], descending)) {
            rows[j] = rows[j - 1];
            j--;
        }
        rows[j] = key;
    }
}

size_t srch_select(const Registry *registry, const FilterSpec *spec, DomRoll *selected,
                   size_t capacity)
{
    size_t count = 0;
    for (size_t i = 0; i < registry->count && count < capacity; i++) {
        if (srch_match(&registry->rolls[i], spec)) {
            selected[count++] = registry->rolls[i];
        }
    }
    srch_sort(selected, count, spec->descending);
    if ((int64_t)count > spec->limit) {
        count = (size_t)spec->limit;
    }
    return count;
}

StatusCode srch_render(const DomRoll *rows, size_t count, Reply *reply)
{
    char text[REPLY_LINE_CAP];
    snprintf(text, sizeof(text), "OK FILTER count=%zu", count);
    rpl_add(reply, text);
    for (size_t i = 0; i < count; i++) {
        char dice[64];
        size_t used = 0;
        dice[0] = '\0';
        for (int d = 0; d < rows[i].dice_count; d++) {
            int written = snprintf(dice + used, sizeof(dice) - used, "%s%d",
                                   d == 0 ? "" : ",", rows[i].dice[d]);
            used += (size_t)written;
        }
        snprintf(text, sizeof(text), "ROW seq=%" PRId64 " player=%d round=%" PRId64
                 " dice=%s total=%" PRId64,
                 rows[i].seq, rows[i].player, rows[i].round, dice, rows[i].total);
        rpl_add(reply, text);
    }
    return ST_OK;
}
