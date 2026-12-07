#include "common.h"

static int sort_skill_index = -1;

static int compare_members(const void *left, const void *right) {
    const Member *a = (const Member *)left;
    const Member *b = (const Member *)right;
    int64_t left_score = a->skills[sort_skill_index];
    int64_t right_score = b->skills[sort_skill_index];
    if (left_score != right_score) return left_score > right_score ? -1 : 1;
    return strcmp(a->id, b->id);
}

static void sort_by_skill(Member *members, int count, const char *skill) {
    sort_skill_index = dom_skill_index(skill);
    qsort(members, (size_t)count, sizeof(Member), compare_members);
}

void srch_format_filter(const char *skill, const Registry *registry, int64_t low, int64_t high, Result *result) {
    int index = dom_skill_index(skill);
    Member selected[REG_CAP];
    int selected_count = 0;
    for (int position = 0; position < registry->count; ++position) {
        int64_t score = registry->items[position].skills[index];
        if (score >= low && score <= high) selected[selected_count++] = registry->items[position];
    }
    sort_by_skill(selected, selected_count, skill);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "FILTER skill=%s count=%d", skill, selected_count);
    res_push(result, line);
    for (int position = 0; position < selected_count; ++position) {
        snprintf(line, sizeof(line), "MEMBER id=%s score=%" PRId64,
                 selected[position].id, selected[position].skills[index]);
        res_push(result, line);
    }
}

void srch_format_leaderboard(const char *skill, const Registry *registry, int64_t limit, Result *result) {
    Member ordered[REG_CAP];
    int count = registry->count;
    memcpy(ordered, registry->items, sizeof(Member) * (size_t)count);
    sort_by_skill(ordered, count, skill);
    int entries = limit < count ? (int)limit : count;
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "LEADERBOARD skill=%s entries=%d", skill, entries);
    res_push(result, line);
    for (int position = 0; position < entries; ++position) {
        snprintf(line, sizeof(line), "RANK pos=%d id=%s score=%" PRId64,
                 position + 1, ordered[position].id, ordered[position].skills[sort_skill_index]);
        res_push(result, line);
    }
}
