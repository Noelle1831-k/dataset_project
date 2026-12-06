#include "../src/app.h"

static int rank_less(const Car *left, const Car *right) {
    int cat_left = 1;
    int cat_right = 1;
    if (left->busted) {
        cat_left = 2;
    } else if (left->finished) {
        cat_left = 0;
    }
    if (right->busted) {
        cat_right = 2;
    } else if (right->finished) {
        cat_right = 0;
    }
    if (cat_left != cat_right) {
        return cat_left < cat_right;
    }
    if (cat_left == 0) {
        if (left->order != right->order) {
            return left->order < right->order;
        }
        return left->cid < right->cid;
    }
    if (cat_left == 1) {
        if (left->pos != right->pos) {
            return left->pos > right->pos;
        }
        if (left->heat != right->heat) {
            return left->heat < right->heat;
        }
        return left->cid < right->cid;
    }
    return left->cid < right->cid;
}

static void sort_roster(Car *roster, int count) {
    int i = 1;
    while (i < count) {
        Car key;
        car_copy(&key, &roster[i]);
        int j = i - 1;
        while (j >= 0 && rank_less(&key, &roster[j])) {
            car_copy(&roster[j + 1], &roster[j]);
            j -= 1;
        }
        car_copy(&roster[j + 1], &key);
        i += 1;
    }
}

const char *handle_rank(Race *race, char **parts, int count) {
    if (!race->initialized) {
        return "ERR STATE";
    }
    int limit = -1;
    if (count == 2) {
        const char *text = parts[1];
        size_t len = strlen(text);
        if (len < 1 || len > 2) {
            return "ERR ARG";
        }
        int value = 0;
        size_t i = 0;
        while (i < len) {
            char ch = text[i];
            if (ch < '0' || ch > '9') {
                return "ERR ARG";
            }
            value = value * 10 + (ch - '0');
            i += 1;
        }
        if (value < 1 || value > 32) {
            return "ERR ARG";
        }
        limit = value;
    } else if (count != 1) {
        return "ERR ARG";
    }
    Car roster[MAX_CARS];
    int total = 0;
    int i = 0;
    while (i < race->car_count) {
        car_copy(&roster[i], &race->cars[i]);
        total += 1;
        i += 1;
    }
    sort_roster(roster, total);
    if (limit >= 0 && limit < total) {
        total = limit;
    }
    printf("RANK %d\n", total);
    i = 0;
    while (i < total) {
        printf("CAR %d %d %s %d %d %d %s\n", i + 1, roster[i].cid,
            roster[i].name, roster[i].pos, roster[i].heat, roster[i].fuel,
            car_status(&roster[i]));
        i += 1;
    }
    return NULL;
}
