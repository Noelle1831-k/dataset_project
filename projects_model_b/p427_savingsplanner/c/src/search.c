#include "common.h"

bool srch_key_known(const char *sort_key)
{
    return strcmp(sort_key, "progress") == 0 || strcmp(sort_key, "gap") == 0 ||
           strcmp(sort_key, "due") == 0 || strcmp(sort_key, "id") == 0;
}

static bool passes_filters(const DomGoal *goal, bool has_status, const char *status,
                           bool has_min_bp, int64_t min_bp)
{
    int64_t bp = dom_scale_bp(goal->funded_cents, goal->target_cents);
    if (has_status && strcmp(dom_status(bp), status) != 0) {
        return false;
    }
    if (has_min_bp && bp < min_bp) {
        return false;
    }
    return true;
}

static int compare_goals(const Registry *reg, const char *sort_key, int left,
                         int right)
{
    const DomGoal *a = &reg->goals[left];
    const DomGoal *b = &reg->goals[right];
    int diff = 0;
    if (strcmp(sort_key, "progress") == 0) {
        int64_t a_bp = dom_scale_bp(a->funded_cents, a->target_cents);
        int64_t b_bp = dom_scale_bp(b->funded_cents, b->target_cents);
        diff = (b_bp > a_bp) - (b_bp < a_bp);
    } else if (strcmp(sort_key, "gap") == 0) {
        int64_t a_gap = dom_gap(a->funded_cents, a->target_cents);
        int64_t b_gap = dom_gap(b->funded_cents, b->target_cents);
        diff = (a_gap > b_gap) - (a_gap < b_gap);
    } else if (strcmp(sort_key, "due") == 0) {
        diff = (a->due_day > b->due_day) - (a->due_day < b->due_day);
    }
    if (diff != 0) {
        return diff;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_build_board(const Registry *reg, const char *sort_key, int64_t top,
                            bool has_status, const char *status, bool has_min_bp,
                            int64_t min_bp, Board *out)
{
    int selected = 0;
    for (int i = 0; i < reg->goal_count; i += 1) {
        if (passes_filters(&reg->goals[i], has_status, status, has_min_bp, min_bp)) {
            out->indices[selected] = i;
            selected += 1;
        }
    }
    for (int i = 0; i < selected - 1; i += 1) {
        int best = i;
        for (int j = i + 1; j < selected; j += 1) {
            if (compare_goals(reg, sort_key, out->indices[j], out->indices[best]) < 0) {
                best = j;
            }
        }
        if (best != i) {
            int swap = out->indices[i];
            out->indices[i] = out->indices[best];
            out->indices[best] = swap;
        }
    }
    out->selected = selected;
    out->visible = selected;
    if (top < (int64_t)selected) {
        out->visible = (int)top;
    }
    return ST_OK;
}

void srch_print_board(const Registry *reg, const char *sort_key, int64_t top,
                      const Board *board)
{
    printf("LEADERBOARD sort=%s top=%" PRId64 " count=%d\n", sort_key, top,
           board->selected);
    for (int rank = 1; rank <= board->visible; rank += 1) {
        const DomGoal *goal = &reg->goals[board->indices[rank - 1]];
        printf("RANK %d id=%s progress_bp=%" PRId64 " gap=%" PRId64
               " due=%" PRId64 "\n",
               rank, goal->id,
               dom_scale_bp(goal->funded_cents, goal->target_cents),
               dom_gap(goal->funded_cents, goal->target_cents), goal->due_day);
    }
}
