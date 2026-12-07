#include "common.h"
static int same_key(const char *left, const char *right)
{
    return strcmp(left, right) == 0;
}
int srch_parse_options(char **args, int argc, FilterOptions *options)
{
    int i;
    int seen_country = 0, seen_category = 0, seen_min = 0, seen_max = 0;
    int seen_limit = 0, seen_sort = 0, seen_order = 0;
    options->has_country = 0;
    options->has_category = 0;
    options->min_rating = 0;
    options->max_cost = 1000000;
    options->limit = 100;
    strcpy(options->sort, "rating");
    strcpy(options->order, "desc");
    for (i = 0; i < argc; ++i) {
        char *at = strchr(args[i], '=');
        char *key;
        char *value;
        if (at == NULL || at == args[i]) {
            return 0;
        }
        *at = '\0';
        key = args[i];
        value = at + 1;
        if (same_key(key, "country")) {
            if (seen_country++ || !lex_valid_token(value, 24)) return 0;
            options->has_country = 1;
            strncpy(options->country, value, MAX_FIELD - 1);
            options->country[MAX_FIELD - 1] = '\0';
        } else if (same_key(key, "category")) {
            if (seen_category++ || !dom_category_ok(value)) return 0;
            options->has_category = 1;
            strncpy(options->category, value, MAX_CATEGORY - 1);
            options->category[MAX_CATEGORY - 1] = '\0';
        } else if (same_key(key, "min_rating")) {
            if (seen_min++ || !lex_parse_i64(value, 0, 100, &options->min_rating)) return 0;
        } else if (same_key(key, "max_cost")) {
            if (seen_max++ || !lex_parse_i64(value, 0, 1000000, &options->max_cost)) return 0;
        } else if (same_key(key, "limit")) {
            if (seen_limit++ || !lex_parse_i64(value, 1, 100, &options->limit)) return 0;
        } else if (same_key(key, "sort")) {
            if (seen_sort++ || (strcmp(value, "rating") != 0 &&
                strcmp(value, "cost") != 0 && strcmp(value, "id") != 0)) return 0;
            strncpy(options->sort, value, 7);
            options->sort[7] = '\0';
        } else if (same_key(key, "order")) {
            if (seen_order++ || (strcmp(value, "asc") != 0 && strcmp(value, "desc") != 0)) return 0;
            strncpy(options->order, value, 7);
            options->order[7] = '\0';
        } else {
            return 0;
        }
    }
    return 1;
}
static int before(const Site *left, const Site *right, const FilterOptions *options)
{
    int descending = strcmp(options->order, "desc") == 0;
    if (strcmp(options->sort, "rating") == 0 && left->rating != right->rating) {
        return descending ? left->rating > right->rating : left->rating < right->rating;
    }
    if (strcmp(options->sort, "cost") == 0 && left->cost != right->cost) {
        return descending ? left->cost > right->cost : left->cost < right->cost;
    }
    if (strcmp(options->sort, "id") == 0) {
        return descending ? strcmp(left->id, right->id) > 0 : strcmp(left->id, right->id) < 0;
    }
    return strcmp(left->id, right->id) < 0;
}
static int rank_before(const Site *left, const Site *right)
{
    int64_t score_left = dom_score(left);
    int64_t score_right = dom_score(right);
    if (score_left != score_right) return score_left > score_right;
    if (left->rating != right->rating) return left->rating > right->rating;
    return strcmp(left->id, right->id) < 0;
}
void srch_filter(const Registry *registry, const FilterOptions *options)
{
    Site matches[MAX_SITES];
    int count = 0;
    int i, j;
    char line[256];
    for (i = 0; i < registry->count; ++i) {
        Site *site = (Site *)&registry->items[i];
        if (options->has_country && strcmp(site->country, options->country) != 0) continue;
        if (options->has_category && strcmp(site->category, options->category) != 0) continue;
        if (site->rating < options->min_rating || site->cost > options->max_cost) continue;
        matches[count++] = *site;
    }
    for (i = 1; i < count; ++i) {
        Site key = matches[i];
        j = i - 1;
        while (j >= 0 && before(&key, &matches[j], options)) {
            matches[j + 1] = matches[j];
            j--;
        }
        matches[j + 1] = key;
    }
    if (count > options->limit) count = (int)options->limit;
    printf("RESULT %d\n", count);
    for (i = 0; i < count; ++i) {
        dom_site_line(&matches[i], line, sizeof(line));
        printf("%s\n", line);
    }
}
void srch_leaderboard(const Registry *registry, int64_t count)
{
    Site ranked[MAX_SITES];
    int total = registry->count;
    int i, j;
    char line[256];
    for (i = 0; i < total; ++i) ranked[i] = registry->items[i];
    for (i = 1; i < total; ++i) {
        Site key = ranked[i];
        j = i - 1;
        while (j >= 0 && rank_before(&key, &ranked[j])) {
            ranked[j + 1] = ranked[j];
            j--;
        }
        ranked[j + 1] = key;
    }
    if (total > count) total = (int)count;
    printf("LEADERBOARD %d\n", total);
    for (i = 0; i < total; ++i) {
        dom_site_line(&ranked[i], line, sizeof(line));
        printf("%d %s %" PRId64 "\n", i + 1, ranked[i].id, dom_score(&ranked[i]));
    }
}
