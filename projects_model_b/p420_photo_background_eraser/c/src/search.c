#include "common.h"

static bool srch_matches(const Image *image, const char *state)
{
    return strcmp(state, "all") == 0 || strcmp(dom_state(image), state) == 0;
}

static int srch_cmp_coverage(const void *left_ptr, const void *right_ptr)
{
    Image *left = *(Image **)left_ptr;
    Image *right = *(Image **)right_ptr;
    int left_bp = dom_coverage(left);
    int right_bp = dom_coverage(right);
    if (left_bp != right_bp) {
        return right_bp - left_bp;
    }
    int left_erased = dom_erased(left);
    int right_erased = dom_erased(right);
    if (left_erased != right_erased) {
        return right_erased - left_erased;
    }
    return strcmp(left->id, right->id);
}

static int srch_cmp_erased(const void *left_ptr, const void *right_ptr)
{
    Image *left = *(Image **)left_ptr;
    Image *right = *(Image **)right_ptr;
    int left_erased = dom_erased(left);
    int right_erased = dom_erased(right);
    if (left_erased != right_erased) {
        return right_erased - left_erased;
    }
    int left_bp = dom_coverage(left);
    int right_bp = dom_coverage(right);
    if (left_bp != right_bp) {
        return right_bp - left_bp;
    }
    return strcmp(left->id, right->id);
}

static int srch_cmp_id(const void *left_ptr, const void *right_ptr)
{
    Image *left = *(Image **)left_ptr;
    Image *right = *(Image **)right_ptr;
    return strcmp(left->id, right->id);
}

StatusCode srch_leaderboard(Registry *registry, const char *state, const char *metric,
                            int top, Board *board)
{
    int (*comparator)(const void *, const void *) = srch_cmp_id;
    size_t matched = 0;
    board->matched = 0;
    board->rows = NULL;
    board->row_count = 0;
    for (int index = 0; index < registry->count; index++) {
        if (srch_matches(registry->items[index], state)) {
            matched++;
        }
    }
    if (matched == 0) {
        return ST_OK;
    }
    board->rows = (Image **)malloc(matched * sizeof(Image *));
    if (board->rows == NULL) {
        err_set("INTERNAL");
        return ST_ERROR;
    }
    size_t cursor = 0;
    for (int index = 0; index < registry->count; index++) {
        if (srch_matches(registry->items[index], state)) {
            board->rows[cursor++] = registry->items[index];
        }
    }
    if (strcmp(metric, "coverage") == 0) {
        comparator = srch_cmp_coverage;
    } else if (strcmp(metric, "erased") == 0) {
        comparator = srch_cmp_erased;
    }
    qsort(board->rows, matched, sizeof(Image *), comparator);
    board->matched = matched;
    board->row_count = (size_t)top < matched ? (size_t)top : matched;
    return ST_OK;
}

void srch_free(Board *board)
{
    free(board->rows);
    board->rows = NULL;
    board->row_count = 0;
    board->matched = 0;
}
