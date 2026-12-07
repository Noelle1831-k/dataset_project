#include "app.h"

void rank_assets(State *store, const Tokens *tokens) {
    RankArgs args;
    const char *error = parse_rank(tokens, &args);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    Asset selected[MAX_ASSETS];
    int count = 0;
    for (int i = 0; i < store->count; ++i) {
        const Asset *asset = &store->items[i];
        if (strcmp(args.kind, "all") == 0 || strcmp(asset->kind, args.kind) == 0) {
            selected[count] = *asset;
            count += 1;
        }
    }
    qsort(selected, (size_t)count, sizeof(Asset), asset_compare_values);
    int shown = count;
    if (shown > args.limit) {
        shown = args.limit;
    }
    printf("OK %d\n", shown);
    for (int i = 0; i < shown; ++i) {
        printf("RANK %d %d %d\n", i + 1, selected[i].id,
               asset_score(&selected[i]));
    }
}
