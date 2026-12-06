#include "app.h"

#include <stddef.h>

static void sort_totals(CatTotal totals[], int count) {
    int index = 0;
    for (index = 1; index < count; index += 1) {
        CatTotal scratch = totals[index];
        int position = index;
        while (position > 0) {
            bool after = false;
            if (totals[position - 1].total < scratch.total) {
                after = true;
            }
            if (totals[position - 1].total == scratch.total &&
                strcmp(totals[position - 1].cat, scratch.cat) > 0) {
                after = true;
            }
            if (!after) {
                break;
            }
            totals[position] = totals[position - 1];
            position -= 1;
        }
        totals[position] = scratch;
    }
}

void cmd_rank(const Store *store, int argc, char *argv[]) {
    CatTotal totals[CATEGORY_MAX];
    long long limit = 0;
    int count = 0;
    int take = 0;
    int index = 0;
    if (argc != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!parse_count(argv[0], 1, K_LIMIT, &limit)) {
        printf("ERR K\n");
        return;
    }
    count = spend_by_category(store, totals, CATEGORY_MAX);
    sort_totals(totals, count);
    take = (int)limit;
    if (take > count) {
        take = count;
    }
    printf("RANK %d\n", take);
    while (index < take) {
        printf("R %d %s %lld\n", index + 1, totals[index].cat, totals[index].total);
        index += 1;
    }
}
