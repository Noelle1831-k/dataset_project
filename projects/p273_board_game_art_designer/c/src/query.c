#include "app.h"

int asset_score(const Asset *asset) {
    return asset->complexity * 100 + asset->palette * 10 + asset->layer * 5;
}

static void print_asset(const Asset *asset) {
    printf("ASSET %d %s %s %d %d %d %d\n", asset->id, asset->kind, asset->name,
           asset->palette, asset->complexity, asset->layer,
           asset_score(asset));
}

bool asset_matches(const Asset *asset, const char *kind, int low, int high) {
    if (strcmp(kind, "all") != 0 && strcmp(asset->kind, kind) != 0) {
        return false;
    }
    if (asset->complexity < low) {
        return false;
    }
    if (asset->layer > high) {
        return false;
    }
    return true;
}

int asset_compare_values(const void *left, const void *right) {
    const Asset *a = (const Asset *)left;
    const Asset *b = (const Asset *)right;
    int score_a = asset_score(a);
    int score_b = asset_score(b);
    if (score_a != score_b) {
        return score_b - score_a;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void query_assets(State *store, const Tokens *tokens) {
    QueryArgs args;
    const char *error = parse_query(tokens, &args);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    Asset selected[MAX_ASSETS];
    int count = 0;
    for (int i = 0; i < store->count; ++i) {
        if (asset_matches(&store->items[i], args.kind, args.low, args.high)) {
            selected[count] = store->items[i];
            count += 1;
        }
    }
    qsort(selected, (size_t)count, sizeof(Asset), asset_compare_values);
    printf("OK %d\n", count);
    for (int i = 0; i < count; ++i) {
        print_asset(&selected[i]);
    }
}
