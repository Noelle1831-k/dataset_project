#include "common.h"
static int srch_order = 0;
static int key_index(const char *token, const char *const keys[], int count) {
    const char *equals = strchr(token, '=');
    if (equals == NULL || equals == token) return -2;
    size_t length = (size_t)(equals - token);
    for (int i = 0; i < count; ++i) {
        if (strlen(keys[i]) == length && strncmp(token, keys[i], length) == 0) return i;
    }
    return -1;
}
static int filter_fields(const TokenVec *tokens, unsigned *present) {
    static const char *const keys[] = {"mode", "max_minutes", "max_fare", "max_transfers", "sort"};
    *present = 0;
    for (int i = 1; i < tokens->count; ++i) {
        int index = key_index(tokens->items[i], keys, 5);
        if (index == -2) return ST_SYNTAX;
        if (index < 0) return ST_BAD_ARG;
        unsigned bit = 1u << (unsigned)index;
        if ((*present & bit) != 0) return ST_BAD_ARG;
        *present |= bit;
    }
    return (*present & 15u) == 15u ? ST_OK : ST_BAD_ARG;
}
static int parse_value(const char *value, int low, int high, int *target) {
    if (value == NULL || *value == '\0') return ST_BAD_ARG;
    int64_t parsed = 0;
    int status = lex_int(value, low, high, &parsed);
    if (status != ST_OK) return status;
    *target = (int)parsed;
    return ST_OK;
}
static int parse_mode_field(const TokenVec *tokens, char *mode) {
    const char *value = lex_value(tokens, "mode");
    if (value == NULL) return ST_BAD_ARG;
    int status = lex_mode(value, mode, 8);
    if (status != ST_OK) return status;
    if (strcmp(mode, "ALL") != 0 && !dom_mode_valid(mode)) return ST_BAD_ARG;
    return ST_OK;
}
static int route_compare(const void *left_ptr, const void *right_ptr) {
    const Route *left = *(const Route *const *)left_ptr;
    const Route *right = *(const Route *const *)right_ptr;
    if (srch_order == 0) {
        int64_t lhs = dom_score(left);
        int64_t rhs = dom_score(right);
        if (lhs != rhs) return lhs > rhs ? -1 : 1;
    }
    if (srch_order == 0 || srch_order == 1) {
        if (left->minutes != right->minutes) return left->minutes < right->minutes ? -1 : 1;
    }
    if (srch_order == 0 || srch_order == 1 || srch_order == 2) {
        if (left->fare != right->fare) return left->fare < right->fare ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}
static int collect_hits(Registry *registry, const char *mode, int minutes, int fare,
                        int transfers, const Route **hits) {
    int count = 0;
    for (int i = 0; i < registry->count; ++i) {
        const Route *route = &registry->items[i];
        if ((strcmp(mode, "ALL") == 0 || strcmp(route->mode, mode) == 0)
            && route->minutes <= minutes && route->fare <= fare
            && route->transfers <= transfers) hits[count++] = route;
    }
    return count;
}
int srch_filter(Registry *registry, const TokenVec *tokens, char *out) {
    unsigned present = 0;
    int status = filter_fields(tokens, &present);
    if (status != ST_OK) return status;
    char mode[8];
    status = parse_mode_field(tokens, mode);
    if (status != ST_OK) return status;
    int minutes = 0, fare = 0, transfers = 0;
    status = parse_value(lex_value(tokens, "max_minutes"), 1, 1440, &minutes);
    if (status != ST_OK) return status;
    status = parse_value(lex_value(tokens, "max_fare"), 0, 100000, &fare);
    if (status != ST_OK) return status;
    status = parse_value(lex_value(tokens, "max_transfers"), 0, 10, &transfers);
    if (status != ST_OK) return status;
    const char *sort = lex_value(tokens, "sort");
    if (sort == NULL) sort = "score";
    else if (*sort == '\0') return ST_BAD_ARG;
    if (strcmp(sort, "score") == 0) srch_order = 0;
    else if (strcmp(sort, "time") == 0) srch_order = 1;
    else if (strcmp(sort, "fare") == 0) srch_order = 2;
    else if (strcmp(sort, "id") == 0) srch_order = 3;
    else return ST_BAD_ARG;
    const Route *hits[MAX_ROUTES];
    int count = collect_hits(registry, mode, minutes, fare, transfers, hits);
    qsort(hits, (size_t)count, sizeof(hits[0]), route_compare);
    int used = snprintf(out, OUT_SIZE, "FILTER count=%d ids=", count);
    if (count == 0) snprintf(out + used, OUT_SIZE - (size_t)used, "-");
    for (int i = 0; i < count; ++i) {
        if (i != 0) out[used++] = ',';
        used += snprintf(out + used, OUT_SIZE - (size_t)used, "%s", hits[i]->id);
    }
    return ST_OK;
}
int srch_rank(Registry *registry, const TokenVec *tokens, char *out) {
    unsigned present = 0;
    for (int i = 1; i < tokens->count; ++i) {
        static const char *const keys[] = {"mode", "k"};
        int index = key_index(tokens->items[i], keys, 2);
        if (index == -2) return ST_SYNTAX;
        if (index < 0) return ST_BAD_ARG;
        unsigned bit = 1u << (unsigned)index;
        if ((present & bit) != 0) return ST_BAD_ARG;
        present |= bit;
    }
    if (present != 3u) return ST_BAD_ARG;
    char mode[8];
    int status = parse_mode_field(tokens, mode);
    if (status != ST_OK) return status;
    int limit = 0;
    status = parse_value(lex_value(tokens, "k"), 1, 50, &limit);
    if (status != ST_OK) return status;
    const Route *hits[MAX_ROUTES];
    int count = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(mode, "ALL") == 0 || strcmp(registry->items[i].mode, mode) == 0) {
            hits[count++] = &registry->items[i];
        }
    }
    if (count == 0) return ST_EMPTY;
    srch_order = 0;
    qsort(hits, (size_t)count, sizeof(hits[0]), route_compare);
    int chosen = count < limit ? count : limit;
    int used = snprintf(out, OUT_SIZE, "RANK count=%d ids=", chosen);
    for (int i = 0; i < chosen; ++i) {
        if (i != 0) out[used++] = ',';
        used += snprintf(out + used, OUT_SIZE - (size_t)used,
                         "%s:%" PRId64, hits[i]->id, dom_score(hits[i]));
    }
    return ST_OK;
}
