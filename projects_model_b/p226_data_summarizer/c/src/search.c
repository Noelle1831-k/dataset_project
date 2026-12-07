#include "common.h"

typedef struct {
    int has_group;
    char group[16];
    int has_tag;
    char tag[16];
    int64_t low;
    int64_t high;
    char field[8];
    int limit;
} FilterSpec;

typedef struct {
    char name[16];
    Stats stats;
} GroupRank;

static int compare_rows(const Record *left, const Record *right, const char *field) {
    int cmp = 0;
    if (strcmp(field, "value") == 0) {
        if (left->value < right->value) cmp = -1;
        else if (left->value > right->value) cmp = 1;
    } else if (strcmp(field, "group") == 0) {
        cmp = strcmp(left->group, right->group);
    } else if (strcmp(field, "tag") == 0) {
        cmp = strcmp(left->tag, right->tag);
    }
    if (cmp == 0) {
        if (left->id < right->id) cmp = -1;
        else if (left->id > right->id) cmp = 1;
    }
    return cmp;
}

static void sort_rows(Record *rows, int count, const char *field) {
    for (int i = 1; i < count; i += 1) {
        Record key = rows[i];
        int j = i - 1;
        while (j >= 0 && compare_rows(&rows[j], &key, field) > 0) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

static StatusCode parse_filter(const Command *command, FilterSpec *spec) {
    const char *keys[] = {"group", "tag", "min", "max", "sort", "limit"};
    Options options;
    StatusCode status = lex_options(command, keys, 6, &options);
    if (status != ST_OK) return status;
    memset(spec, 0, sizeof(*spec));
    spec->low = 0;
    spec->high = 1000000;
    strcpy(spec->field, "id");
    spec->limit = 300;
    const Option *option = lex_option(&options, "group");
    if (option != NULL) {
        status = dom_require_token(option->val, ST_BAD_GROUP, spec->group,
                                   sizeof(spec->group));
        if (status != ST_OK) return status;
        spec->has_group = 1;
    }
    option = lex_option(&options, "tag");
    if (option != NULL) {
        status = dom_require_token(option->val, ST_BAD_TAG, spec->tag,
                                   sizeof(spec->tag));
        if (status != ST_OK) return status;
        spec->has_tag = 1;
    }
    option = lex_option(&options, "min");
    if (option != NULL) {
        status = lex_parse_i64(option->val, 0, 1000000, ST_BAD_ARG, &spec->low);
        if (status != ST_OK) return status;
    }
    option = lex_option(&options, "max");
    if (option != NULL) {
        status = lex_parse_i64(option->val, 0, 1000000, ST_BAD_ARG, &spec->high);
        if (status != ST_OK) return status;
    }
    if (spec->low > spec->high) return ST_BAD_ARG;
    option = lex_option(&options, "sort");
    if (option != NULL) {
        if (strcmp(option->val, "id") != 0 && strcmp(option->val, "value") != 0 &&
            strcmp(option->val, "group") != 0 && strcmp(option->val, "tag") != 0) {
            return ST_BAD_ARG;
        }
        strcpy(spec->field, option->val);
    }
    option = lex_option(&options, "limit");
    if (option != NULL) {
        int64_t parsed;
        status = lex_parse_i64(option->val, 0, 300, ST_BAD_ARG, &parsed);
        if (status != ST_OK) return status;
        spec->limit = (int)parsed;
    }
    return ST_OK;
}

StatusCode srch_filter(Registry *reg, const Command *command) {
    FilterSpec spec;
    Record matched[MAX_RECORDS];
    int count = 0;
    StatusCode status = parse_filter(command, &spec);
    if (status != ST_OK) return status;
    for (int i = 0; i < reg->count; i += 1) {
        const Record *record = &reg->items[i];
        if (spec.has_group && strcmp(record->group, spec.group) != 0) continue;
        if (spec.has_tag && strcmp(record->tag, spec.tag) != 0) continue;
        if (record->value < spec.low || record->value > spec.high) continue;
        matched[count++] = *record;
    }
    sort_rows(matched, count, spec.field);
    int shown = count < spec.limit ? count : spec.limit;
    printf("FILTER matched=%d shown=%d\n", count, shown);
    for (int i = 0; i < shown; i += 1) {
        printf("ROW id=%" PRId64 " group=%s value=%" PRId64 " tag=%s\n",
               matched[i].id, matched[i].group, matched[i].value, matched[i].tag);
    }
    printf("END\n");
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *reg, const Command *command) {
    const char *keys[] = {"k", "min_count"};
    Options options;
    StatusCode status = lex_options(command, keys, 2, &options);
    if (status != ST_OK) return status;
    int64_t k = 5;
    int64_t minimum = 1;
    const Option *option = lex_option(&options, "k");
    if (option != NULL) {
        status = lex_parse_i64(option->val, 1, 100, ST_BAD_ARG, &k);
        if (status != ST_OK) return status;
    }
    option = lex_option(&options, "min_count");
    if (option != NULL) {
        status = lex_parse_i64(option->val, 0, 100, ST_BAD_ARG, &minimum);
        if (status != ST_OK) return status;
    }
    GroupRank ranks[MAX_RECORDS];
    int rank_count = 0;
    for (int i = 0; i < reg->count; i += 1) {
        const Record *record = &reg->items[i];
        int found = -1;
        for (int r = 0; r < rank_count; r += 1) {
            if (strcmp(ranks[r].name, record->group) == 0) {
                found = r;
                break;
            }
        }
        if (found >= 0) continue;
        Record subset[MAX_RECORDS];
        int subset_count = 0;
        for (int j = 0; j < reg->count; j += 1) {
            if (strcmp(reg->items[j].group, record->group) == 0) {
                subset[subset_count++] = reg->items[j];
            }
        }
        if (subset_count >= minimum) {
            strcpy(ranks[rank_count].name, record->group);
            ranks[rank_count].stats = met_stats(subset, subset_count);
            rank_count += 1;
        }
    }
    for (int i = 1; i < rank_count; i += 1) {
        GroupRank key = ranks[i];
        int j = i - 1;
        while (j >= 0 && (ranks[j].stats.mean < key.stats.mean ||
               (ranks[j].stats.mean == key.stats.mean &&
                strcmp(ranks[j].name, key.name) > 0))) {
            ranks[j + 1] = ranks[j];
            j -= 1;
        }
        ranks[j + 1] = key;
    }
    int shown = rank_count < (int)k ? rank_count : (int)k;
    printf("LEADERBOARD groups=%d\n", shown);
    for (int i = 0; i < shown; i += 1) {
        printf("RANK pos=%d group=%s count=%" PRId64 " mean=%" PRId64
               " median=%" PRId64 "\n", i + 1, ranks[i].name, ranks[i].stats.count,
               ranks[i].stats.mean, ranks[i].stats.median);
    }
    printf("END\n");
    return ST_OK;
}
