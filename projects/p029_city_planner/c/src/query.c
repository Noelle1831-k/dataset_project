#include "app.h"

void building_line(const City *c, const int *dist, const Building *b) {
    int d = building_distance(c, dist, b);
    int served = (d >= 0 && d <= SERVED_RANGE) ? 1 : 0;
    long long pop = 0;
    long long jobs = 0;
    long long park = 0;
    long long pol = 0;
    unit_outputs(b, served, &pop, &jobs, &park, &pol);
    printf("B %d %s %d %d L%d DIST %d SERVED %d POP %lld JOBS %lld", b->id,
           type_label(b->type), b->x, b->y, b->level, d, served, pop, jobs);
    printf(" UPK %lld VAL %lld\n", upkeep_of(b), contribution(b, served));
}

int do_query(City *c, char **args, int argc) {
    int bid = 0;
    Building *item;
    int *dist;
    if (argc != 1) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!parse_int_strict(args[0], &bid)) {
        printf("ERR ARGS\n");
        return 0;
    }
    item = city_find(c, bid);
    if (item == NULL) {
        printf("ERR NOENT\n");
        return 0;
    }
    dist = road_distances(c);
    building_line(c, dist, item);
    free(dist);
    return 1;
}

int do_list(City *c, char **args, int argc) {
    int type = 0;
    int i = 0;
    int total = 0;
    if (argc != 1) {
        printf("ERR ARGS\n");
        return 0;
    }
    type = parse_type(args[0]);
    if (type < 0) {
        printf("ERR TYPE\n");
        return 0;
    }
    while (i < c->count) {
        if (c->buildings[i].type == type) {
            total = total + 1;
        }
        i = i + 1;
    }
    printf("LIST %s %d", TYPE_NAMES[type], total);
    i = 0;
    while (i < c->count) {
        if (c->buildings[i].type == type) {
            printf(" %d", c->buildings[i].id);
        }
        i = i + 1;
    }
    printf("\n");
    return 1;
}
