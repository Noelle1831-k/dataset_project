#include "app.h"

static void push_entry(Store *st, const HistoryEntry *entry) {
    if (st->history_count >= MAX_HISTORY) {
        memmove(&st->history[0], &st->history[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(HistoryEntry));
        st->history_count = MAX_HISTORY - 1;
    }
    st->history[st->history_count] = *entry;
    st->history_count += 1;
}

void push_video(Store *st, const char *vid) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_VIDEO;
    strcpy(entry.vid, vid);
    push_entry(st, &entry);
}

void push_cap(Store *st, int sid) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_CAP;
    entry.sid = sid;
    push_entry(st, &entry);
}

void push_drop(Store *st, const Segment *seg) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_DROP;
    entry.sid = seg->sid;
    entry.seg = *seg;
    push_entry(st, &entry);
}

void push_style(Store *st, const char *vid, const char *font, int size,
                const char *color) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_STYLE;
    strcpy(entry.vid, vid);
    strcpy(entry.font, font);
    entry.size = size;
    strcpy(entry.color, color);
    push_entry(st, &entry);
}

void handle_undo(Store *st) {
    HistoryEntry entry;
    Video *video = NULL;
    if (st->history_count == 0) {
        printf("ERR UNDO\n");
        return;
    }
    st->history_count -= 1;
    entry = st->history[st->history_count];
    if (entry.kind == KIND_VIDEO) {
        drop_video(st, entry.vid);
        printf("OK UNDO VIDEO %s\n", entry.vid);
        return;
    }
    if (entry.kind == KIND_CAP) {
        remove_segment(st, entry.sid, NULL);
        printf("OK UNDO CAP\n");
        return;
    }
    if (entry.kind == KIND_DROP) {
        insert_segment(st, &entry.seg);
        printf("OK UNDO DROP\n");
        return;
    }
    video = get_video(st, entry.vid);
    if (video == NULL) {
        printf("ERR NOVID\n");
        return;
    }
    strcpy(video->font, entry.font);
    video->size = entry.size;
    strcpy(video->color, entry.color);
    printf("OK UNDO STYLE\n");
}
