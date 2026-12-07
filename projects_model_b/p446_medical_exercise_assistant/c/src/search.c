#include "common.h"

static bool srch_before(const Exercise *left, const Exercise *right, int mode) {
    if (mode == 1) {
        if (left->level != right->level) return left->level < right->level;
        return strcmp(left->ex_id, right->ex_id) < 0;
    }
    if (mode == 2) {
        if (left->impact != right->impact) return left->impact < right->impact;
        return strcmp(left->ex_id, right->ex_id) < 0;
    }
    return strcmp(left->ex_id, right->ex_id) < 0;
}

void srch_filter(const Registry *reg, const ParsedLine *line) {
    const char *allowed[] = {"condition", "max_level", "max_impact", "sort", "limit"};
    const char *required[] = {"condition"};
    const char *bad = chk_args(line, allowed, 5, required, 1);
    if (bad) { printf("%s\n", bad); return; }
    TextResult condition = lex_text(line, "condition", true);
    IntResult max_level = lex_int(line, "max_level", false, 5, 1, 5);
    IntResult max_impact = lex_int(line, "max_impact", false, 100, 0, 100);
    IntResult limit = lex_int(line, "limit", false, 100, 1, 100);
    TextResult sort = lex_text(line, "sort", false);
    if (!condition.ok || !max_level.ok || !max_impact.ok || !limit.ok || !sort.ok) {
        if (!condition.ok) printf("%s\n", condition.error);
        else if (!max_level.ok) printf("%s\n", max_level.error);
        else if (!max_impact.ok) printf("%s\n", max_impact.error);
        else if (!limit.ok) printf("%s\n", limit.error);
        else printf("%s\n", sort.error);
        return;
    }
    int mode = 0;
    if (sort.present) {
        if (strcmp(sort.value, "level") == 0) mode = 1;
        else if (strcmp(sort.value, "impact") == 0) mode = 2;
        else if (strcmp(sort.value, "id") != 0) { printf("ERR ARG\n"); return; }
    }
    size_t capacity = reg->exercises_len;
    Exercise *rows = capacity ? malloc(capacity * sizeof(Exercise)) : NULL;
    if (capacity && rows == NULL) { printf("ERR STATE\n"); return; }
    size_t count = 0;
    for (size_t index = 0; index < reg->exercises_len; ++index) {
        const Exercise *item = &reg->exercises[index];
        if (strcmp(item->condition, condition.value) != 0) continue;
        if (item->level > max_level.value || item->impact > max_impact.value) continue;
        rows[count++] = *item;
    }
    for (size_t index = 1; index < count; ++index) {
        Exercise held = rows[index];
        size_t slot = index;
        while (slot > 0 && srch_before(&held, &rows[slot - 1], mode)) {
            rows[slot] = rows[slot - 1];
            slot -= 1;
        }
        rows[slot] = held;
    }
    size_t emitted = count;
    if ((int64_t)emitted > limit.value) emitted = (size_t)limit.value;
    for (size_t index = 0; index < emitted; ++index) {
        const Exercise *item = &rows[index];
        printf("EX id=%s name=%s condition=%s level=%" PRId64 " reps=%" PRId64
            " hold=%" PRId64 " impact=%" PRId64 "\n", item->ex_id, item->name,
            item->condition, item->level, item->reps, item->hold, item->impact);
    }
    printf("COUNT %zu\n", emitted);
    free(rows);
}

typedef struct { char patient[33]; Stats stats; } Candidate;

static bool srch_rank_before(const Candidate *left, const Candidate *right) {
    if (left->stats.score != right->stats.score) {
        return left->stats.score > right->stats.score;
    }
    if (left->stats.adherence != right->stats.adherence) {
        return left->stats.adherence > right->stats.adherence;
    }
    return strcmp(left->patient, right->patient) < 0;
}

void srch_leaderboard(const Registry *reg, const ParsedLine *line) {
    const char *allowed[] = {"k", "condition"};
    const char *bad = chk_args(line, allowed, 2, NULL, 0);
    if (bad) { printf("%s\n", bad); return; }
    IntResult k = lex_int(line, "k", false, 5, 1, 20);
    TextResult condition = lex_text(line, "condition", false);
    if (!k.ok || !condition.ok) {
        printf("%s\n", k.ok ? condition.error : k.error);
        return;
    }
    size_t capacity = reg->plans_len;
    Candidate *rows = capacity ? malloc(capacity * sizeof(Candidate)) : NULL;
    if (capacity && rows == NULL) { printf("ERR STATE\n"); return; }
    size_t count = 0;
    for (size_t index = 0; index < reg->plans_len; ++index) {
        const Enrollment *plan = &reg->plans[index];
        const Exercise *exercise = reg_get_exercise(reg, plan->ex_id);
        if (exercise == NULL) continue;
        if (condition.present && strcmp(exercise->condition, condition.value) != 0) continue;
        Stats stats;
        if (!met_summarize(reg, plan->patient, &stats) || !stats.found || stats.empty) continue;
        snprintf(rows[count].patient, sizeof(rows[count].patient), "%s", plan->patient);
        rows[count].stats = stats;
        count += 1;
    }
    for (size_t index = 1; index < count; ++index) {
        Candidate held = rows[index];
        size_t slot = index;
        while (slot > 0 && srch_rank_before(&held, &rows[slot - 1])) {
            rows[slot] = rows[slot - 1];
            slot -= 1;
        }
        rows[slot] = held;
    }
    size_t emitted = count;
    if ((int64_t)emitted > k.value) emitted = (size_t)k.value;
    if (emitted == 0) printf("ERR EMPTY\n");
    for (size_t index = 0; index < emitted; ++index) {
        char out[160];
        met_format_rank(out, sizeof(out), (int64_t)index + 1, rows[index].patient,
            &rows[index].stats);
        printf("%s\n", out);
    }
    free(rows);
}
