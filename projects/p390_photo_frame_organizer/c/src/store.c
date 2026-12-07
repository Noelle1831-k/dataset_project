#include "app.h"

void store_init(Store *store) {
    store->orderCount = 0;
    store->catCount = 0;
    store->photoCount = 0;
    store->tagsTotal = 0;
    store->applied = 0;
    for (int i = 0; i < MAX_FRAMES; i += 1) {
        store->frames[i].active = 0;
        store->frames[i].tagCount = 0;
    }
    for (int i = 0; i < MAX_CATS; i += 1) {
        store->cats[i].active = 0;
        store->cats[i].frames = 0;
    }
    for (int i = 0; i < MAX_PHOTOS; i += 1) {
        store->photos[i].active = 0;
    }
}

int find_frame(Store *store, const char *fid) {
    for (int i = 0; i < MAX_FRAMES; i += 1) {
        if (!store->frames[i].active) {
            continue;
        }
        if (strcmp(store->frames[i].fid, fid) == 0) {
            return i;
        }
    }
    return -1;
}

int find_category(Store *store, const char *name) {
    for (int i = 0; i < store->catCount; i += 1) {
        if (strcmp(store->cats[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int frame_has_tag(const Frame *frame, const char *tag) {
    for (int i = 0; i < frame->tagCount; i += 1) {
        if (strcmp(frame->tags[i], tag) == 0) {
            return 1;
        }
    }
    return 0;
}

int frame_add_tag(Frame *frame, const char *tag) {
    if (frame_has_tag(frame, tag)) {
        return 0;
    }
    if (frame->tagCount >= MAX_FRAME_TAGS) {
        return 0;
    }
    copy_field(frame->tags[frame->tagCount], tag, FIELD_LEN);
    frame->tagCount += 1;
    return 1;
}

int frame_drop_tag(Frame *frame, const char *tag) {
    if (!frame_has_tag(frame, tag)) {
        return 0;
    }
    int kept = 0;
    for (int i = 0; i < frame->tagCount; i += 1) {
        if (strcmp(frame->tags[i], tag) != 0) {
            if (kept != i) {
                copy_field(frame->tags[kept], frame->tags[i], FIELD_LEN);
            }
            kept += 1;
        }
    }
    frame->tagCount = kept;
    return 1;
}

int put_frame(Store *store, const Frame *frame) {
    if (find_frame(store, frame->fid) != -1) {
        return 0;
    }
    if (store->orderCount >= MAX_FRAMES) {
        return 0;
    }
    int slot = -1;
    for (int i = 0; i < MAX_FRAMES; i += 1) {
        if (!store->frames[i].active) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        return 0;
    }
    store->frames[slot] = *frame;
    store->frames[slot].active = 1;
    store->order[store->orderCount] = slot;
    store->orderCount += 1;
    int cat = find_category(store, frame->category);
    if (cat != -1) {
        store->cats[cat].frames += 1;
    }
    return 1;
}

int remove_frame(Store *store, const char *fid, Frame *out) {
    int slot = find_frame(store, fid);
    if (slot == -1) {
        return 0;
    }
    *out = store->frames[slot];
    store->frames[slot].active = 0;
    int write = 0;
    for (int i = 0; i < store->orderCount; i += 1) {
        if (store->order[i] != slot) {
            store->order[write] = store->order[i];
            write += 1;
        }
    }
    store->orderCount = write;
    int cat = find_category(store, out->category);
    if (cat != -1 && store->cats[cat].frames > 0) {
        store->cats[cat].frames -= 1;
    }
    store->tagsTotal -= (long long)out->tagCount;
    return 1;
}

int put_category(Store *store, const Category *category) {
    if (find_category(store, category->name) != -1) {
        return 0;
    }
    if (store->catCount >= MAX_CATS) {
        return 0;
    }
    store->cats[store->catCount] = *category;
    store->cats[store->catCount].active = 1;
    store->catCount += 1;
    return 1;
}

int remove_category(Store *store, const char *name, Category *out) {
    int slot = find_category(store, name);
    if (slot == -1) {
        return 0;
    }
    *out = store->cats[slot];
    for (int i = slot; i + 1 < store->catCount; i += 1) {
        store->cats[i] = store->cats[i + 1];
    }
    store->catCount -= 1;
    return 1;
}

int photo_find(Store *store, const char *photo) {
    for (int i = 0; i < store->photoCount; i += 1) {
        if (!store->photos[i].active) {
            continue;
        }
        if (strcmp(store->photos[i].photo, photo) == 0) {
            return i;
        }
    }
    return -1;
}

void photo_set(Store *store, const char *photo, const char *fid) {
    int slot = photo_find(store, photo);
    if (slot != -1) {
        copy_field(store->photos[slot].fid, fid, FIELD_LEN);
        return;
    }
    if (store->photoCount >= MAX_PHOTOS) {
        return;
    }
    slot = store->photoCount;
    copy_field(store->photos[slot].photo, photo, FIELD_LEN);
    copy_field(store->photos[slot].fid, fid, FIELD_LEN);
    store->photos[slot].active = 1;
    store->photoCount += 1;
}

void photo_clear(Store *store, const char *photo) {
    int slot = photo_find(store, photo);
    if (slot != -1) {
        store->photos[slot].active = 0;
    }
}
