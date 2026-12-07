#include "common.h"
const char *dom_status_text(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EXISTS: return "EXISTS";
        case ST_RANGE: return "RANGE";
        case ST_UNKNOWN: return "UNKNOWN";
        default: return "BAD_ARG";
    }
}
static int token_cmp(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}
bool dom_build_dataset(const char *name, char **raw, int raw_count, Dataset *out) {
    int unique = 0;
    if (!lex_valid_name(name, TOKEN_MAX) || raw_count < 1 || raw_count > MAX_TOKENS) {
        return false;
    }
    for (int index = 0; index < raw_count; index++) {
        if (!lex_valid_name(raw[index], TOKEN_MAX)) {
            return false;
        }
        int duplicate = 0;
        for (int seen = 0; seen < unique; seen++) {
            if (strcmp(out->tokens[seen], raw[index]) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (!duplicate) {
            strcpy(out->tokens[unique], raw[index]);
            unique++;
        }
    }
    if (unique == 0) {
        return false;
    }
    qsort(out->tokens, (size_t)unique, sizeof(out->tokens[0]), token_cmp);
    strcpy(out->name, name);
    out->count = unique;
    return true;
}
i64 dom_intersection(const Dataset *left, const Dataset *right) {
    i64 count = 0;
    for (int right_index = 0; right_index < right->count; right_index++) {
        for (int left_index = 0; left_index < left->count; left_index++) {
            if (strcmp(left->tokens[left_index], right->tokens[right_index]) == 0) {
                count++;
                break;
            }
        }
    }
    return count;
}
void dom_token_csv(const Dataset *dataset, char *out, int capacity) {
    int used = 0;
    out[0] = '\0';
    for (int index = 0; index < dataset->count; index++) {
        int length = (int)strlen(dataset->tokens[index]);
        if (used + length + (index > 0 ? 1 : 0) + 1 > capacity) {
            break;
        }
        if (index > 0) {
            out[used++] = ',';
        }
        strcpy(out + used, dataset->tokens[index]);
        used += length;
    }
    out[used] = '\0';
}
int dom_size(const Dataset *dataset) {
    return dataset->count;
}
