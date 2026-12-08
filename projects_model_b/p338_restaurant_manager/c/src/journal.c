#include "common.h"

void jrn_start(Journal *journal, int64_t budget, int64_t seats) {
    memset(journal, 0, sizeof(*journal));
    journal->base_budget = budget;
    journal->base_seats = seats;
    journal->active = true;
}

StatusCode jrn_record(Journal *journal, const Tokens *tokens) {
    char line[EVENT_LEN];
    size_t used = 0;
    int index;
    if (journal->n >= MAX_EVENTS) return ST_RANGE;
    line[0] = '\0';
    for (index = 0; index < tokens->n; ++index) {
        size_t length = strlen(tokens->items[index]);
        if (used + length + (index ? 1 : 0) >= sizeof(line)) return ST_SYNTAX;
        if (index) line[used++] = ' ';
        memcpy(line + used, tokens->items[index], length + 1);
        used += length;
    }
    strcpy(journal->events[journal->n++], line);
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, int64_t count, int64_t *remaining) {
    if (!journal->active) return ST_NO_INIT;
    if (count < 1 || count > journal->n) return ST_RANGE;
    journal->n -= (int)count;
    *remaining = journal->n;
    return ST_OK;
}

StatusCode jrn_baseline(const Journal *journal, int64_t *budget, int64_t *seats) {
    if (!journal->active) return ST_NO_INIT;
    *budget = journal->base_budget;
    *seats = journal->base_seats;
    return ST_OK;
}
