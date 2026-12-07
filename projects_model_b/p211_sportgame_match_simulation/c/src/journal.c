#include "common.h"

bool jrn_init(Journal *journal) {
    journal->tracks = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->checkpoints = 0;
    journal->undos = 0;
    return true;
}

void jrn_free(Journal *journal) {
    int index;
    for (index = 0; index < journal->count; ++index) {
        free(journal->tracks[index].snaps);
    }
    free(journal->tracks);
    journal->tracks = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static int jrn_find(const Journal *journal, const char *mid) {
    int index;
    for (index = 0; index < journal->count; ++index) {
        if (strcmp(journal->tracks[index].mid, mid) == 0) {
            return index;
        }
    }
    return -1;
}

bool jrn_push(Journal *journal, const char *mid, const DomSnapshot *snapshot) {
    int index = jrn_find(journal, mid);
    JournalTrack *track;
    if (index < 0) {
        if (journal->count == journal->capacity) {
            int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
            JournalTrack *grown = (JournalTrack *)realloc(
                journal->tracks, (size_t)next * sizeof(JournalTrack));
            if (grown == NULL) {
                return false;
            }
            journal->tracks = grown;
            journal->capacity = next;
        }
        index = journal->count;
        journal->count += 1;
        memset(&journal->tracks[index], 0, sizeof(JournalTrack));
        snprintf(journal->tracks[index].mid,
                 sizeof(journal->tracks[index].mid), "%s", mid);
    }
    track = &journal->tracks[index];
    if (track->count == track->capacity) {
        int next = track->capacity == 0 ? 8 : track->capacity * 2;
        DomSnapshot *grown = (DomSnapshot *)realloc(
            track->snaps, (size_t)next * sizeof(DomSnapshot));
        if (grown == NULL) {
            return false;
        }
        track->snaps = grown;
        track->capacity = next;
    }
    track->snaps[track->count] = *snapshot;
    track->count += 1;
    journal->checkpoints += 1;
    return true;
}

int jrn_depth(const Journal *journal, const char *mid) {
    int index = jrn_find(journal, mid);
    return index < 0 ? 0 : journal->tracks[index].count;
}

int jrn_rollback(Journal *journal, DomMatch *match, int count) {
    int index = jrn_find(journal, match->mid);
    int applied = 0;
    JournalTrack *track;
    if (index < 0) {
        return 0;
    }
    track = &journal->tracks[index];
    while (applied < count && track->count > 0) {
        track->count -= 1;
        dom_restore(match, &track->snaps[track->count]);
        applied += 1;
    }
    journal->undos += applied;
    return applied;
}

void jrn_drop(Journal *journal, const char *mid) {
    int index = jrn_find(journal, mid);
    int move;
    if (index < 0) {
        return;
    }
    free(journal->tracks[index].snaps);
    for (move = index; move + 1 < journal->count; ++move) {
        journal->tracks[move] = journal->tracks[move + 1];
    }
    journal->count -= 1;
}
