#include "app.h"

void cmd_list(Garage *garage, const ArgList *args, Buffer *out) {
    if (args->count > 1) {
        buffer_append(out, "ERR BAD_ARG");
        return;
    }
    const char *wanted = "";
    if (args->count == 1) {
        if (!valid_class(args->items[0])) {
            buffer_append(out, "ERR BAD_CLASS");
            return;
        }
        wanted = args->items[0];
    }
    Car *ptrs[MAX_CARS];
    size_t cars = garage_sorted_cars(garage, ptrs, MAX_CARS);
    size_t listed = 0;
    size_t i = 0;
    while (i < cars) {
        Car *car = ptrs[i];
        i += 1;
        if (wanted[0] != '\0' && strcmp(car->klass, wanted) != 0) {
            continue;
        }
        if (listed > 0) {
            buffer_append(out, "\n");
        }
        buffer_appendf(out, "%s %s p=%lld g=%lld w=%lld lvl=%lld slots=%lld",
                       car->id, car->klass, car->power, car->grip, car->weight,
                       car->level, car->slots);
        listed += 1;
    }
    if (listed > 0) {
        buffer_append(out, "\n");
    }
    buffer_appendf(out, "END LIST %zu", listed);
}
