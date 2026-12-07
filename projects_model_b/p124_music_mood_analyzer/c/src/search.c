#include "common.h"

static const char *const FILTER_KEYS[] = {"descriptor", "minScore", "maxScore", "key"};
static const char *const LEADERBOARD_KEYS[] = {"top", "metric"};
static const char *const METRIC_NAMES[] = {"score", "energy", "calm"};

typedef struct {
    Track track;
    Profile profile;
    int64_t value;
} Row;

static int compare_rows(const void *left, const void *right)
{
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    if (a->profile.score != b->profile.score) {
        return a->profile.score > b->profile.score ? -1 : 1;
    }
    return strcmp(a->track.id, b->track.id);
}

static int64_t metric_value(const Profile *profile, const char *metric)
{
    if (strcmp(metric, "energy") == 0) {
        return profile->energy;
    }
    if (strcmp(metric, "calm") == 0) {
        return profile->calmness;
    }
    return profile->score;
}

void srch_filter(const Registry *reg, char tokens[][MAX_TOKEN], int count, Lines *lines)
{
    Args args;
    if (lex_pairs(tokens, count, &args) != ST_OK ||
        lex_reject_unknown(&args, FILTER_KEYS, 4)) {
        lines_add(lines, "ERR SYNTAX");
        return;
    }
    char descriptor[MAX_TOKEN] = {0};
    char key_buffer[MAX_TOKEN] = {0};
    bool has_descriptor = lex_find(&args, "descriptor") != NULL;
    bool has_key = lex_find(&args, "key") != NULL;
    int64_t min_score = 0;
    int64_t max_score = 0;
    bool has_min = false;
    bool has_max = false;
    if (lex_read_token(&args, "descriptor", DESCRIPTOR_NAMES, 5, false, descriptor,
                       sizeof(descriptor)) != ST_OK ||
        lex_read_token(&args, "key", KEY_NAMES, 7, false, key_buffer,
                       sizeof(key_buffer)) != ST_OK ||
        lex_read_int(&args, "minScore", 0, 10000, false, &min_score, &has_min) != ST_OK ||
        lex_read_int(&args, "maxScore", 0, 10000, false, &max_score, &has_max) != ST_OK) {
        lines_add(lines, "ERR ARG");
        return;
    }
    int64_t low = has_min ? min_score : 0;
    int64_t high = has_max ? max_score : 10000;
    const Track *sorted[TRACK_CAPACITY];
    int total = reg_collect_sorted(reg, sorted, TRACK_CAPACITY);
    int matched[TRACK_CAPACITY];
    int match_count = 0;
    for (int i = 0; i < total; i += 1) {
        Profile profile = dom_profile(sorted[i]);
        if (has_key && sorted[i]->key != key_buffer[0]) {
            continue;
        }
        if (has_descriptor && strcmp(dom_descriptor_name(profile.descriptor), descriptor) != 0) {
            continue;
        }
        if (profile.score < low || profile.score > high) {
            continue;
        }
        matched[match_count] = i;
        match_count += 1;
    }
    lines_add(lines, "OK FILTER count=%d", match_count);
    for (int i = 0; i < match_count; i += 1) {
        const Track *track = sorted[matched[i]];
        Profile profile = dom_profile(track);
        lines_add(lines, "MATCH %s %s score=%" PRId64, track->id,
                  dom_descriptor_name(profile.descriptor), profile.score);
    }
}

void srch_leaderboard(const Registry *reg, char tokens[][MAX_TOKEN], int count, Lines *lines)
{
    Args args;
    if (lex_pairs(tokens, count, &args) != ST_OK ||
        lex_reject_unknown(&args, LEADERBOARD_KEYS, 2)) {
        lines_add(lines, "ERR SYNTAX");
        return;
    }
    int64_t top = 0;
    bool has_top = false;
    char metric[MAX_TOKEN] = {0};
    bool has_metric = lex_find(&args, "metric") != NULL;
    if (lex_read_int(&args, "top", 1, 32, false, &top, &has_top) != ST_OK ||
        lex_read_token(&args, "metric", METRIC_NAMES, 3, false, metric,
                       sizeof(metric)) != ST_OK) {
        lines_add(lines, "ERR ARG");
        return;
    }
    int64_t limit = has_top ? top : 3;
    const char *chosen = has_metric ? metric : "score";
    const Track *sorted[TRACK_CAPACITY];
    int total = reg_collect_sorted(reg, sorted, TRACK_CAPACITY);
    Row rows[TRACK_CAPACITY];
    for (int i = 0; i < total; i += 1) {
        rows[i].track = *sorted[i];
        rows[i].profile = dom_profile(sorted[i]);
        rows[i].value = metric_value(&rows[i].profile, chosen);
    }
    qsort(rows, (size_t)total, sizeof(Row), compare_rows);
    int returned = total;
    if (limit < (int64_t)returned) {
        returned = (int)limit;
    }
    for (int i = 0; i < returned; i += 1) {
        if (strcmp(chosen, "score") == 0) {
            lines_add(lines, "RANK %d %s score=%" PRId64, i + 1, rows[i].track.id,
                      rows[i].value);
        } else {
            lines_add(lines, "RANK %d %s %s=%" PRId64 " score=%" PRId64, i + 1,
                      rows[i].track.id, chosen, rows[i].value, rows[i].profile.score);
        }
    }
    lines_add(lines, "OK LEADERBOARD returned=%d total=%d", returned, total);
}
