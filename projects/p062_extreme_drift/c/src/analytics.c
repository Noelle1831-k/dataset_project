#include "app.h"

static long long analytics_total(Session *session) {
    long long total = 0;
    int index = 0;
    while (index < session->run_count) {
        total += session->runs[index].score;
        index += 1;
    }
    return total;
}

static long long analytics_average(long long total, int run_count) {
    if (run_count <= 0) {
        return 0;
    }
    return total / (long long)run_count;
}

void analytics_print_stats(Session *session) {
    long long total = analytics_total(session);
    long long average = analytics_average(total, session->run_count);
    char leader[ID_LEN];
    long long best = query_leader(session, leader, ID_LEN);
    printf("STATS cars=%d runs=%d total=%lld avg=%lld best=%lld leader=%s\n",
           session->car_count, session->run_count, total, average, best, leader);
}
