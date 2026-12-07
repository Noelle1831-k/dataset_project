#include "app.h"

static int compare_queue(const void *left, const void *right) {
    ll first = *(const ll *)left;
    ll second = *(const ll *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

ll median_queue(const City *city) {
    ll waiting[MAX_ROADS];
    int count = 0;
    int index = 0;
    while (index < city->nroads) {
        waiting[count] = city->roads[index].queue;
        count += 1;
        index += 1;
    }
    if (count == 0) {
        return 0;
    }
    qsort(waiting, (size_t)count, sizeof(ll), compare_queue);
    int middle = count / 2;
    if (count % 2 == 1) {
        return waiting[middle];
    }
    return floor_div(waiting[middle - 1] + waiting[middle], 2);
}

const char *grade_for(ll service_bp) {
    if (service_bp >= 9500) {
        return "A";
    } else if (service_bp >= 8500) {
        return "B";
    } else if (service_bp >= 7000) {
        return "C";
    } else if (service_bp >= 5000) {
        return "D";
    }
    return "F";
}

ll service_ratio(const City *city) {
    if (city->arrived == 0) {
        return 10000;
    }
    return floor_div(city->moved * 10000, city->arrived);
}

const char *cmd_stats(const City *city, char **tokens, int ntok) {
    (void)tokens;
    if (ntok != 1) {
        return "ARG";
    }
    ll queued = total_queued(city);
    ll roads = city->nroads;
    ll mean = roads > 0 ? floor_div(queued, roads) : 0;
    ll ratio = service_ratio(city);
    printf("STATS %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %s\n",
           city->tick, roads, city->arrived, city->moved, city->delay,
           queued, city->peak, mean, median_queue(city), ratio,
           grade_for(ratio));
    return NULL;
}
