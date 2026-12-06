#include "app.h"

static void push_frame(Store *store, int kind, const Lesion *snap, const char *lid) {
    Frame *frame;
    if (store->undo_count >= MAX_UNDO) {
        return;
    }
    frame = &store->undo[store->undo_count];
    frame->kind = kind;
    copy_id(frame->lid, lid);
    if (snap != NULL) {
        lesion_snapshot(snap, &frame->snap);
    }
    store->undo_count += 1;
}

int cmd_study(Store *store, char toks[][TOKEN_MAX], int nargs) {
    int age = 0;
    if (nargs != 4) {
        printf("ERR ARG\n");
        return 1;
    }
    if (!parse_int(toks[2], &age)) {
        printf("ERR ARG\n");
        return 1;
    }
    if (!valid_modality(toks[1])) {
        printf("ERR SYNTAX\n");
        return 1;
    }
    if (age < AGE_MIN || age > AGE_MAX) {
        printf("ERR RANGE\n");
        return 1;
    }
    if (find_study(store, toks[0]) != NULL) {
        printf("ERR DUP_ID\n");
        return 1;
    }
    add_study(store, toks[0], toks[1], age, toks[3]);
    printf("OK STUDY %s\n", toks[0]);
    return 0;
}

int cmd_lesion(Store *store, char toks[][TOKEN_MAX], int nargs) {
    int nums[4];
    Lesion *lesion;
    int i = 0;
    if (nargs != 6) {
        printf("ERR ARG\n");
        return 1;
    }
    while (i < 4) {
        if (!parse_int(toks[i + 2], &nums[i])) {
            printf("ERR ARG\n");
            return 1;
        }
        i += 1;
    }
    if (find_study(store, toks[1]) == NULL) {
        printf("ERR NO_STUDY\n");
        return 1;
    }
    if (find_lesion(store, toks[0]) != NULL) {
        printf("ERR DUP_ID\n");
        return 1;
    }
    if (nums[0] < AREA_MIN || nums[0] > AREA_MAX || nums[3] < COUNT_MIN || nums[3] > COUNT_MAX) {
        printf("ERR RANGE\n");
        return 1;
    }
    if (nums[1] < BP_MIN || nums[1] > BP_MAX || nums[2] < BP_MIN || nums[2] > BP_MAX) {
        printf("ERR RANGE\n");
        return 1;
    }
    add_lesion(store, toks[0], toks[1]);
    lesion = find_lesion(store, toks[0]);
    if (lesion == NULL) {
        printf("ERR OVERFLOW\n");
        return 1;
    }
    lesion->area = nums[0];
    lesion->contrast = nums[1];
    lesion->margin = nums[2];
    lesion->count = nums[3];
    lesion_recompute(lesion);
    push_frame(store, FRAME_UNCREATE, NULL, toks[0]);
    printf("OK LESION %s\n", toks[0]);
    return 0;
}

int cmd_measure(Store *store, char toks[][TOKEN_MAX], int nargs) {
    int da = 0;
    int dc = 0;
    Lesion *lesion;
    if (nargs != 3) {
        printf("ERR ARG\n");
        return 1;
    }
    if (!parse_int(toks[1], &da) || !parse_int(toks[2], &dc)) {
        printf("ERR ARG\n");
        return 1;
    }
    lesion = find_lesion(store, toks[0]);
    if (lesion == NULL) {
        printf("ERR NO_LESION\n");
        return 1;
    }
    push_frame(store, FRAME_RESTORE, lesion, toks[0]);
    lesion->area = clamp_value(lesion->area + da, AREA_MIN, AREA_MAX);
    lesion->contrast = clamp_value(lesion->contrast + dc, BP_MIN, BP_MAX);
    lesion_recompute(lesion);
    printf("OK MEASURE %s %d\n", lesion->lid, lesion->sev_bp);
    return 0;
}

int cmd_update(Store *store, char toks[][TOKEN_MAX], int nargs) {
    int value = 0;
    Lesion *lesion;
    if (nargs != 3) {
        printf("ERR ARG\n");
        return 1;
    }
    if (!parse_int(toks[2], &value)) {
        printf("ERR ARG\n");
        return 1;
    }
    if (!valid_field(toks[1])) {
        printf("ERR SYNTAX\n");
        return 1;
    }
    lesion = find_lesion(store, toks[0]);
    if (lesion == NULL) {
        printf("ERR NO_LESION\n");
        return 1;
    }
    push_frame(store, FRAME_RESTORE, lesion, toks[0]);
    if (strcmp(toks[1], "area") == 0) {
        lesion->area = clamp_value(value, AREA_MIN, AREA_MAX);
    } else if (strcmp(toks[1], "contrast") == 0) {
        lesion->contrast = clamp_value(value, BP_MIN, BP_MAX);
    } else if (strcmp(toks[1], "margin") == 0) {
        lesion->margin = clamp_value(value, BP_MIN, BP_MAX);
    } else {
        lesion->count = clamp_value(value, COUNT_MIN, COUNT_MAX);
    }
    lesion_recompute(lesion);
    printf("OK UPDATE %s %s\n", toks[0], toks[1]);
    return 0;
}

int cmd_delete(Store *store, char toks[][TOKEN_MAX], int nargs) {
    Lesion *lesion;
    Lesion snap;
    if (nargs != 1) {
        printf("ERR ARG\n");
        return 1;
    }
    lesion = find_lesion(store, toks[0]);
    if (lesion == NULL) {
        printf("ERR NO_LESION\n");
        return 1;
    }
    lesion_snapshot(lesion, &snap);
    push_frame(store, FRAME_UNDELETE, &snap, toks[0]);
    remove_lesion(store, toks[0]);
    printf("OK DELETE %s\n", toks[0]);
    return 0;
}
