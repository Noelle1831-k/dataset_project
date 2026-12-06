#include "app.h"

long long score(const Trip *trip) {
    long long total = trip->rating * 10;
    total += trip->days * 2;
    total += trip->cost / 1000;
    return total;
}

static int outranks(const Trip *left, const Trip *right) {
    long long left_score = score(left);
    long long right_score = score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return strcmp(left->id, right->id) < 0;
}

int ranked(Store *store, Trip *out, int max) {
    int total = store_ordered(store, out, max);
    int i = 1;
    while (i < total) {
        Trip probe = out[i];
        int j = i - 1;
        while (j >= 0 && outranks(&probe, &out[j])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = probe;
        i += 1;
    }
    return total;
}

void handle_rank(Store *store, char tokens[][TOKEN_LEN], int count) {
    char (*argv)[TOKEN_LEN] = tokens + 1;
    int argc = count - 1;
    if (argc != 1) {
        print_error(ERR_SYNTAX);
        return;
    }
    long long limit = 0;
    if (!parse_int(argv[0], &limit)) {
        print_error(ERR_SYNTAX);
        return;
    }
    if (limit < 1 || limit > 1000) {
        print_error(ERR_RANGE);
        return;
    }
    Trip ordered[MAX_TRIPS];
    int total = ranked(store, ordered, MAX_TRIPS);
    int take = total;
    if (limit < take) {
        take = (int)limit;
    }
    printf("RANK %d\n", take);
    int index = 0;
    while (index < take) {
        printf("R %d %s %lld\n", index + 1, ordered[index].id, score(&ordered[index]));
        index += 1;
    }
}
