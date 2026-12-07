#include "app.h"

void history_clear(History *history) {
    history->head = 0;
    history->count = 0;
    history->dropped = 0;
}

int history_depth(const History *history) {
    return history->count;
}

const char *history_last(const History *history) {
    if (history->count == 0) {
        return "-";
    }
    int index = (history->head + history->count - 1) % MAX_HISTORY;
    return history->frames[index].label;
}

void history_record(HotelState *hotel, History *history, const char *label) {
    int index = 0;
    if (history->count >= MAX_HISTORY) {
        index = history->head;
        history->head = (history->head + 1) % MAX_HISTORY;
        history->dropped += 1;
    } else {
        index = (history->head + history->count) % MAX_HISTORY;
        history->count += 1;
    }
    Frame *frame = &history->frames[index];
    snprintf(frame->label, sizeof(frame->label), "%s", label);
    frame->snap = *hotel;
}

int history_undo(HotelState *hotel, History *history, char *label) {
    if (history->count == 0) {
        return 0;
    }
    int index = (history->head + history->count - 1) % MAX_HISTORY;
    Frame *frame = &history->frames[index];
    snprintf(label, LABEL_LEN, "%s", frame->label);
    *hotel = frame->snap;
    history->count -= 1;
    return 1;
}
