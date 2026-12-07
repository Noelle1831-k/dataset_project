#include "common.h"

static int cmp_sightings(const Sighting *left, const Sighting *right,
                         const char *sort_key, const char *order) {
    int primary = 0;
    if (strcmp(sort_key, "species") == 0) {
        int lexical = strcmp(left->species, right->species);
        if (lexical != 0) primary = lexical < 0 ? -1 : 1;
    } else {
        int64_t a = left->id;
        int64_t b = right->id;
        if (strcmp(sort_key, "value") == 0) {
            a = dom_value(left);
            b = dom_value(right);
        } else if (strcmp(sort_key, "count") == 0) {
            a = left->count;
            b = right->count;
        }
        if (a != b) primary = a < b ? -1 : 1;
    }
    if (primary != 0) return strcmp(order, "desc") == 0 ? -primary : primary;
    if (left->id != right->id) return left->id < right->id ? -1 : 1;
    return 0;
}

int srch_select(const Sighting *items, int count, const SearchCriteria *criteria,
                Sighting *out) {
    int selected = 0;
    for (int index = 0; index < count; ++index) {
        const Sighting *item = &items[index];
        if (criteria->has_species && strcmp(item->species, criteria->species) != 0) continue;
        if (criteria->has_zone && strcmp(item->zone, criteria->zone) != 0) continue;
        if (item->count < criteria->min_count || dom_value(item) < criteria->min_value) {
            continue;
        }
        out[selected++] = *item;
    }
    for (int position = 1; position < selected; ++position) {
        Sighting current = out[position];
        int scan = position - 1;
        while (scan >= 0 &&
               cmp_sightings(&out[scan], &current, criteria->sort_key, criteria->order) > 0) {
            out[scan + 1] = out[scan];
            --scan;
        }
        out[scan + 1] = current;
    }
    if (criteria->has_limit && selected > criteria->limit) {
        selected = (int)criteria->limit;
    }
    return selected;
}
