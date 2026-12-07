#include "app.h"

static int values_buffer[MAX_ROWS];
static GroupCount group_buffer[MAX_ROWS];

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int compare_groups(const void *left, const void *right) {
    const GroupCount *a = (const GroupCount *)left;
    const GroupCount *b = (const GroupCount *)right;
    if (a->hits != b->hits) {
        if (a->hits > b->hits) {
            return -1;
        }
        return 1;
    }
    return strcmp(a->name, b->name);
}

long long trunc_div(long long numer, long long denom) {
    if (denom <= 0) {
        return 0;
    }
    bool negative = numer < 0;
    long long magnitude = negative ? -numer : numer;
    long long quotient = magnitude / denom;
    if (negative) {
        return -quotient;
    }
    return quotient;
}

void format_scaled(long long units, char *out, size_t cap) {
    bool negative = units < 0;
    long long magnitude = negative ? -units : units;
    long long whole = magnitude / 100;
    long long fraction = magnitude % 100;
    if (negative) {
        snprintf(out, cap, "-%lld.%02lld", whole, fraction);
    } else {
        snprintf(out, cap, "%lld.%02lld", whole, fraction);
    }
}

void compute_summary(const int *values, int count, Summary *out) {
    memset(out, 0, sizeof(*out));
    if (count <= 0) {
        return;
    }
    int index = 0;
    while (index < count) {
        values_buffer[index] = values[index];
        index += 1;
    }
    qsort(values_buffer, (size_t)count, sizeof(int), compare_ints);
    long long total = 0;
    index = 0;
    while (index < count) {
        total += values_buffer[index];
        index += 1;
    }
    out->count = (long long)count;
    out->sum = total;
    out->minimum = values_buffer[0];
    out->maximum = values_buffer[count - 1];
    out->mean = trunc_div(total * 100, (long long)count);
    if (count % 2 == 1) {
        out->median = (long long)values_buffer[count / 2] * 100;
    } else {
        long long left = values_buffer[count / 2 - 1];
        long long right = values_buffer[count / 2];
        out->median = (left + right) * 50;
    }
    out->range = out->maximum - out->minimum;
    int best = 0;
    long long mode = values_buffer[0];
    index = 0;
    while (index < count) {
        int cursor = index;
        while (cursor < count && values_buffer[cursor] == values_buffer[index]) {
            cursor += 1;
        }
        int hits = cursor - index;
        if (hits > best) {
            best = hits;
            mode = values_buffer[index];
        }
        index = cursor;
    }
    out->mode = mode;
}

void do_summary(Store *store, Tokens *tokens) {
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens->words[1];
    if (!is_ident(name)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Dataset *dataset = store_find(store, name);
    if (dataset == NULL) {
        printf("ERR NO_DS\n");
        return;
    }
    if (dataset->size == 0) {
        printf("ERR NO_DATA\n");
        return;
    }
    int index = 0;
    while (index < dataset->size) {
        values_buffer[index] = dataset->rows[index].value;
        index += 1;
    }
    Summary stats;
    compute_summary(values_buffer, dataset->size, &stats);
    char mean_text[32];
    char median_text[32];
    format_scaled(stats.mean, mean_text, sizeof(mean_text));
    format_scaled(stats.median, median_text, sizeof(median_text));
    printf("OK SUMMARY %s count=%lld sum=%lld min=%lld max=%lld mean=%s "
           "median=%s mode=%lld range=%lld\n",
           name, stats.count, stats.sum, stats.minimum, stats.maximum,
           mean_text, median_text, stats.mode, stats.range);
}

void do_groups(Store *store, Tokens *tokens) {
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens->words[1];
    if (!is_ident(name)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Dataset *dataset = store_find(store, name);
    if (dataset == NULL) {
        printf("ERR NO_DS\n");
        return;
    }
    int total = dataset->size;
    if (total == 0) {
        printf("ERR NO_DATA\n");
        return;
    }
    int distinct = 0;
    int index = 0;
    while (index < dataset->size) {
        const char *group = dataset->rows[index].group;
        int slot = 0;
        bool found = false;
        while (slot < distinct) {
            if (strcmp(group_buffer[slot].name, group) == 0) {
                group_buffer[slot].hits += 1;
                found = true;
                break;
            }
            slot += 1;
        }
        if (!found) {
            copy_str(group_buffer[distinct].name, group,
                     sizeof(group_buffer[distinct].name));
            group_buffer[distinct].hits = 1;
            distinct += 1;
        }
        index += 1;
    }
    qsort(group_buffer, (size_t)distinct, sizeof(GroupCount), compare_groups);
    printf("OK GROUPS %d\n", distinct);
    index = 0;
    while (index < distinct) {
        long long percent = (long long)group_buffer[index].hits * 10000 /
                            (long long)total;
        printf("GROUP %s %d %lld\n", group_buffer[index].name,
               group_buffer[index].hits, percent);
        index += 1;
    }
    printf("END\n");
}
