#include "app.h"

void format_trip(const Trip *trip, char *out, size_t size) {
    snprintf(out, size, "TRIP %s %s %lld %lld %lld %lld",
             trip->id, trip->dest, trip->year, trip->days,
             trip->rating, trip->cost);
}

ErrCode parse_filter(char tokens[][TOKEN_LEN], int count, int *mode, long long *value) {
    *mode = 0;
    *value = 0;
    if (count == 0) {
        return ERR_NONE;
    }
    if (count != 2) {
        return ERR_SYNTAX;
    }
    if (strcmp(tokens[0], "YEAR") != 0 && strcmp(tokens[0], "RATING") != 0) {
        return ERR_ARG;
    }
    long long parsed = 0;
    if (!parse_int(tokens[1], &parsed)) {
        return ERR_SYNTAX;
    }
    if (strcmp(tokens[0], "YEAR") == 0) {
        if (!in_bounds("year", parsed)) {
            return ERR_DOMAIN;
        }
        *mode = 1;
    } else {
        if (!in_bounds("rating", parsed)) {
            return ERR_DOMAIN;
        }
        *mode = 2;
    }
    *value = parsed;
    return ERR_NONE;
}

static int matches_trip(const Trip *trip, int mode, long long value) {
    if (mode == 1) {
        return trip->year == value;
    }
    if (mode == 2) {
        return trip->rating >= value;
    }
    return 1;
}

int select_trips(Store *store, int mode, long long value, Trip *out, int max) {
    Trip ordered[MAX_TRIPS];
    int total = store_ordered(store, ordered, MAX_TRIPS);
    int chosen = 0;
    int index = 0;
    while (index < total) {
        if (matches_trip(&ordered[index], mode, value) && chosen < max) {
            out[chosen] = ordered[index];
            chosen += 1;
        }
        index += 1;
    }
    return chosen;
}

void handle_list(Store *store, char tokens[][TOKEN_LEN], int count) {
    char (*argv)[TOKEN_LEN] = tokens + 1;
    int argc = count - 1;
    int mode = 0;
    long long value = 0;
    ErrCode code = parse_filter(argv, argc, &mode, &value);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    Trip chosen[MAX_TRIPS];
    int total = select_trips(store, mode, value, chosen, MAX_TRIPS);
    printf("LIST %d\n", total);
    int index = 0;
    while (index < total) {
        char line[128];
        format_trip(&chosen[index], line, sizeof(line));
        printf("%s\n", line);
        index += 1;
    }
}
