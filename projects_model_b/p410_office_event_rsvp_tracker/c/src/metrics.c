#include "common.h"

void met_format_report(const Event *event, char *buffer, size_t capacity) {
    int64_t yes = 0;
    int64_t no = 0;
    int64_t wait = 0;
    for (int index = 0; index < event->n; index++) {
        int status = event->guests[index].status;
        if (status == 2) {
            yes++;
        } else if (status == 1) {
            wait++;
        } else {
            no++;
        }
    }
    int64_t total = (int64_t)event->n;
    int64_t fill = dom_rate_bp(yes, event->capacity);
    int64_t attendance = dom_rate_bp(yes, total);
    snprintf(buffer, capacity,
             "event=%s capacity=%" PRId64 " total=%" PRId64 " yes=%" PRId64
             " no=%" PRId64 " wait=%" PRId64 " fill_bp=%" PRId64
             " attendance_bp=%" PRId64,
             event->id, event->capacity, total, yes, no, wait, fill, attendance);
}

void met_format_rank(int position, const LeaderRow *row, char *buffer, size_t capacity) {
    snprintf(buffer, capacity,
             "rank=%d event=%s yes=%" PRId64 " fill_bp=%" PRId64,
             position, row->id, row->yes, row->fill_bp);
}
