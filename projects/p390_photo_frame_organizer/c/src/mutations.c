#include "app.h"

void cmd_add_frame(Store *store, History *history, const char *fid, const char *name, const char *category, int width, int height, int rating) {
    if (!is_lower_ident(fid) || !is_lower_ident(name)) {
        print_err("SYNTAX");
        return;
    }
    if (!is_lower_ident(category)) {
        print_err("SYNTAX");
        return;
    }
    if (find_frame(store, fid) != -1) {
        print_err("DUP_ID");
        return;
    }
    if (find_category(store, category) == -1) {
        print_err("NO_CAT");
        return;
    }
    Frame frame;
    memset(&frame, 0, sizeof(frame));
    copy_field(frame.fid, fid, FIELD_LEN);
    copy_field(frame.name, name, FIELD_LEN);
    copy_field(frame.category, category, FIELD_LEN);
    frame.width = width;
    frame.height = height;
    frame.rating = rating;
    if (!put_frame(store, &frame)) {
        print_err("CAPACITY");
        return;
    }
    history_record(history, "FRAME", fid, "-", 0);
    printf("OK FRAME %s\n", fid);
}

void cmd_add_category(Store *store, History *history, const char *name, const char *theme) {
    if (!is_lower_ident(name) || !is_lower_ident(theme)) {
        print_err("SYNTAX");
        return;
    }
    if (find_category(store, name) != -1) {
        print_err("DUP_CAT");
        return;
    }
    Category category;
    memset(&category, 0, sizeof(category));
    copy_field(category.name, name, FIELD_LEN);
    copy_field(category.theme, theme, FIELD_LEN);
    if (!put_category(store, &category)) {
        print_err("CAPACITY");
        return;
    }
    history_record(history, "CATEGORY", name, theme, 0);
    printf("OK CATEGORY %s\n", name);
}

void cmd_add_tag(Store *store, History *history, const char *fid, const char *tag) {
    if (!is_lower_ident(fid) || !is_lower_ident(tag)) {
        print_err("SYNTAX");
        return;
    }
    int slot = find_frame(store, fid);
    if (slot == -1) {
        print_err("NO_FRAME");
        return;
    }
    if (frame_has_tag(&store->frames[slot], tag)) {
        printf("TAG EXISTS %s %s\n", fid, tag);
        return;
    }
    frame_add_tag(&store->frames[slot], tag);
    store->tagsTotal += 1;
    history_record(history, "TAG", fid, tag, 0);
    printf("TAG %s %s\n", fid, tag);
}

void cmd_update_rating(Store *store, History *history, const char *fid, int rating) {
    if (!is_lower_ident(fid)) {
        print_err("SYNTAX");
        return;
    }
    int slot = find_frame(store, fid);
    if (slot == -1) {
        print_err("NO_FRAME");
        return;
    }
    int old = store->frames[slot].rating;
    store->frames[slot].rating = rating;
    char oldText[FIELD_LEN];
    snprintf(oldText, sizeof(oldText), "%d", old);
    history_record(history, "UPDATE", fid, oldText, (long long)rating);
    printf("UPDATED %s %d\n", fid, rating);
}

void cmd_delete_frame(Store *store, History *history, const char *fid) {
    if (!is_lower_ident(fid)) {
        print_err("SYNTAX");
        return;
    }
    Frame removed;
    memset(&removed, 0, sizeof(removed));
    if (!remove_frame(store, fid, &removed)) {
        print_err("NO_FRAME");
        return;
    }
    char ratingText[FIELD_LEN];
    snprintf(ratingText, sizeof(ratingText), "%d", removed.rating);
    int index = history_record(history, "DELETE", fid, ratingText, (long long)removed.tagCount);
    history_attach_frame(history, index, &removed);
    printf("DELETED %s\n", fid);
}

void cmd_apply_frame(Store *store, History *history, const char *photo, const char *fid) {
    if (!is_lower_ident(photo) || !is_lower_ident(fid)) {
        print_err("SYNTAX");
        return;
    }
    if (find_frame(store, fid) == -1) {
        print_err("NO_FRAME");
        return;
    }
    int hasPrev = 0;
    char previous[FIELD_LEN];
    previous[0] = '\0';
    int slot = photo_find(store, photo);
    if (slot != -1) {
        hasPrev = 1;
        copy_field(previous, store->photos[slot].fid, FIELD_LEN);
    }
    photo_set(store, photo, fid);
    store->applied += 1;
    int index = history_record(history, "APPLY", photo, fid, 0);
    history_attach_prev(history, index, hasPrev, previous);
    printf("APPLIED %s %s\n", photo, fid);
}

void cmd_undo(Store *store, History *history) {
    Entry entry;
    if (!history_pop(history, &entry)) {
        print_err("NO_HISTORY");
        return;
    }
    if (strcmp(entry.kind, "FRAME") == 0) {
        Frame discarded;
        memset(&discarded, 0, sizeof(discarded));
        remove_frame(store, entry.a, &discarded);
    } else if (strcmp(entry.kind, "CATEGORY") == 0) {
        Category discarded;
        memset(&discarded, 0, sizeof(discarded));
        remove_category(store, entry.a, &discarded);
    } else if (strcmp(entry.kind, "TAG") == 0) {
        int slot = find_frame(store, entry.a);
        if (slot != -1 && frame_drop_tag(&store->frames[slot], entry.b)) {
            store->tagsTotal -= 1;
        }
    } else if (strcmp(entry.kind, "UPDATE") == 0) {
        int slot = find_frame(store, entry.a);
        if (slot != -1) {
            store->frames[slot].rating = atoi(entry.b);
        }
    } else if (strcmp(entry.kind, "DELETE") == 0) {
        if (entry.hasSnap && find_frame(store, entry.snap.fid) == -1) {
            put_frame(store, &entry.snap);
            store->tagsTotal += (long long)entry.snap.tagCount;
        }
    } else if (strcmp(entry.kind, "APPLY") == 0) {
        if (store->applied > 0) {
            store->applied -= 1;
        }
        if (!entry.hasPrev) {
            photo_clear(store, entry.a);
        } else {
            photo_set(store, entry.a, entry.prevPhoto);
        }
    } else {
        print_err("NO_HISTORY");
        return;
    }
    printf("UNDO OK %s\n", entry.kind);
}
