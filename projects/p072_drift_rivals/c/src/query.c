#include "app.h"

/* Filtering, listing and predicate matching over car records. */

void car_line(const Car *car, char *buf, size_t cap) {
    snprintf(buf, cap,
             "CAR %d %s grip=%d power=%d damage=%d best=%lld runs=%d",
             car->cid, car->name, car->grip, car->power, car->damage,
             car->best, car->runs);
}

void print_car(const Car *car) {
    char buffer[256];
    car_line(car, buffer, sizeof(buffer));
    printf("%s\n", buffer);
}

void print_listing(const World *w, int limit) {
    const Car *picks[MAX_CARS];
    int n = 0;
    int pos = 0;
    int i;
    ranked_cars(w, picks, &n);
    if (limit > n) {
        limit = n;
    }
    for (i = 0; i < n; i += 1) {
        pos += 1;
        if (pos > limit) {
            break;
        }
        printf("RANK %d %d %s %lld\n", pos, picks[i]->cid, picks[i]->name,
               picks[i]->best);
    }
}

void print_car_lines(const World *w) {
    int ids[MAX_CARS];
    int n = world_ids(w, ids);
    int i;
    for (i = 0; i < n; i += 1) {
        const Car *car = world_find_const(w, ids[i]);
        if (car != NULL) {
            print_car(car);
        }
    }
}
