#include "app.h"

static int compare_ids(const void *left, const void *right) {
    const Idea *a = (const Idea *)left;
    const Idea *b = (const Idea *)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

int ideas_on_page(Store *store, int page, Idea *output, int capacity) {
    int count = 0;
    for (int i = 0; i < store->idea_count && count < capacity; i += 1) {
        if (!store->ideas[i].active) {
            continue;
        }
        if (page != 0 && store->ideas[i].page != page) {
            continue;
        }
        output[count] = store->ideas[i];
        count += 1;
    }
    qsort(output, (size_t)count, sizeof(Idea), compare_ids);
    return count;
}

static bool matches_text(const Idea *idea, const char *text) {
    if (strstr(idea->label, text) != NULL) {
        return true;
    }
    if (strstr(idea->color, text) != NULL) {
        return true;
    }
    return strstr(idea->kind, text) != NULL;
}

int find_matches(Store *store, int page, const char *text, Idea *matches, int capacity) {
    Idea candidates[IDEA_CAP];
    int count = ideas_on_page(store, page, candidates, IDEA_CAP);
    int found = 0;
    for (int i = 0; i < count && found < capacity; i += 1) {
        if (matches_text(&candidates[i], text)) {
            matches[found] = candidates[i];
            found += 1;
        }
    }
    return found;
}

int inbound_strength(const Store *store, int idea_id) {
    int total = 0;
    for (int i = 0; i < store->link_count; i += 1) {
        if (store->links[i].right != idea_id) {
            continue;
        }
        if (find_idea((Store *)store, store->links[i].left) == NULL) {
            continue;
        }
        total += store->links[i].strength;
    }
    return total;
}

int active_links(const Store *store) {
    int count = 0;
    for (int i = 0; i < store->link_count; i += 1) {
        if (find_idea((Store *)store, store->links[i].left) != NULL
                && find_idea((Store *)store, store->links[i].right) != NULL) {
            count += 1;
        }
    }
    return count;
}

void print_find(Store *store, int page, const char *text) {
    Idea matches[IDEA_CAP];
    int count = find_matches(store, page, text, matches, IDEA_CAP);
    printf("FIND %d\n", count);
    for (int i = 0; i < count; i += 1) {
        printf("ITEM %d %s\n", matches[i].id, matches[i].label);
    }
}
