#include "app.h"

int get_route(Store *st, const char *id) {
    Leg *leg = store_need(st, id);
    if (leg == NULL) {
        return 0;
    }
    printf("ROUTE %s %s %s %d %d %d %d %d %lld\n", leg->id, leg->name,
           leg->mode, leg->start, leg->end, duration_of(leg), leg->dist,
           leg->cost, value_of(leg));
    return 1;
}

int list_routes(Store *st, const char *mode, int max_cost) {
    int i = 0;
    int shown = 0;
    for (i = 0; i < st->count; i += 1) {
        Leg *leg = &st->routes[i];
        if (mode != NULL && strcmp(leg->mode, mode) != 0) {
            continue;
        }
        if (max_cost >= 0 && leg->cost > max_cost) {
            continue;
        }
        shown += 1;
    }
    printf("LIST %d\n", shown);
    for (i = 0; i < st->count; i += 1) {
        Leg *leg = &st->routes[i];
        if (mode != NULL && strcmp(leg->mode, mode) != 0) {
            continue;
        }
        if (max_cost >= 0 && leg->cost > max_cost) {
            continue;
        }
        printf("ITEM %s %s %s %d %d %d %d %lld\n", leg->id, leg->name,
               leg->mode, leg->start, leg->end, leg->dist, leg->cost,
               value_of(leg));
    }
    printf("END\n");
    return 1;
}
