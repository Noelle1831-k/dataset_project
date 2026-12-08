#include "common.h"

static int compare_ident(const void *left, const void *right)
{
    const Animal *a = (const Animal *)left;
    const Animal *b = (const Animal *)right;
    return strcmp(a->ident, b->ident);
}

static int compare_rank(const void *left, const void *right)
{
    const Animal *a = (const Animal *)left;
    const Animal *b = (const Animal *)right;
    int64_t delta = dom_score(b) - dom_score(a);
    if (delta != 0) {
        return delta < 0 ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

bool srch_matches(const Animal *animal, const FilterArgs *filter)
{
    if (filter->has_species && strcmp(animal->species, filter->species) != 0) {
        return false;
    }
    if (filter->has_habitat && strcmp(animal->habitat, filter->habitat) != 0) {
        return false;
    }
    if (filter->has_status && strcmp(animal->status == STATUS_ACTIVE
                                             ? "active" : "released",
                                     filter->status) != 0) {
        return false;
    }
    if (filter->has_min_wellness && animal->wellness < filter->min_wellness) {
        return false;
    }
    return true;
}

int srch_filter(const Registry *registry, const FilterArgs *filter, Animal *out, int max)
{
    int index;
    int count = 0;
    for (index = 0; index < registry->count; index++) {
        if (srch_matches(&registry->animals[index], filter) && count < max) {
            out[count] = registry->animals[index];
            count += 1;
        }
    }
    qsort(out, (size_t)count, sizeof(Animal), compare_ident);
    return count;
}

int srch_rank(const Registry *registry, int top, Animal *out, int max)
{
    int index;
    int count = 0;
    for (index = 0; index < registry->count && count < max; index++) {
        out[count] = registry->animals[index];
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(Animal), compare_rank);
    if (top >= 0 && top < count) {
        count = top;
    }
    return count;
}

void srch_build_filter(const Args *args, FilterArgs *filter)
{
    memset(filter, 0, sizeof(*filter));
    if (lex_args_has(args, "species")) {
        filter->has_species = 1;
        strcpy(filter->species, lex_args_get(args, "species"));
    }
    if (lex_args_has(args, "habitat")) {
        filter->has_habitat = 1;
        strcpy(filter->habitat, lex_args_get(args, "habitat"));
    }
    if (lex_args_has(args, "status")) {
        filter->has_status = 1;
        strcpy(filter->status, lex_args_get(args, "status"));
    }
    if (lex_args_has(args, "min_wellness")) {
        filter->has_min_wellness = 1;
        filter->min_wellness = strtoll(lex_args_get(args, "min_wellness"), NULL, 10);
    }
}
