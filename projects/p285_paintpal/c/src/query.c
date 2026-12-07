#include "app.h"

static void pp_print_item(const Item *item) {
    printf("%s %d %d %d %d %d %s %s %d %d %s\n", item->id, item->layer,
           item->x, item->y, item->w, item->h, item->color, item->brush,
           item->size, item->opacity, item->blend);
}

static void pp_query_list(Store *state, char **args, int count) {
    int layer = 0;
    int low = 0;
    int high = 0;
    int i = 0;
    int matches = 0;
    char blend[PP_NAME_SIZE];
    const char *err = NULL;
    const Item *items[PP_MAX_ITEMS];
    const Item *selected[PP_MAX_ITEMS];
    if (count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!pp_parse_filter_layer(args[0], &layer, &err)) {
        printf("%s\n", err);
        return;
    }
    if (!pp_parse_filter_blend(args[1], blend, &err)) {
        printf("%s\n", err);
        return;
    }
    if (!pp_int_in(args[2], 0, 100, &low, &err)) {
        printf("%s\n", err);
        return;
    }
    if (!pp_int_in(args[3], 0, 100, &high, &err)) {
        printf("%s\n", err);
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    count = pp_collect_sorted(state, items, PP_MAX_ITEMS);
    for (i = 0; i < count; i += 1) {
        const Item *item = items[i];
        if (layer >= 0 && item->layer != layer) {
            continue;
        }
        if (strcmp(blend, "ALL") != 0 && strcmp(item->blend, blend) != 0) {
            continue;
        }
        if (item->opacity < low || item->opacity > high) {
            continue;
        }
        selected[matches] = item;
        matches += 1;
    }
    printf("%d\n", matches);
    for (i = 0; i < matches; i += 1) {
        pp_print_item(selected[i]);
    }
}

static void pp_query_top(Store *state, char **args, int count) {
    int k = 0;
    int layer = 0;
    int i = 0;
    int found = 0;
    const char *err = NULL;
    RankEntry values[PP_MAX_ITEMS];
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(args[0], "area") != 0 && strcmp(args[0], "weight") != 0 &&
        strcmp(args[0], "opacity") != 0 && strcmp(args[0], "size") != 0) {
        printf("ERR VALUE\n");
        return;
    }
    if (!pp_int_in(args[1], 1, 100, &k, &err)) {
        printf("%s\n", err);
        return;
    }
    if (!pp_parse_filter_layer(args[2], &layer, &err)) {
        printf("%s\n", err);
        return;
    }
    found = pp_top_items(state, args[0], k, layer, values, PP_MAX_ITEMS);
    printf("%d\n", found);
    for (i = 0; i < found; i += 1) {
        printf("%d %s %lld\n", i + 1, values[i].item->id, values[i].value);
    }
}

void pp_query(Store *state, char **args, int count) {
    if (count == 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(args[0], "LIST") == 0) {
        pp_query_list(state, args + 1, count - 1);
        return;
    }
    if (strcmp(args[0], "TOP") == 0) {
        pp_query_top(state, args + 1, count - 1);
        return;
    }
    printf("ERR SYNTAX\n");
}
