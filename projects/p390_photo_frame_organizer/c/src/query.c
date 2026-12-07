#include "app.h"

int frame_matches(const Frame *frame, const char *category, int minRating, const char *tag) {
    if (strcmp(category, "*") != 0 && strcmp(frame->category, category) != 0) {
        return 0;
    }
    if (frame->rating < minRating) {
        return 0;
    }
    if (strcmp(tag, "-") != 0 && !frame_has_tag(frame, tag)) {
        return 0;
    }
    return 1;
}

int frame_compare(const Frame *a, const Frame *b) {
    if (a->rating > b->rating) {
        return -1;
    }
    if (a->rating < b->rating) {
        return 1;
    }
    int order = strcmp(a->fid, b->fid);
    if (order < 0) {
        return -1;
    }
    if (order > 0) {
        return 1;
    }
    return 0;
}

static int collect_sorted(Store *store, int *slots, int (*keep)(const Frame *, const void *), const void *ctx) {
    int count = 0;
    for (int i = 0; i < store->orderCount; i += 1) {
        int slot = store->order[i];
        if (keep(&store->frames[slot], ctx)) {
            slots[count] = slot;
            count += 1;
        }
    }
    for (int i = 0; i < count; i += 1) {
        int best = i;
        for (int j = i + 1; j < count; j += 1) {
            if (frame_compare(&store->frames[slots[j]], &store->frames[slots[best]]) < 0) {
                best = j;
            }
        }
        if (best != i) {
            int tmp = slots[i];
            slots[i] = slots[best];
            slots[best] = tmp;
        }
    }
    return count;
}

typedef struct {
    const char *category;
    int minRating;
    const char *tag;
} SearchFilter;

static int keep_search(const Frame *frame, const void *ctx) {
    const SearchFilter *filter = (const SearchFilter *)ctx;
    return frame_matches(frame, filter->category, filter->minRating, filter->tag);
}

typedef struct {
    const char *category;
} CategoryFilter;

static int keep_category(const Frame *frame, const void *ctx) {
    const CategoryFilter *filter = (const CategoryFilter *)ctx;
    return strcmp(frame->category, filter->category) == 0;
}

typedef struct {
    const char *tag;
} TagFilter;

static int keep_tag(const Frame *frame, const void *ctx) {
    const TagFilter *filter = (const TagFilter *)ctx;
    return frame_has_tag(frame, filter->tag);
}

int slots_buffer[MAX_FRAMES];
int id_buffer[MAX_FRAMES];

void cmd_search(Store *store, const char *category, int minRating, const char *tag) {
    if (strcmp(category, "*") != 0 && !is_lower_ident(category)) {
        print_err("SYNTAX");
        return;
    }
    if (strcmp(tag, "-") != 0 && !is_lower_ident(tag)) {
        print_err("SYNTAX");
        return;
    }
    SearchFilter filter;
    filter.category = category;
    filter.minRating = minRating;
    filter.tag = tag;
    int count = collect_sorted(store, slots_buffer, keep_search, &filter);
    printf("FOUND %d\n", count);
    for (int i = 0; i < count; i += 1) {
        Frame *frame = &store->frames[slots_buffer[i]];
        printf("FRAME %s %s %s %d\n", frame->fid, frame->name, frame->category, frame->rating);
    }
}

void cmd_catlist(Store *store, const char *category) {
    if (!is_lower_ident(category)) {
        print_err("SYNTAX");
        return;
    }
    CategoryFilter filter;
    filter.category = category;
    int count = collect_sorted(store, slots_buffer, keep_category, &filter);
    printf("CATLIST %d\n", count);
    for (int i = 0; i < count; i += 1) {
        Frame *frame = &store->frames[slots_buffer[i]];
        printf("CAT %s %s %d\n", category, frame->fid, frame->rating);
    }
}

void cmd_tagscan(Store *store, const char *tag) {
    if (!is_lower_ident(tag)) {
        print_err("SYNTAX");
        return;
    }
    TagFilter filter;
    filter.tag = tag;
    int found = 0;
    for (int i = 0; i < store->orderCount; i += 1) {
        int slot = store->order[i];
        if (keep_tag(&store->frames[slot], &filter)) {
            id_buffer[found] = slot;
            found += 1;
        }
    }
    for (int i = 0; i < found; i += 1) {
        int best = i;
        for (int j = i + 1; j < found; j += 1) {
            int cmp = strcmp(store->frames[id_buffer[j]].fid, store->frames[id_buffer[best]].fid);
            if (cmp < 0) {
                best = j;
            }
        }
        if (best != i) {
            int tmp = id_buffer[i];
            id_buffer[i] = id_buffer[best];
            id_buffer[best] = tmp;
        }
    }
    printf("TAGSCAN %d\n", found);
    for (int i = 0; i < found; i += 1) {
        printf("TAGGED %s %s\n", tag, store->frames[id_buffer[i]].fid);
    }
}

void cmd_photo(Store *store, const char *photo) {
    if (!is_lower_ident(photo)) {
        print_err("SYNTAX");
        return;
    }
    int slot = photo_find(store, photo);
    if (slot != -1) {
        printf("PHOTO %s %s\n", photo, store->photos[slot].fid);
        return;
    }
    print_err("NO_PHOTO");
}
