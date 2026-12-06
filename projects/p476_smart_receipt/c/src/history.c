#include "app.h"

static void push_frame(History *history, const Frame *frame) {
    if (history->frames == NULL || history->capacity <= 0) {
        return;
    }
    if (history->count >= history->capacity) {
        int keep = history->capacity - 1;
        memmove(history->frames, history->frames + 1,
                sizeof(Frame) * (size_t)keep);
        history->count = keep;
    }
    history->frames[history->count] = *frame;
    history->count++;
}

static const char *op_name(int op) {
    if (op == OP_ADD) {
        return "ADD";
    }
    if (op == OP_UPD) {
        return "UPD";
    }
    return "DEL";
}

void history_init(History *history) {
    history->count = 0;
    history->capacity = HISTORY_LIMIT;
    history->frames = (Frame *)malloc(sizeof(Frame) * HISTORY_LIMIT);
    if (history->frames == NULL) {
        history->capacity = 0;
    }
}

void history_free(History *history) {
    free(history->frames);
    history->frames = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_record_add(History *history, const Receipt *receipt) {
    Frame frame;
    frame.op = OP_ADD;
    strcpy(frame.rid, receipt->rid);
    frame.field = FIELD_NONE;
    frame.old_num = 0;
    frame.old_text[0] = '\0';
    frame.snap = *receipt;
    push_frame(history, &frame);
}

void history_record_upd(History *history, const Receipt *receipt, int field) {
    Frame frame;
    frame.op = OP_UPD;
    strcpy(frame.rid, receipt->rid);
    frame.field = field;
    frame.old_num = 0;
    frame.old_text[0] = '\0';
    if (field == FIELD_AMOUNT) {
        frame.old_num = receipt->amount;
    } else if (field == FIELD_DATE) {
        frame.old_num = receipt->date;
    } else if (field == FIELD_MERCHANT) {
        strcpy(frame.old_text, receipt->merchant);
    } else {
        strcpy(frame.old_text, receipt->category);
    }
    frame.snap = *receipt;
    push_frame(history, &frame);
}

void history_record_del(History *history, const Receipt *receipt) {
    Frame frame;
    frame.op = OP_DEL;
    strcpy(frame.rid, receipt->rid);
    frame.field = FIELD_NONE;
    frame.old_num = 0;
    frame.old_text[0] = '\0';
    frame.snap = *receipt;
    push_frame(history, &frame);
}

void history_undo(History *history, Store *store) {
    if (history->count <= 0) {
        printf("ERR UNDO\n");
        return;
    }
    history->count--;
    Frame frame = history->frames[history->count];
    if (frame.op == OP_ADD) {
        store_remove(store, frame.rid);
    } else if (frame.op == OP_DEL) {
        store_insert(store, &frame.snap);
    } else if (frame.op == OP_UPD) {
        Receipt *receipt = store_get(store, frame.rid);
        if (receipt != NULL) {
            if (frame.field == FIELD_AMOUNT) {
                receipt->amount = frame.old_num;
            } else if (frame.field == FIELD_DATE) {
                receipt->date = frame.old_num;
            } else if (frame.field == FIELD_MERCHANT) {
                strcpy(receipt->merchant, frame.old_text);
            } else {
                strcpy(receipt->category, frame.old_text);
            }
        }
    }
    printf("OK UNDO %s %s\n", op_name(frame.op), frame.rid);
}
