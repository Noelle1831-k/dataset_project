#include "common.h"

static void out_append(char *output, size_t cap, const char *text)
{
    size_t used = strlen(output);
    if (used >= cap - 1) {
        return;
    }
    snprintf(output + used, cap - used, "%s", text);
}

static StatusCode need_int(const ParsedLine *line, const char *key,
                           int64_t low, int64_t high, int64_t *value)
{
    const char *text = lex_get(line, key);
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    return lex_int(text, low, high, value);
}

static StatusCode ops_profile(Registry *registry, Journal *journal,
                              const ParsedLine *line, char *output, size_t cap)
{
    const char *user = lex_get(line, "user");
    const char *name = lex_get(line, "name");
    int64_t goal = 0;
    Profile built;
    Profile *old;
    StatusCode status;
    if (user == NULL || name == NULL) {
        return ST_BAD_ARG;
    }
    status = need_int(line, "goal", 1, 1000000, &goal);
    if (status != ST_OK) {
        return status;
    }
    status = dom_profile(user, name, goal, &built);
    if (status != ST_OK) {
        return status;
    }
    old = reg_find_profile(registry, user);
    if (old == NULL && registry->nprofiles >= MAX_PROFILES) {
        return ST_RANGE;
    }
    jrn_record_profile(journal, user, old);
    status = reg_put_profile(registry, &built);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, cap, "OK PROFILE user=%s name=%s goal=%" PRId64 " created=%d",
             user, name, goal, old == NULL ? 1 : 0);
    return ST_OK;
}

static StatusCode ops_add(Registry *registry, Journal *journal,
                          const ParsedLine *line, char *output, size_t cap)
{
    const char *user = lex_get(line, "user");
    const char *book = lex_get(line, "book");
    const char *title = lex_get(line, "title");
    const char *state_text = lex_get(line, "state");
    int64_t total = 0;
    int state = 0;
    int64_t pages;
    Entry built;
    StatusCode status;
    if (user == NULL || book == NULL || title == NULL) {
        return ST_BAD_ARG;
    }
    status = need_int(line, "pages", 1, 1000000, &total);
    if (status != ST_OK) {
        return status;
    }
    status = dom_parse_status(state_text == NULL ? "want" : state_text, &state);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find_profile(registry, user) == NULL) {
        return ST_NOT_FOUND;
    }
    if (reg_find_entry(registry, user, book) != NULL) {
        return ST_EXISTS;
    }
    pages = state == 2 ? total : 0;
    status = dom_entry(user, book, title, total, pages, state, &built);
    if (status != ST_OK) {
        return status;
    }
    if (registry->nentries >= MAX_ENTRIES) {
        return ST_RANGE;
    }
    jrn_record_entry(journal, JRN_ADD, NULL, &built);
    status = reg_put_entry(registry, &built);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, cap, "OK ADD user=%s book=%s state=%s progress=%" PRId64 "/%" PRId64,
             user, book, dom_status_name(state), pages, total);
    return ST_OK;
}

static StatusCode ops_read(Registry *registry, Journal *journal,
                           const ParsedLine *line, char *output, size_t cap)
{
    const char *user = lex_get(line, "user");
    const char *book = lex_get(line, "book");
    int64_t delta = 0;
    Entry *entry;
    Entry built;
    int64_t pages;
    StatusCode status;
    if (user == NULL || book == NULL) {
        return ST_BAD_ARG;
    }
    status = need_int(line, "delta", 1, 1000000, &delta);
    if (status != ST_OK) {
        return status;
    }
    entry = reg_find_entry(registry, user, book);
    if (entry == NULL) {
        return ST_NOT_FOUND;
    }
    if (entry->status == 2) {
        return ST_STATE;
    }
    pages = entry->pages + delta;
    if (pages > entry->total) {
        return ST_RANGE;
    }
    built = *entry;
    built.pages = pages;
    built.status = pages == built.total ? 2 : 1;
    jrn_record_entry(journal, JRN_ENTRY, entry, &built);
    status = reg_put_entry(registry, &built);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, cap,
             "OK READ user=%s book=%s state=%s progress=%" PRId64 "/%" PRId64
             " finished=%d", user, book, dom_status_name(built.status), pages,
             built.total, built.status == 2 ? 1 : 0);
    return ST_OK;
}

static StatusCode ops_status(Registry *registry, Journal *journal,
                             const ParsedLine *line, char *output, size_t cap)
{
    const char *user = lex_get(line, "user");
    const char *book = lex_get(line, "book");
    const char *state_text = lex_get(line, "state");
    int target = 0;
    int64_t pages;
    Entry *entry;
    Entry built;
    StatusCode status;
    if (user == NULL || book == NULL || state_text == NULL) {
        return ST_BAD_ARG;
    }
    status = dom_parse_status(state_text, &target);
    if (status != ST_OK) {
        return status;
    }
    entry = reg_find_entry(registry, user, book);
    if (entry == NULL) {
        return ST_NOT_FOUND;
    }
    if (target == entry->status) {
        snprintf(output, cap,
                 "OK STATUS user=%s book=%s state=%s progress=%" PRId64 "/%" PRId64,
                 user, book, dom_status_name(target), entry->pages, entry->total);
        return ST_OK;
    }
    pages = entry->pages;
    if (target == 2) {
        pages = entry->total;
    } else if (entry->status == 2) {
        return ST_STATE;
    } else if (target == 0) {
        if (entry->pages != 0) {
            return ST_STATE;
        }
        pages = 0;
    }
    built = *entry;
    built.pages = pages;
    built.status = target;
    jrn_record_entry(journal, JRN_ENTRY, entry, &built);
    status = reg_put_entry(registry, &built);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, cap,
             "OK STATUS user=%s book=%s state=%s progress=%" PRId64 "/%" PRId64,
             user, book, dom_status_name(target), pages, built.total);
    return ST_OK;
}

static StatusCode ops_remove(Registry *registry, Journal *journal,
                             const ParsedLine *line, char *output, size_t cap)
{
    const char *user = lex_get(line, "user");
    const char *book = lex_get(line, "book");
    Entry *entry;
    if (user == NULL || book == NULL) {
        return ST_BAD_ARG;
    }
    entry = reg_find_entry(registry, user, book);
    if (entry == NULL) {
        return ST_NOT_FOUND;
    }
    jrn_record_entry(journal, JRN_REMOVE, entry, NULL);
    reg_remove_entry(registry, user, book);
    snprintf(output, cap, "OK REMOVE user=%s book=%s", user, book);
    return ST_OK;
}

static StatusCode ops_filter(Registry *registry, const ParsedLine *line,
                             char *output, size_t cap)
{
    const char *user = lex_get(line, "user");
    const char *state_text = lex_get(line, "state");
    const char *minimum_text = lex_get(line, "min");
    const char *sort_text = lex_get(line, "sort");
    const char *order_text = lex_get(line, "order");
    const char *sort_choices[] = {"book", "title", "progress"};
    const char *order_choices[] = {"asc", "desc"};
    Entry *rows[MAX_ENTRIES];
    char row_text[512];
    int64_t minimum = 0;
    int64_t count;
    int state = 0;
    bool has_state = false;
    int sort_index;
    int order_index;
    StatusCode status;
    if (user == NULL) {
        return ST_BAD_ARG;
    }
    if (reg_find_profile(registry, user) == NULL) {
        return ST_NOT_FOUND;
    }
    if (state_text != NULL) {
        status = dom_parse_status(state_text, &state);
        if (status != ST_OK) {
            return status;
        }
        has_state = true;
    }
    if (minimum_text != NULL) {
        status = lex_int(minimum_text, 0, 1000000, &minimum);
        if (status != ST_OK) {
            return status;
        }
    }
    sort_index = lex_choice_index(sort_text == NULL ? "book" : sort_text,
                                  sort_choices, 3);
    order_index = lex_choice_index(order_text == NULL ? "asc" : order_text,
                                   order_choices, 2);
    if (sort_index < 0 || order_index < 0) {
        return ST_BAD_ARG;
    }
    count = srch_filter(registry, user, has_state ? &state : NULL, minimum,
                        sort_choices[sort_index], order_index == 1, rows,
                        MAX_ENTRIES);
    snprintf(output, cap, "OK FILTER user=%s count=%" PRId64, user, count);
    for (int i = 0; i < count; ++i) {
        met_render_row(row_text, sizeof(row_text), rows[i]);
        out_append(output, cap, "\n");
        out_append(output, cap, row_text);
    }
    return ST_OK;
}

static StatusCode ops_leaderboard(Registry *registry, const ParsedLine *line,
                                  char *output, size_t cap)
{
    RankRow rows[MAX_PROFILES];
    char row_text[512];
    int64_t top = 5;
    int count;
    bool has_more = false;
    StatusCode status;
    const char *top_text = lex_get(line, "top");
    if (top_text != NULL) {
        status = lex_int(top_text, 1, 20, &top);
        if (status != ST_OK) {
            return status;
        }
    }
    count = srch_leaderboard(registry, (int)top, rows, MAX_PROFILES, &has_more);
    (void)has_more;
    snprintf(output, cap, "OK LEADERBOARD count=%d", count);
    for (int i = 0; i < count; ++i) {
        met_render_rank(row_text, sizeof(row_text), i + 1, &rows[i]);
        out_append(output, cap, "\n");
        out_append(output, cap, row_text);
    }
    return ST_OK;
}

static StatusCode ops_report(Registry *registry, const ParsedLine *line,
                             char *output, size_t cap)
{
    const char *scope = lex_get(line, "scope");
    const char *user;
    UserStats stats;
    if (scope == NULL || strcmp(scope, "user") == 0) {
        user = lex_get(line, "user");
        if (user == NULL) {
            return ST_BAD_ARG;
        }
        if (reg_find_profile(registry, user) == NULL) {
            return ST_NOT_FOUND;
        }
        met_user_stats(registry, user, &stats);
        met_render_user(output, cap, user, &stats);
        return ST_OK;
    }
    if (strcmp(scope, "filter") == 0) {
        return ops_filter(registry, line, output, cap);
    }
    if (strcmp(scope, "leaderboard") == 0) {
        return ops_leaderboard(registry, line, output, cap);
    }
    return ST_BAD_ARG;
}

static StatusCode ops_rollback(Registry *registry, Journal *journal,
                               const ParsedLine *line, char *output, size_t cap)
{
    int64_t steps = 0;
    int64_t undone = 0;
    StatusCode status = need_int(line, "steps", 1, 1000, &steps);
    if (status != ST_OK) {
        return status;
    }
    while (undone < steps && jrn_undo(journal, registry)) {
        undone += 1;
    }
    snprintf(output, cap,
             "OK ROLLBACK undone=%" PRId64 " remaining=%d", undone, journal->len);
    return ST_OK;
}

StatusCode ops_execute(Registry *registry, Journal *journal,
                       const ParsedLine *line, char *output, size_t cap)
{
    if (cap == 0) {
        return ST_RANGE;
    }
    output[0] = '\0';
    if (strcmp(line->command, "PROFILE") == 0) {
        return ops_profile(registry, journal, line, output, cap);
    }
    if (strcmp(line->command, "ADD") == 0) {
        return ops_add(registry, journal, line, output, cap);
    }
    if (strcmp(line->command, "READ") == 0) {
        return ops_read(registry, journal, line, output, cap);
    }
    if (strcmp(line->command, "STATUS") == 0) {
        return ops_status(registry, journal, line, output, cap);
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        return ops_remove(registry, journal, line, output, cap);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        return ops_report(registry, line, output, cap);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, line, output, cap);
    }
    return ST_SYNTAX;
}
