#include "app.h"

int query_matches(const Profile *profile, const char *mode) {
    if (strcmp(mode, "all") == 0) {
        return 1;
    }
    if (strcmp(mode, "clean") == 0) {
        return profile->noambig == 1;
    }
    int bit = 0;
    if (strcmp(mode, "u") == 0) {
        bit = 1;
    } else if (strcmp(mode, "l") == 0) {
        bit = 2;
    } else if (strcmp(mode, "d") == 0) {
        bit = 4;
    } else if (strcmp(mode, "s") == 0) {
        bit = 8;
    }
    return bit != 0 && (profile->classes & bit) != 0;
}

static int compare_name(const void *left, const void *right) {
    const Profile *a = (const Profile *)left;
    const Profile *b = (const Profile *)right;
    return strcmp(a->name, b->name);
}

int query_filtered(Store *store, const char *mode, Profile out[MAX_PROFILES]) {
    int count = 0;
    int index = 0;
    while (index < store->count) {
        if (query_matches(&store->profiles[index], mode)) {
            out[count] = store->profiles[index];
            count += 1;
        }
        index += 1;
    }
    qsort(out, (size_t)count, sizeof(Profile), compare_name);
    return count;
}

void format_item(const Profile *profile, char *out) {
    char classes[8];
    classes_text(profile->classes, classes);
    snprintf(out, MAX_TOKEN, "ITEM %s %d %s %d",
             profile->name, profile->length, classes, profile->noambig);
}
