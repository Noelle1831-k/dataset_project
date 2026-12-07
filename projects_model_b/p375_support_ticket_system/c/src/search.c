#include "common.h"

typedef enum { SORT_ID = 0, SORT_AGENT, SORT_PRIORITY, SORT_SCORE } SortMode;

static SortMode active_mode = SORT_ID;

static int compare_ticket(const void *left_ptr, const void *right_ptr) {
    const Ticket *left = (const Ticket *)left_ptr;
    const Ticket *right = (const Ticket *)right_ptr;
    int text;
    if (active_mode == SORT_AGENT) {
        text = strcmp(left->agent, right->agent);
        if (text != 0) return text;
    } else if (active_mode == SORT_PRIORITY) {
        if (left->priority != right->priority) return left->priority > right->priority ? -1 : 1;
        if (dom_score(left) != dom_score(right)) return dom_score(left) > dom_score(right) ? -1 : 1;
    } else if (active_mode == SORT_SCORE) {
        if (dom_score(left) != dom_score(right)) return dom_score(left) > dom_score(right) ? -1 : 1;
        if (left->priority != right->priority) return left->priority > right->priority ? -1 : 1;
    }
    return strcmp(left->ticket_id, right->ticket_id);
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->score != right->score) return left->score > right->score ? -1 : 1;
    if (left->resolved != right->resolved) return left->resolved > right->resolved ? -1 : 1;
    if (left->tickets != right->tickets) return left->tickets > right->tickets ? -1 : 1;
    return strcmp(left->agent, right->agent);
}

void srch_filter(const Registry *registry, const ArgMap *args) {
    Ticket found[REG_CAP];
    size_t found_count = 0;
    size_t index;
    bool has_status;
    bool has_agent;
    bool has_priority;
    bool has_category;
    const char *status;
    const char *agent;
    const char *category;
    int priority = 0;
    const char *mode;
    int64_t limit = 50;
    for (index = 0; index < args->count; ++index) {
        const char *key = args->items[index].key;
        if (strcmp(key, "status") != 0 && strcmp(key, "agent") != 0 &&
            strcmp(key, "priority") != 0 && strcmp(key, "category") != 0 &&
            strcmp(key, "sort") != 0 && strcmp(key, "limit") != 0) {
            met_error(ST_SYNTAX);
            return;
        }
    }
    has_status = lex_has(args, "status");
    has_agent = lex_has(args, "agent");
    has_priority = lex_has(args, "priority");
    has_category = lex_has(args, "category");
    status = has_status ? lex_get(args, "status") : NULL;
    agent = has_agent ? lex_get(args, "agent") : NULL;
    category = has_category ? lex_get(args, "category") : NULL;
    if ((has_status && !lex_status(status)) || (has_agent && !lex_agent(agent)) ||
        (has_priority && !lex_priority(lex_get(args, "priority"), &priority)) ||
        (has_category && !lex_category(category))) {
        met_error(ST_BAD_ARG);
        return;
    }
    mode = lex_has(args, "sort") ? lex_get(args, "sort") : "id";
    if (strcmp(mode, "id") == 0) active_mode = SORT_ID;
    else if (strcmp(mode, "agent") == 0) active_mode = SORT_AGENT;
    else if (strcmp(mode, "priority") == 0) active_mode = SORT_PRIORITY;
    else if (strcmp(mode, "score") == 0) active_mode = SORT_SCORE;
    else {
        met_error(ST_BAD_ARG);
        return;
    }
    if (lex_has(args, "limit") && (!lex_int(lex_get(args, "limit"), &limit) ||
        limit < 1 || limit > 50)) {
        met_error(ST_BAD_ARG);
        return;
    }
    if (!lex_has(args, "limit")) limit = 50;
    for (index = 0; index < reg_size(registry) && found_count < REG_CAP; ++index) {
        const Ticket *ticket = reg_at(registry, index);
        if (has_status && strcmp(ticket->status, status) != 0) continue;
        if (has_agent && strcmp(ticket->agent, agent) != 0) continue;
        if (has_priority && ticket->priority != priority) continue;
        if (has_category && strcmp(ticket->category, category) != 0) continue;
        found[found_count++] = *ticket;
    }
    qsort(found, found_count, sizeof(Ticket), compare_ticket);
    met_filter(found, found_count, limit);
}

void srch_leaderboard(const Registry *registry, const ArgMap *args) {
    RankRow rows[REG_CAP];
    size_t row_count = 0;
    size_t index;
    size_t row_index;
    int64_t limit = 5;
    for (index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, "limit") != 0) {
            met_error(ST_SYNTAX);
            return;
        }
    }
    if (lex_has(args, "limit") && (!lex_int(lex_get(args, "limit"), &limit) ||
        limit < 1 || limit > 50)) {
        met_error(ST_BAD_ARG);
        return;
    }
    if (!lex_has(args, "limit")) limit = 5;
    for (index = 0; index < reg_size(registry); ++index) {
        const Ticket *ticket = reg_at(registry, index);
        RankRow *row = NULL;
        for (row_index = 0; row_index < row_count; ++row_index) {
            if (strcmp(rows[row_index].agent, ticket->agent) == 0) {
                row = &rows[row_index];
                break;
            }
        }
        if (row == NULL && row_count < REG_CAP) {
            row = &rows[row_count++];
            memset(row, 0, sizeof(RankRow));
            strncpy(row->agent, ticket->agent, sizeof(row->agent) - 1);
        }
        if (row != NULL) {
            row->tickets += 1;
            row->score += dom_score(ticket);
            if (strcmp(ticket->status, "RESOLVED") == 0) row->resolved += 1;
            if (strcmp(ticket->status, "ESCALATED") == 0) row->escalated += 1;
        }
    }
    qsort(rows, row_count, sizeof(RankRow), compare_rank);
    met_leaderboard(rows, row_count, limit);
}
