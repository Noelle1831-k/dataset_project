#include "common.h"

#include <string.h>

typedef struct {
    char key[LEX_TOKEN_CAPACITY];
    char value[LEX_TOKEN_CAPACITY];
} Pair;

static void print_error(StatusCode status) {
    printf("ERR %s\n", ops_code_name(status));
}

static StatusCode parse_pairs(const LexLine *line, Pair *pairs, int *pair_count) {
    int count = 0;
    for (int index = 1; index < line->count; index += 1) {
        char key[LEX_TOKEN_CAPACITY];
        char value[LEX_TOKEN_CAPACITY];
        if (!lex_pair(line->tokens[index], key, sizeof(key),
                      value, sizeof(value))) {
            return ST_SYNTAX;
        }
        for (int prior = 0; prior < count; prior += 1) {
            if (strcmp(pairs[prior].key, key) == 0) {
                return ST_BAD_ARG;
            }
        }
        memcpy(pairs[count].key, key, strlen(key) + 1);
        memcpy(pairs[count].value, value, strlen(value) + 1);
        count += 1;
    }
    *pair_count = count;
    return ST_OK;
}

static const char *pair_value(const Pair *pairs, int count, const char *key) {
    for (int index = 0; index < count; index += 1) {
        if (strcmp(pairs[index].key, key) == 0) {
            return pairs[index].value;
        }
    }
    return NULL;
}

static bool exact_keys(const Pair *pairs, int count,
                       const char *const *keys, size_t key_count) {
    if ((size_t)count != key_count) {
        return false;
    }
    for (size_t index = 0; index < key_count; index += 1) {
        if (pair_value(pairs, count, keys[index]) == NULL) {
            return false;
        }
    }
    return true;
}

static bool allowed_keys(const Pair *pairs, int count,
                         const char *const *keys, size_t key_count) {
    for (int index = 0; index < count; index += 1) {
        bool known = false;
        for (size_t key_index = 0; key_index < key_count; key_index += 1) {
            if (strcmp(pairs[index].key, keys[key_index]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

static StatusCode read_number(const Pair *pairs, int count, const char *key,
                              int64_t *value) {
    const char *raw = pair_value(pairs, count, key);
    int64_t parsed = 0;
    if (raw == NULL || !lex_int(raw, &parsed)) {
        return ST_BAD_ARG;
    }
    if (parsed < 0 || parsed > FIELD_LIMIT) {
        return ST_RANGE;
    }
    *value = parsed;
    return ST_OK;
}

static bool handle_register(Registry *reg, Journal *journal, const LexLine *line) {
    static const char *const keys[] = {
        "id", "lang", "loc", "comments", "blanks", "deps"
    };
    Pair pairs[LEX_MAX_TOKENS];
    int count = 0;
    const StatusCode parsed = parse_pairs(line, pairs, &count);
    if (parsed != ST_OK) {
        print_error(parsed);
        return false;
    }
    if (!exact_keys(pairs, count, keys, sizeof(keys) / sizeof(keys[0]))) {
        print_error(ST_BAD_ARG);
        return false;
    }
    const char *raw_id = pair_value(pairs, count, "id");
    const char *raw_lang = pair_value(pairs, count, "lang");
    char normalized[LANG_CAPACITY];
    if (!lex_valid_id(raw_id) ||
        !dom_lang(raw_lang, normalized, sizeof(normalized))) {
        print_error(ST_BAD_ARG);
        return false;
    }
    int64_t loc = 0;
    int64_t comments = 0;
    int64_t blanks = 0;
    int64_t deps = 0;
    StatusCode status = read_number(pairs, count, "loc", &loc);
    if (status == ST_OK) status = read_number(pairs, count, "comments", &comments);
    if (status == ST_OK) status = read_number(pairs, count, "blanks", &blanks);
    if (status == ST_OK) status = read_number(pairs, count, "deps", &deps);
    if (status != ST_OK) {
        print_error(status);
        return false;
    }
    Module module;
    Module stored;
    if (!dom_make_module(raw_id, normalized, loc, comments, blanks, deps, &module)) {
        print_error(ST_BAD_ARG);
        return false;
    }
    status = ops_register(reg, journal, &module, &stored);
    if (status != ST_OK) {
        print_error(status);
        return false;
    }
    printf("OK REGISTER id=%s total=%" PRId64 " status=%s density=%" PRId64 "\n",
           stored.id, dom_total(&stored), dom_size_name(dom_size(stored.loc)),
           dom_density(&stored));
    return false;
}

static bool handle_update(Registry *reg, Journal *journal, const LexLine *line) {
    static const char *const keys[] = {"id", "field", "value"};
    Pair pairs[LEX_MAX_TOKENS];
    int count = 0;
    const StatusCode parsed = parse_pairs(line, pairs, &count);
    if (parsed != ST_OK) {
        print_error(parsed);
        return false;
    }
    if (!exact_keys(pairs, count, keys, sizeof(keys) / sizeof(keys[0]))) {
        print_error(ST_BAD_ARG);
        return false;
    }
    const char *id = pair_value(pairs, count, "id");
    const char *field = pair_value(pairs, count, "field");
    if (!lex_valid_id(id) ||
        (strcmp(field, "loc") != 0 && strcmp(field, "comments") != 0 &&
         strcmp(field, "blanks") != 0 && strcmp(field, "deps") != 0)) {
        print_error(ST_BAD_ARG);
        return false;
    }
    int64_t value = 0;
    const StatusCode number = read_number(pairs, count, "value", &value);
    if (number != ST_OK) {
        print_error(number);
        return false;
    }
    Module updated;
    const StatusCode status = ops_update(reg, journal, id, field, value, &updated);
    if (status != ST_OK) {
        print_error(status);
        return false;
    }
    printf("OK UPDATE id=%s field=%s value=%" PRId64 " status=%s\n",
           id, field, value, dom_size_name(dom_size(updated.loc)));
    return false;
}

static bool handle_remove(Registry *reg, Journal *journal, const LexLine *line) {
    static const char *const keys[] = {"id"};
    Pair pairs[LEX_MAX_TOKENS];
    int count = 0;
    const StatusCode parsed = parse_pairs(line, pairs, &count);
    if (parsed != ST_OK) {
        print_error(parsed);
        return false;
    }
    if (!exact_keys(pairs, count, keys, sizeof(keys) / sizeof(keys[0])) ||
        !lex_valid_id(pair_value(pairs, count, "id"))) {
        print_error(ST_BAD_ARG);
        return false;
    }
    size_t remaining = 0;
    const StatusCode status =
        ops_remove(reg, journal, pair_value(pairs, count, "id"), &remaining);
    if (status != ST_OK) {
        print_error(status);
        return false;
    }
    printf("OK REMOVE id=%s remaining=%" PRId64 "\n",
           pair_value(pairs, count, "id"), (int64_t)remaining);
    return false;
}

static bool handle_rollback(Registry *reg, Journal *journal, const LexLine *line) {
    static const char *const keys[] = {"steps"};
    Pair pairs[LEX_MAX_TOKENS];
    int count = 0;
    const StatusCode parsed = parse_pairs(line, pairs, &count);
    if (parsed != ST_OK) {
        print_error(parsed);
        return false;
    }
    if (!exact_keys(pairs, count, keys, sizeof(keys) / sizeof(keys[0]))) {
        print_error(ST_BAD_ARG);
        return false;
    }
    int64_t steps = 0;
    if (!lex_int(pair_value(pairs, count, "steps"), &steps)) {
        print_error(ST_BAD_ARG);
        return false;
    }
    if (steps < 1 || steps > 1000) {
        print_error(ST_RANGE);
        return false;
    }
    size_t applied = 0;
    size_t remaining = 0;
    const StatusCode status =
        ops_rollback(reg, journal, (size_t)steps, &applied, &remaining);
    if (status != ST_OK) {
        print_error(status);
        return false;
    }
    printf("OK ROLLBACK applied=%" PRId64 " journal=%" PRId64 "\n",
           (int64_t)applied, (int64_t)remaining);
    return false;
}

static bool handle_filter(Registry *reg, const LexLine *line) {
    static const char *const keys[] = {
        "lang", "min_loc", "max_loc", "sort", "order", "limit"
    };
    Pair pairs[LEX_MAX_TOKENS];
    int count = 0;
    const StatusCode parsed = parse_pairs(line, pairs, &count);
    if (parsed != ST_OK) {
        print_error(parsed);
        return false;
    }
    if (!allowed_keys(pairs, count, keys, sizeof(keys) / sizeof(keys[0]))) {
        print_error(ST_BAD_ARG);
        return false;
    }
    Query query;
    memset(&query, 0, sizeof(query));
    strcpy(query.lang, "ANY");
    query.min_loc = 0;
    query.max_loc = FIELD_LIMIT;
    query.limit = 5;
    query.sort = SORT_LOC;
    query.descending = true;
    const char *raw_lang = pair_value(pairs, count, "lang");
    if (raw_lang != NULL) {
        char upper[LANG_CAPACITY];
        const size_t length = strlen(raw_lang);
        if (length >= LANG_CAPACITY) {
            print_error(ST_BAD_ARG);
            return false;
        }
        for (size_t index = 0; index < length; index += 1) {
            upper[index] = (char)toupper((unsigned char)raw_lang[index]);
        }
        upper[length] = '\0';
        if (strcmp(upper, "ANY") == 0) {
            strcpy(query.lang, "ANY");
        } else if (!dom_lang(upper, query.lang, sizeof(query.lang))) {
            print_error(ST_BAD_ARG);
            return false;
        }
    }
    StatusCode status = ST_OK;
    if (pair_value(pairs, count, "min_loc") != NULL) {
        status = read_number(pairs, count, "min_loc", &query.min_loc);
    }
    if (status == ST_OK && pair_value(pairs, count, "max_loc") != NULL) {
        status = read_number(pairs, count, "max_loc", &query.max_loc);
    }
    if (status == ST_OK && pair_value(pairs, count, "limit") != NULL) {
        status = read_number(pairs, count, "limit", &query.limit);
    }
    if (status != ST_OK) {
        print_error(status);
        return false;
    }
    if (query.min_loc > query.max_loc || query.limit > 50) {
        print_error(ST_RANGE);
        return false;
    }
    const char *raw_sort = pair_value(pairs, count, "sort");
    if (raw_sort != NULL && !srch_parse_sort(raw_sort, &query.sort)) {
        print_error(ST_BAD_ARG);
        return false;
    }
    const char *raw_order = pair_value(pairs, count, "order");
    if (raw_order != NULL && !srch_parse_desc(raw_order, &query.descending)) {
        print_error(ST_BAD_ARG);
        return false;
    }
    Module shown[MODULE_CAPACITY];
    size_t shown_count = 0;
    const size_t matched =
        srch_select(reg, &query, shown, MODULE_CAPACITY, &shown_count);
    printf("RESULT count=%" PRId64 " shown=%" PRId64 "\n",
           (int64_t)matched, (int64_t)shown_count);
    for (size_t index = 0; index < shown_count; index += 1) {
        met_print_row(&shown[index]);
    }
    return false;
}

static bool handle_report(Registry *reg, const LexLine *line) {
    if (line->count != 1) {
        print_error(ST_BAD_ARG);
        return false;
    }
    met_print_report(reg);
    return false;
}

static bool route(Registry *reg, Journal *journal, const LexLine *line) {
    char command[LEX_TOKEN_CAPACITY];
    const size_t length = strlen(line->tokens[0]);
    if (length >= sizeof(command)) {
        print_error(ST_SYNTAX);
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        command[index] = (char)toupper((unsigned char)line->tokens[0][index]);
    }
    command[length] = '\0';
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (line->count != 1) {
            print_error(ST_BAD_ARG);
            return false;
        }
        return true;
    }
    if (strcmp(command, "REGISTER") == 0) return handle_register(reg, journal, line);
    if (strcmp(command, "UPDATE") == 0) return handle_update(reg, journal, line);
    if (strcmp(command, "REMOVE") == 0) return handle_remove(reg, journal, line);
    if (strcmp(command, "ROLLBACK") == 0) return handle_rollback(reg, journal, line);
    if (strcmp(command, "FILTER") == 0) return handle_filter(reg, line);
    if (strcmp(command, "REPORT") == 0) return handle_report(reg, line);
    print_error(ST_COMMAND);
    return false;
}

int main(void) {
    static Registry registry;
    static Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char input[4096];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        LexLine line;
        if (!lex_split(input, &line)) {
            print_error(ST_SYNTAX);
            continue;
        }
        if (line.count == 0) {
            continue;
        }
        if (route(&registry, &journal, &line)) {
            break;
        }
    }
    return 0;
}
