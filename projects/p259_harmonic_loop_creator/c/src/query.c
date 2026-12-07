#include "app.h"

void cmd_list(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    int low = 0;
    int high = 0;
    if (!parse_int(tokens[1], 0, 63, &low) || !parse_int(tokens[2], 0, 63, &high)) {
        printf("ERR RANGE\n");
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    int first = low;
    int last = high < store->count ? high : store->count - 1;
    int rows = last >= first ? last - first + 1 : 0;
    printf("LIST %d\n", rows);
    int index = first;
    while (index <= last) {
        Step *step = &store->steps[index];
        printf("%d %s %s %s %d %d\n", index, step->id, note_name(step->root, store->shift),
               step->quality, step->beats, step->velocity);
        index += 1;
    }
    printf("END\n");
}
