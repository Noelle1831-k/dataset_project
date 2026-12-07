#include "app.h"

#include <ctype.h>

static int compare_ids(const void *left, const void *right) {
    const Hero *a = *(const Hero *const *)left;
    const Hero *b = *(const Hero *const *)right;
    return strcmp(a->id, b->id);
}

void report_hero(Store *store, char **tokens, int count,
                 char *output, size_t capacity) {
    if (count != 3 || !valid_token(tokens[2])) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    Hero *hero = store_get(store, tokens[2]);
    if (hero == NULL) {
        appendf(output, capacity, "ERR NO_HERO");
        return;
    }
    appendf(output, capacity,
            "HERO %s %s %lld %lld %lld %lld %lld %lld %d",
            hero->id, hero->name, hero->power, hero->energy, hero->wins,
            hero->losses, hero->score, hero->streak, hero->active);
}

void report_range(Store *store, char **tokens, int count,
                  char *output, size_t capacity) {
    if (count != 4) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    ParseResult low = parse_bounded(tokens[2], 0, 9999);
    if (!result_ok(low)) {
        appendf(output, capacity, "ERR %s", low.code);
        return;
    }
    ParseResult high = parse_bounded(tokens[3], 0, 9999);
    if (!result_ok(high)) {
        appendf(output, capacity, "ERR %s", high.code);
        return;
    }
    if (low.value > high.value) {
        appendf(output, capacity, "ERR RANGE");
        return;
    }
    Hero *active[MAX_HEROES];
    int active_n = store_active(store, active, MAX_HEROES);
    Hero *matches[MAX_HEROES];
    int match_n = 0;
    for (int i = 0; i < active_n; i += 1) {
        if (active[i]->power >= low.value && active[i]->power <= high.value) {
            matches[match_n] = active[i];
            match_n += 1;
        }
    }
    qsort(matches, (size_t)match_n, sizeof(Hero *), compare_ids);
    appendf(output, capacity, "RANGE %d", match_n);
    for (int i = 0; i < match_n; i += 1) {
        appendf(output, capacity, "\nITEM %s %s %lld %lld",
                matches[i]->id, matches[i]->name, matches[i]->power,
                matches[i]->score);
    }
}

static void lowercase(char *target, const char *source) {
    size_t i = 0;
    for (; source[i] != '\0' && i < MAX_TOKEN; i += 1) {
        target[i] = (char)tolower((unsigned char)source[i]);
    }
    target[i] = '\0';
}

void report_find(Store *store, char **tokens, int count,
                 char *output, size_t capacity) {
    if (count != 3 || !valid_token(tokens[2])) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    char needle[MAX_TOKEN + 1];
    lowercase(needle, tokens[2]);
    Hero *found[MAX_HEROES];
    int found_n = 0;
    for (int i = 0; i < store->count; i += 1) {
        char folded[MAX_TOKEN + 1];
        lowercase(folded, store->heroes[i].name);
        if (strstr(folded, needle) != NULL) {
            found[found_n] = &store->heroes[i];
            found_n += 1;
        }
    }
    qsort(found, (size_t)found_n, sizeof(Hero *), compare_ids);
    appendf(output, capacity, "FIND %d", found_n);
    for (int i = 0; i < found_n; i += 1) {
        appendf(output, capacity, "\nITEM %s %s %lld %lld",
                found[i]->id, found[i]->name, found[i]->power, found[i]->score);
    }
}
