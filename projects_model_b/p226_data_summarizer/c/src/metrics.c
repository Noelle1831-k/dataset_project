#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

static int compare_name(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

Stats met_stats(const Record *records, int count) {
    Stats stats;
    int64_t values[MAX_RECORDS];
    memset(&stats, 0, sizeof(stats));
    if (count <= 0) return stats;
    for (int i = 0; i < count; i += 1) values[i] = records[i].value;
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    stats.count = count;
    stats.min = values[0];
    stats.max = values[count - 1];
    stats.range = stats.max - stats.min;
    for (int i = 0; i < count; i += 1) stats.sum += values[i];
    stats.mean = stats.sum / stats.count;
    if (count % 2 == 1) {
        stats.median = values[count / 2];
    } else {
        stats.median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    int64_t best = 0;
    int run = 0;
    for (int i = 0; i < count; i += 1) {
        run = (i > 0 && values[i] == values[i - 1]) ? run + 1 : 1;
        if (run > best) {
            best = run;
            stats.mode = values[i];
        }
    }
    return stats;
}

static int collect_names(const Record *records, int count, char names[MAX_RECORDS][16]) {
    int found = 0;
    for (int i = 0; i < count; i += 1) {
        int seen = 0;
        for (int k = 0; k < found; k += 1) {
            if (strcmp(names[k], records[i].group) == 0) seen = 1;
        }
        if (!seen) {
            strcpy(names[found], records[i].group);
            found += 1;
        }
    }
    qsort(names, (size_t)found, sizeof(names[0]), compare_name);
    return found;
}

StatusCode met_summary(Registry *reg, const Command *command) {
    const char *keys[] = {"group", "tag"};
    Options options;
    Record records[MAX_RECORDS];
    char groups[MAX_RECORDS][16];
    char tags[MAX_RECORDS][16];
    char wanted_group[16];
    char wanted_tag[16];
    int has_group = 0;
    int has_tag = 0;
    int count = 0;
    StatusCode status = lex_options(command, keys, 2, &options);
    if (status != ST_OK) return status;
    const Option *option = lex_option(&options, "group");
    if (option != NULL) {
        status = dom_require_token(option->val, ST_BAD_GROUP, wanted_group,
                                   sizeof(wanted_group));
        if (status != ST_OK) return status;
        has_group = 1;
    }
    option = lex_option(&options, "tag");
    if (option != NULL) {
        status = dom_require_token(option->val, ST_BAD_TAG, wanted_tag,
                                   sizeof(wanted_tag));
        if (status != ST_OK) return status;
        has_tag = 1;
    }
    for (int i = 0; i < reg->count; i += 1) {
        const Record *record = &reg->items[i];
        if (has_group && strcmp(record->group, wanted_group) != 0) continue;
        if (has_tag && strcmp(record->tag, wanted_tag) != 0) continue;
        records[count++] = *record;
    }
    Stats stats = met_stats(records, count);
    printf("SUMMARY count=%" PRId64 " min=%" PRId64 " max=%" PRId64
           " range=%" PRId64 " mean=%" PRId64 " median=%" PRId64 " mode=%" PRId64 "\n",
           stats.count, stats.min, stats.max, stats.range, stats.mean,
           stats.median, stats.mode);
    int group_count = collect_names(records, count, groups);
    for (int g = 0; g < group_count; g += 1) {
        Record subset[MAX_RECORDS];
        int subset_count = 0;
        for (int i = 0; i < count; i += 1) {
            if (strcmp(records[i].group, groups[g]) == 0) subset[subset_count++] = records[i];
        }
        Stats group_stats = met_stats(subset, subset_count);
        printf("GROUP name=%s count=%" PRId64 " mean=%" PRId64
               " median=%" PRId64 " mode=%" PRId64 "\n", groups[g],
               group_stats.count, group_stats.mean, group_stats.median, group_stats.mode);
    }
    int tag_count = 0;
    for (int i = 0; i < count; i += 1) {
        int seen = 0;
        for (int k = 0; k < tag_count; k += 1) {
            if (strcmp(tags[k], records[i].tag) == 0) seen = 1;
        }
        if (!seen) strcpy(tags[tag_count++], records[i].tag);
    }
    qsort(tags, (size_t)tag_count, sizeof(tags[0]), compare_name);
    for (int t = 0; t < tag_count; t += 1) {
        int64_t frequency = 0;
        for (int i = 0; i < count; i += 1) {
            if (strcmp(records[i].tag, tags[t]) == 0) frequency += 1;
        }
        int64_t share = count > 0 ? frequency * 10000 / count : 0;
        printf("TAG name=%s count=%" PRId64 " share_bp=%" PRId64 "\n",
               tags[t], frequency, share);
    }
    printf("END groups=%d tags=%d\n", group_count, tag_count);
    return ST_OK;
}
