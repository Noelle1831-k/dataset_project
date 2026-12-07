#include "common.h"

static const char *const REPORT_KEYS[] = {"bucket"};
static const char *const BUCKET_MODES[] = {"descriptor", "key"};

typedef struct {
    const char *name;
    int64_t scores[TRACK_CAPACITY];
    int count;
} Group;

void lines_init(Lines *lines)
{
    lines->count = 0;
}

void lines_add(Lines *lines, const char *fmt, ...)
{
    if (lines->count >= MAX_LINES) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(lines->items[lines->count], MAX_LINE, fmt, args);
    va_end(args);
    lines->count += 1;
}

int64_t met_mean(const int64_t *values, int count)
{
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) {
        total += values[i];
    }
    if (count == 0) {
        return 0;
    }
    return total / (int64_t)count;
}

static int compare_ints(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

int64_t met_median(const int64_t *values, int count)
{
    if (count == 0) {
        return 0;
    }
    int64_t ordered[TRACK_CAPACITY];
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_ints);
    return ordered[(count - 1) / 2];
}

int64_t met_spread(const int64_t *values, int count)
{
    if (count == 0) {
        return 0;
    }
    int64_t low = values[0];
    int64_t high = values[0];
    for (int i = 1; i < count; i += 1) {
        if (values[i] < low) {
            low = values[i];
        }
        if (values[i] > high) {
            high = values[i];
        }
    }
    return high - low;
}

void met_render_profile(const Profile *profile, char *out, size_t out_size)
{
    snprintf(out, out_size,
             "PROFILE descriptor=%s energy=%" PRId64 " calmness=%" PRId64
             " happiness=%" PRId64 " valence=%" PRId64 " score=%" PRId64,
             dom_descriptor_name(profile->descriptor), profile->energy,
             profile->calmness, profile->happiness, profile->valence, profile->score);
}

void met_report(const Registry *reg, char tokens[][MAX_TOKEN], int count, Lines *lines)
{
    Args args;
    if (lex_pairs(tokens, count, &args) != ST_OK ||
        lex_reject_unknown(&args, REPORT_KEYS, 1)) {
        lines_add(lines, "ERR SYNTAX");
        return;
    }
    char mode[MAX_TOKEN] = {0};
    bool has_mode = lex_find(&args, "bucket") != NULL;
    if (lex_read_token(&args, "bucket", BUCKET_MODES, 2, false, mode, sizeof(mode)) != ST_OK) {
        lines_add(lines, "ERR ARG");
        return;
    }
    const char *chosen = has_mode ? mode : "descriptor";
    Group groups[7];
    int group_count = 0;
    int64_t all_scores[TRACK_CAPACITY];
    int all_count = 0;
    const Track *sorted[TRACK_CAPACITY];
    int total = reg_collect_sorted(reg, sorted, TRACK_CAPACITY);
    for (int i = 0; i < total; i += 1) {
        Profile profile = dom_profile(sorted[i]);
        const char *name = strcmp(chosen, "key") == 0
                               ? KEY_NAMES[0]
                               : dom_descriptor_name(profile.descriptor);
        if (strcmp(chosen, "key") == 0) {
            for (int k = 0; k < 7; k += 1) {
                if (KEY_NAMES[k][0] == sorted[i]->key) {
                    name = KEY_NAMES[k];
                    break;
                }
            }
        }
        int index = -1;
        for (int g = 0; g < group_count; g += 1) {
            if (strcmp(groups[g].name, name) == 0) {
                index = g;
                break;
            }
        }
        if (index < 0) {
            index = group_count;
            groups[index].name = name;
            groups[index].count = 0;
            group_count += 1;
        }
        groups[index].scores[groups[index].count] = profile.score;
        groups[index].count += 1;
        all_scores[all_count] = profile.score;
        all_count += 1;
    }
    bool used[7] = {false};
    for (int emitted = 0; emitted < group_count; emitted += 1) {
        int best = -1;
        for (int g = 0; g < group_count; g += 1) {
            if (!used[g] && (best < 0 || strcmp(groups[g].name, groups[best].name) < 0)) {
                best = g;
            }
        }
        used[best] = true;
        lines_add(lines, "BUCKET %s count=%d mean=%" PRId64, groups[best].name,
                  groups[best].count, met_mean(groups[best].scores, groups[best].count));
    }
    lines_add(lines, "TOTAL %d mean=%" PRId64 " median=%" PRId64, all_count,
              met_mean(all_scores, all_count), met_median(all_scores, all_count));
    lines_add(lines, "OK REPORT buckets=%d", group_count);
}
