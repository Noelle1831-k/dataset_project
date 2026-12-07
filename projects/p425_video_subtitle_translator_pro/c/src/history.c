#include "app.h"

void push_record(AppState *state, Record *record) {
    if (state->record_count >= MAX_HISTORY) {
        free(state->records[0].before);
        free(state->records[0].after);
        for (int i = 1; i < state->record_count; i += 1) {
            state->records[i - 1] = state->records[i];
        }
        state->record_count -= 1;
    }
    state->records[state->record_count] = *record;
    state->record_count += 1;
}

int undo_video(AppState *state, const char *vid, char *op, int *affected) {
    int pos = state->record_count - 1;
    while (pos >= 0) {
        if (strcmp(state->records[pos].vid, vid) == 0) {
            Record record = state->records[pos];
            for (int i = pos + 1; i < state->record_count; i += 1) {
                state->records[i - 1] = state->records[i];
            }
            state->record_count -= 1;
            Video *video = lookup_video(state, vid);
            if (video == NULL) {
                free(record.before);
                free(record.after);
                return 0;
            }
            for (int i = 0; i < record.after_count; i += 1) {
                remove_cue(video, record.after[i].index);
            }
            for (int i = 0; i < record.before_count; i += 1) {
                restore_snap(video, &record.before[i]);
            }
            copy_str(op, 8, record.op);
            *affected = record.before_count > 0 ? record.before_count : record.after_count;
            free(record.before);
            free(record.after);
            return 1;
        }
        pos -= 1;
    }
    return 0;
}
