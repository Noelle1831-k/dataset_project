#include "app.h"

int undo_depth(Store *store) {
    return store->undo_count;
}

int undo_last(Store *store) {
    Frame *frame;
    Lesion *lesion;
    if (store->undo_count == 0) {
        return 0;
    }
    store->undo_count -= 1;
    frame = &store->undo[store->undo_count];
    if (frame->kind == FRAME_UNCREATE) {
        return remove_lesion(store, frame->lid);
    }
    if (frame->kind == FRAME_UNDELETE) {
        Lesion snap = frame->snap;
        if (!add_lesion(store, snap.lid, snap.sid)) {
            return 0;
        }
        lesion = find_lesion(store, snap.lid);
        if (lesion == NULL) {
            return 0;
        }
        lesion->area = snap.area;
        lesion->contrast = snap.contrast;
        lesion->margin = snap.margin;
        lesion->count = snap.count;
        lesion_recompute(lesion);
        return 1;
    }
    if (frame->kind == FRAME_RESTORE) {
        lesion = find_lesion(store, frame->snap.lid);
        if (lesion == NULL) {
            return 0;
        }
        lesion->area = frame->snap.area;
        lesion->contrast = frame->snap.contrast;
        lesion->margin = frame->snap.margin;
        lesion->count = frame->snap.count;
        lesion_recompute(lesion);
        return 1;
    }
    return 0;
}

int cmd_undo(Store *store, char toks[][TOKEN_MAX], int nargs) {
    int count = 0;
    int reverted = 0;
    if (nargs != 1) {
        printf("ERR ARG\n");
        return 1;
    }
    if (!parse_int(toks[0], &count)) {
        printf("ERR ARG\n");
        return 1;
    }
    if (count < 1) {
        printf("ERR RANGE\n");
        return 1;
    }
    while (reverted < count && undo_depth(store) > 0) {
        if (!undo_last(store)) {
            break;
        }
        reverted += 1;
    }
    if (reverted == 0) {
        printf("UNDO 0 none\n");
        return 0;
    }
    printf("UNDO %d %s\n", reverted, reverted == count ? "ok" : "partial");
    return 0;
}

int rollback_to(Store *store, int mark_value) {
    int reverted = 0;
    while (undo_depth(store) > mark_value) {
        if (!undo_last(store)) {
            break;
        }
        reverted += 1;
    }
    return reverted;
}
