#include "common.h"

static int64_t project_total(const DomProject *project)
{
    DomEstimate estimate = dom_estimate(project);
    return estimate.total;
}

static bool matches(const DomProject *project, const LexFields *filters)
{
    int64_t total = project_total(project);
    const char *status = lex_get(filters, "status");
    if (status != NULL && strcmp(status, dom_status_for(total)) != 0) {
        return false;
    }
    const char *minimum = lex_get(filters, "min_total");
    if (minimum != NULL && total < strtoll(minimum, NULL, 10)) {
        return false;
    }
    const char *maximum = lex_get(filters, "max_total");
    if (maximum != NULL && total > strtoll(maximum, NULL, 10)) {
        return false;
    }
    const char *min_team = lex_get(filters, "min_team");
    if (min_team != NULL && project->team < strtoll(min_team, NULL, 10)) {
        return false;
    }
    const char *max_team = lex_get(filters, "max_team");
    if (max_team != NULL && project->team > strtoll(max_team, NULL, 10)) {
        return false;
    }
    return true;
}

static int compare_id(const void *left, const void *right)
{
    const DomProject *a = (const DomProject *)left;
    const DomProject *b = (const DomProject *)right;
    return strcmp(a->ident, b->ident);
}

static int compare_rank(const void *left, const void *right)
{
    const DomProject *a = (const DomProject *)left;
    const DomProject *b = (const DomProject *)right;
    int64_t total_a = project_total(a);
    int64_t total_b = project_total(b);
    if (total_a != total_b) {
        return total_a > total_b ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

StatusCode srch_filter(const Registry *reg, const LexFields *filters)
{
    DomProject selected[MAX_PROJECTS];
    int count = 0;
    for (int index = 0; index < reg->count; ++index) {
        if (matches(&reg->items[index], filters)) {
            selected[count++] = reg->items[index];
        }
    }
    qsort(selected, (size_t)count, sizeof(DomProject), compare_id);
    printf("OK FILTER count=%d\n", count);
    for (int index = 0; index < count; ++index) {
        int64_t total = project_total(&selected[index]);
        printf("ITEM id=%s total=%" PRId64 " status=%s\n",
               selected[index].ident, total, dom_status_for(total));
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *reg, int64_t limit)
{
    DomProject ranked[MAX_PROJECTS];
    int count = reg->count;
    for (int index = 0; index < count; ++index) {
        ranked[index] = reg->items[index];
    }
    qsort(ranked, (size_t)count, sizeof(DomProject), compare_rank);
    int chosen = count;
    if (limit < chosen) {
        chosen = (int)limit;
    }
    printf("OK LEADERBOARD count=%d\n", chosen);
    for (int index = 0; index < chosen; ++index) {
        printf("RANK %d id=%s total=%" PRId64 "\n",
               index + 1, ranked[index].ident, project_total(&ranked[index]));
    }
    return ST_OK;
}
