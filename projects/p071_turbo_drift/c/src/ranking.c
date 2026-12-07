#include "app.h"

int comes_first(const Car *left, const Car *right) {
    if (left->best != right->best) {
        return left->best > right->best;
    }
    return strcmp(left->id, right->id) < 0;
}

void ranked_cars(const Store *store, Car *out, int *count) {
    int total = 0;
    ordered_cars(store, out, &total);
    for (int i = 1; i < total; ++i) {
        Car key = out[i];
        int pos = i;
        while (pos > 0 && comes_first(&key, &out[pos - 1])) {
            out[pos] = out[pos - 1];
            pos -= 1;
        }
        out[pos] = key;
    }
    *count = total;
}

int top_lines(const Store *store, char lines[3][TEXT_LEN]) {
    Car ranked[MAX_CARS];
    int count = 0;
    ranked_cars(store, ranked, &count);
    int limit = count < 3 ? count : 3;
    for (int i = 0; i < limit; ++i) {
        Car *car = &ranked[i];
        snprintf(lines[i], TEXT_LEN, "TOP rank=%d id=%s best=%d runs=%d",
                 i + 1, car->id, car->best, car->runs);
    }
    return limit;
}
