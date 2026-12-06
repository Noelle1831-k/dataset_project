#include "app.h"

int row_matches(const Session *session, const char *skill, int floor) {
    if (strcmp(session->skill, skill) != 0) {
        return 0;
    }
    if (session->priority < floor) {
        return 0;
    }
    return 1;
}

static int compare_rows(const void *left, const void *right) {
    const Session *a = (const Session *)left;
    const Session *b = (const Session *)right;
    if (a->priority != b->priority) {
        return a->priority < b->priority ? 1 : -1;
    }
    if (a->minutes != b->minutes) {
        return a->minutes < b->minutes ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

void row_format(const Session *session, char *out, size_t cap) {
    snprintf(out, cap, "ROW %s %s %d %d %d", session->sid, session->skill, session->minutes,
             session->logged, session->priority);
}

void fill_list_header(Out *out, int count) {
    char buffer[MAX_LINE_LEN];
    snprintf(buffer, sizeof(buffer), "LIST %d", count);
    out_add(out, buffer);
}

void fill_row(Out *out, const Session *session) {
    char buffer[MAX_LINE_LEN];
    row_format(session, buffer, sizeof(buffer));
    out_add(out, buffer);
}

void run_query(Store *store, const Command *cmd, Out *out) {
    Session candidates[MAX_SESSIONS];
    Session hits[MAX_SESSIONS];
    int found = store_for_skill(store, cmd->skill, candidates);
    int keep = 0;
    for (int i = 0; i < found; ++i) {
        if (row_matches(&candidates[i], cmd->skill, cmd->value)) {
            hits[keep] = candidates[i];
            keep += 1;
        }
    }
    qsort(hits, (size_t)keep, sizeof(Session), compare_rows);
    fill_list_header(out, keep);
    for (int i = 0; i < keep; ++i) {
        fill_row(out, &hits[i]);
    }
}
