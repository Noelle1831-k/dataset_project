#include "common.h"

static const char *const SRCH_KEYS[] = { "id", "cat", "status", "sort", "k" };

static int srch_mode = 0;

static void srch_lower(const char *text, char *out, size_t cap)
{
    size_t i;
    size_t len = strlen(text);
    if (len >= cap) {
        len = cap - 1;
    }
    for (i = 0; i < len; i++) {
        out[i] = (char)tolower((unsigned char)text[i]);
    }
    out[len] = '\0';
}

static int srch_compare(const void *pa, const void *pb)
{
    const DomTask *a = (const DomTask *)pa;
    const DomTask *b = (const DomTask *)pb;
    if (srch_mode == 1) {
        int64_t sa = dom_score(a);
        int64_t sb = dom_score(b);
        if (sa != sb) {
            return sa > sb ? -1 : 1;
        }
        if (a->spent != b->spent) {
            return a->spent < b->spent ? -1 : 1;
        }
    } else if (srch_mode == 2) {
        if (a->spent != b->spent) {
            return a->spent > b->spent ? -1 : 1;
        }
    } else if (srch_mode == 3) {
        if (a->due != b->due) {
            return a->due < b->due ? -1 : 1;
        }
    }
    return strcmp(a->tid, b->tid);
}

StatusCode srch_select(const Registry *reg, const LexCommand *cmd, DomTask *pool,
                       SrchView *view)
{
    const char *want_id;
    const char *cat_text;
    const char *sort_text;
    const char *status_text;
    char want_cat[WORD_MAX];
    char lowered[LEX_TOKEN_MAX];
    bool has_cat = false;
    int64_t limit = SRCH_LIMIT_MAX;
    int mode = 0;
    int status = 2;
    int i;
    int matched = 0;
    StatusCode rc;

    rc = lex_reject_unknown(cmd, SRCH_KEYS, 5);
    if (rc != ST_OK) {
        return rc;
    }
    want_id = lex_field(cmd, "id");
    if (want_id != NULL && !lex_is_valid_id(want_id)) {
        return ST_BAD_ARG;
    }
    cat_text = lex_field(cmd, "cat");
    if (cat_text != NULL) {
        rc = dom_category(cat_text, want_cat);
        if (rc != ST_OK) {
            return ST_BAD_ARG;
        }
        has_cat = true;
    }
    sort_text = lex_field(cmd, "sort");
    if (sort_text != NULL) {
        srch_lower(sort_text, lowered, sizeof(lowered));
        if (strcmp(lowered, "id") == 0) {
            mode = 0;
        } else if (strcmp(lowered, "eff") == 0) {
            mode = 1;
        } else if (strcmp(lowered, "spent") == 0) {
            mode = 2;
        } else if (strcmp(lowered, "due") == 0) {
            mode = 3;
        } else {
            return ST_BAD_ARG;
        }
    }
    status_text = lex_field(cmd, "status");
    if (status_text != NULL) {
        srch_lower(status_text, lowered, sizeof(lowered));
        if (strcmp(lowered, "open") == 0) {
            status = 0;
        } else if (strcmp(lowered, "done") == 0) {
            status = 1;
        } else if (strcmp(lowered, "all") == 0) {
            status = 2;
        } else {
            return ST_BAD_ARG;
        }
    }
    rc = lex_optional_int(cmd, "k", 1, SRCH_LIMIT_MAX, SRCH_LIMIT_MAX, &limit);
    if (rc != ST_OK) {
        return rc;
    }
    for (i = 0; i < reg->count; i++) {
        const DomTask *task = &reg->items[i];
        if (want_id != NULL && strcmp(task->tid, want_id) != 0) {
            continue;
        }
        if (has_cat && strcmp(task->cat, want_cat) != 0) {
            continue;
        }
        if (status == 0 && task->done) {
            continue;
        }
        if (status == 1 && !task->done) {
            continue;
        }
        pool[matched] = *task;
        matched++;
    }
    srch_mode = mode;
    if (matched > 1) {
        qsort(pool, (size_t)matched, sizeof(DomTask), srch_compare);
    }
    view->pool = pool;
    view->matched = matched;
    view->shown = matched;
    if (limit < (int64_t)matched) {
        view->shown = (int)limit;
    }
    return ST_OK;
}

StatusCode srch_filter(const Registry *reg, const LexCommand *cmd, DomTask *pool)
{
    SrchView view;
    char line[OUT_LINE_MAX];
    int i;
    StatusCode rc = srch_select(reg, cmd, pool, &view);
    if (rc != ST_OK) {
        return rc;
    }
    for (i = 0; i < view.shown; i++) {
        met_format_task(&pool[i], line, sizeof(line));
        printf("%s\n", line);
    }
    printf("TOTAL matched=%d shown=%d\n", view.matched, view.shown);
    return ST_OK;
}

int srch_scan_range(const Registry *reg, int64_t low, int64_t high)
{
    int count = 0;
    int i;
    for (i = 0; i < reg->count; i++) {
        if (reg->items[i].est >= low && reg->items[i].est <= high) {
            count++;
        }
    }
    return count;
}
