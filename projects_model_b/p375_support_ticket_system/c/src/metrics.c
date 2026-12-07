#include "common.h"

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

void met_error(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: printf("ERR ARG\n"); break;
        case ST_NOT_FOUND: printf("ERR NOT_FOUND\n"); break;
        case ST_EMPTY: printf("ERR EMPTY\n"); break;
        case ST_EXISTS: printf("ERR EXISTS\n"); break;
        case ST_RANGE: printf("ERR RANGE\n"); break;
        case ST_STATE: printf("ERR STATE\n"); break;
        case ST_COMMAND: printf("ERR COMMAND\n"); break;
        default: printf("ERR SYNTAX\n"); break;
    }
}

void met_ticket(const Ticket *ticket) {
    printf("TICKET id=%s agent=%s priority=%d category=%s status=%s updates=%d score=%" PRId64 "\n",
           ticket->ticket_id, ticket->agent, ticket->priority, ticket->category,
           ticket->status, ticket->updates, dom_score(ticket));
}

void met_inspect(const Ticket *ticket, int threshold) {
    printf("OK INSPECT id=%s agent=%s priority=%d category=%s status=%s updates=%d score=%" PRId64
           " threshold=%d\n", ticket->ticket_id, ticket->agent, ticket->priority,
           ticket->category, ticket->status, ticket->updates, dom_score(ticket), threshold);
}

int64_t met_mean(const int64_t *values, size_t count) {
    int64_t total = 0;
    size_t index;
    if (count == 0) return 0;
    for (index = 0; index < count; ++index) total += values[index];
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, size_t count) {
    int64_t ordered[REG_CAP];
    if (count == 0) return 0;
    memcpy(ordered, values, count * sizeof(int64_t));
    qsort(ordered, count, sizeof(int64_t), compare_i64);
    if (count % 2 == 1) return ordered[count / 2];
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

void met_filter(const Ticket *tickets, size_t count, int64_t limit) {
    int64_t values[REG_CAP];
    int64_t maximum = 0;
    size_t index;
    int64_t shown = 0;
    for (index = 0; index < count; ++index) {
        values[index] = dom_score(&tickets[index]);
        if (index == 0 || values[index] > maximum) maximum = values[index];
    }
    printf("OK FILTER count=%zu avg=%" PRId64 " max=%" PRId64 " median=%" PRId64 "\n",
           count, met_mean(values, count), maximum, met_median(values, count));
    for (index = 0; index < count && shown < limit; ++index, ++shown) {
        met_ticket(&tickets[index]);
    }
}

void met_leaderboard(const RankRow *rows, size_t count, int64_t limit) {
    size_t index;
    int64_t rank = 0;
    printf("OK LEADERBOARD count=%zu\n", count);
    for (index = 0; index < count && rank < limit; ++index) {
        rank += 1;
        printf("RANK rank=%" PRId64 " agent=%s tickets=%" PRId64 " score=%" PRId64
               " escalated=%" PRId64 " resolved=%" PRId64 "\n", rank, rows[index].agent,
               rows[index].tickets, rows[index].score, rows[index].escalated,
               rows[index].resolved);
    }
}
